#include "ChainedHashTable.h"
#include <iostream>
#include <functional>

// Constructor set-up: Setting up the hash table with an inital number of empty buckets
ChainedHashTable::ChainedHashTable(size_t initialBucketCount)
   : buckets(initialBucketCount, nullptr),  // creating the bucket array and starting each bucket as empty
    bucketCount(initialBucketCount),
    itemCount(0),
    rehashIndex(0),
    rehashing(false),
    newBucketCount(0) {
    }

// Destructor set-up: frees all dynamically allocated nodes to prevent memory leaks by removing all nodes from the hash table. 
ChainedHashTable::~ChainedHashTable() {
    // Delete every node in the current bucket array
    for (Node* bucket : buckets) {
        while (bucket != nullptr) {
            Node* temp = bucket;
            bucket = bucket->next;
            delete temp;
        }
    }
    // If rehashing was still in progress, also delete nodes in the new bucket array using the same process as above.
    if (rehashing) {
        for (Node* bucket : newBuckets) {
            while (bucket != nullptr) {
                Node* temp = bucket;
                bucket = bucket->next;
                delete temp;
            }
        }
    }
}

// uses a hash function to turn the key into a bucket index within the table size
size_t ChainedHashTable::hashFunction(const std::string& key) const {
    // creates our hash object for strings using the variable hasher
    std::hash<std::string> hasher;
    // hashes the key and compresses the result into a valid bucket index and returns that compressed bucket index
    return hasher(key) % bucketCount;
}

// inserts a flight record into the chosen bucket array
void ChainedHashTable::insertIntoBuckets(std::vector<Node*>& targetBuckets, size_t targetBucketCount, const FlightRecord& record) {
    // create a hash object for strings
    std::hash<std::string> hasher;

    // hash the aircraft ID and compress it into a valid bucket index
    size_t index = hasher(record.aircraftID) % targetBucketCount;
    
    // creates a new node in dynamic memory to store the flight record
    Node* newNode = new Node{record, nullptr};
    
    // points the new node to the current first node (targetBuckets[index]) in the bucket chain 
    newNode->next = targetBuckets[index];

    // makes the bucket point to the new node so it becomes the new front
    targetBuckets[index] = newNode;
}

// insert function for adding a new flight record to the hash table
void ChainedHashTable::insert(const FlightRecord& record) {

    // if rehashing is active, move one old bucket before inserting the new reocrd
    if (rehashing) {
        moveOneBucket();
    }

    // if rehashing is still active after moving a bucket, insert into the new table.
    if (rehashing) {
        insertIntoBuckets(newBuckets, newBucketCount, record);
    }

    // Otherwise, insert into current bucket array
    else {
        insertIntoBuckets(buckets, bucketCount, record);
    }

    // Increase the total number of stored records
    itemCount++;

    // If the table is getting too full, start rehashing
    if (!rehashing && loadFactor() > 0.6) {
        incrementalRehashing();
    }
}

// checks and returns how full the hash table currently is
double ChainedHashTable::loadFactor() const {
    return static_cast<double>(itemCount) / bucketCount;
}

// starts the incremental rehashing process by creating a larger new bucket array
void ChainedHashTable::incrementalRehashing() {
    rehashing = true;
    rehashIndex = 0;
    newBucketCount = bucketCount * 2;
    newBuckets.resize(newBucketCount, nullptr);
}

// moves one bucket from the old table to the new table during incremental rehashing
void ChainedHashTable::moveOneBucket() {

    // if rehashing is not happening, there is no need to move anything
    if (!rehashing) {
        return;
    }

    // if all buckets have already been moved, then we finish rehashing
    if (rehashIndex >= bucketCount) {
        buckets = newBuckets;
        bucketCount = newBucketCount;
        newBuckets.clear();
        newBucketCount = 0;
        rehashing = false;
        rehashIndex = 0;
        return;
    }

    // if still needing to move, move every node from the current bucket into the new table
    Node* current = buckets[rehashIndex];
    while (current != nullptr) {
        Node* nextNode = current->next;
        insertIntoBuckets(newBuckets, newBucketCount, current->record);
        delete current;
        current = nextNode;
    }

    // mark the old bucket as empty after moving its nodes
    buckets[rehashIndex] = nullptr;

    // move to the next bucket for the next rehash step
    rehashIndex++; 

}

// searching for a flight record by aircraft ID
bool ChainedHashTable::find(const std::string& aircraftID, FlightRecord& outRecord) const {

    // check the new table first if rehashing is in progress
    if (rehashing) {
        size_t newIndex = std::hash<std::string>{}(aircraftID) % newBucketCount;
        Node* current = newBuckets[newIndex];

        // walk through the chain in the new table
        while (current != nullptr) {
            if (current->record.aircraftID == aircraftID) {
                outRecord = current->record;
                return true;
            }

            current = current->next;
        }
    }

    // hash the aircraft ID to find the correct bucket in the current table
    size_t index = hashFunction(aircraftID);

    // start at the first node in the bucket
    Node* current = buckets[index];

    // walk through the chain in the current table
    while (current != nullptr) {
        if (current->record.aircraftID == aircraftID) {
            outRecord = current->record;
            return true;
        }

        current = current->next;
    }

    return false;
}
 
// removes a flight record from the hash table by aircraft ID
bool ChainedHashTable::remove(const std::string& aircraftID) {

    // if rehashing is happening, try removing from new table first
    if (rehashing) {
        size_t newIndex = std::hash<std::string>{}(aircraftID) %  newBucketCount;
        Node* current = newBuckets[newIndex];
        Node* previous = nullptr;

        while (current!= nullptr) {
            if (current->record.aircraftID == aircraftID) {
                if (previous == nullptr) {
                    newBuckets[newIndex] = current->next;
                } else {
                    previous->next = current->next;
                }

                delete current;
                itemCount--;
                return true;
            }

            previous = current;
            current = current->next;
        }
    }
    // find the bucket where this aircraft ID should be stored
    size_t index = hashFunction(aircraftID);

    // start at the first node in the chain
    Node* current = buckets[index];
    Node* previous = nullptr;

    // walk through the chain until the record is found or chain ends
    while (current != nullptr) {

        // check whether the current node mathces the aircraft ID
        if (current->record.aircraftID == aircraftID) {

            // if this is the first node in the chain, move the bucket head forward
            if (previous == nullptr) {
                buckets[index] = current->next;
            }

            // otherwise, skip over current node in the chain
            else {
                previous->next = current->next;
            }

            // delete the removed node and update the item count
            delete current;
            itemCount--;
            return true;
        }

        // move forward in the chain
        previous = current;
        current = current->next;
    }

    // return false if the record was not found
    return false;
}

// updates an existing flight record by aircraft ID
bool ChainedHashTable::update(const std::string& aircraftID, const FlightRecord& updatedRecord) {

    // if rehashing is happening, check the new table first
    if (rehashing) {
        size_t newIndex = std::hash<std::string>{}(aircraftID) % newBucketCount;
        Node* current = newBuckets[newIndex];

        while (current != nullptr) {
            if (current->record.aircraftID == aircraftID) {
                current->record = updatedRecord;
                return true;
            }

            current = current->next;
        }
    }

    // find the bucket where this aircraftID should be stored
    size_t index = hashFunction(aircraftID);

    // start at the first node in the chain
    Node* current = buckets[index];

    // walk through the chain until the record is found or the chain ends
    while (current != nullptr) {

        // check whether the current node matches the aircraft ID
        if (current->record.aircraftID == aircraftID) {

            // replace the old record with the updated one
            current->record = updatedRecord;
            return true;
        }

        // move to the next node in the chain
        current = current->next;
    }

    // return false if the record is not found
    return false;
}

// displays all buckets and the records stored in their chains. Meant to help with debugging
void ChainedHashTable::display() const {

    // print the current bucket number
    std::cout << "Current Table:" << std::endl;

    // loop through every bucket in the hash table
    for (size_t i = 0; i < bucketCount; i++) {
        std::cout << "Bucket " << i << " : ";

        // start at first node in bucket chain
        Node* current = buckets[i];

        // walk through the chain until the end and print flight record data
        while (current != nullptr) {
            std::cout << "[" << current->record.aircraftID
                      << ", Alt: " << current->record.altitude
                      << ", Speed: " << current->record.speed
                      << ", Status: " << current->record.status
                      << ", Health: " << current->record.healthCheck << "] -> ";

            current = current->next;
        }

        // show the end of the chain
        std::cout << "nullptr" << std::endl;
    }

    // if rehashing is happening, also print the new table
    if (rehashing) {
        std::cout << std::endl;
        std::cout << "New Table During Rehashing:" << std::endl;

        // loop through every bucket in the new table
        for (size_t i = 0; i < newBucketCount; i++) {
            // print the current bucket number
            std::cout << "Bucket " << i << ": ";

            // start at first node in chain
            Node* current = newBuckets[i];

            // walk through the chain until the end and print flight record data
            while (current != nullptr) {
                std::cout << "[" << current->record.aircraftID
                        << ", Alt: " << current->record.altitude
                        << ", Speed: " << current->record.speed
                        << ", Status: " << current->record.status
                        << ", Health: " << current->record.healthCheck << "] -> ";

                current = current->next;
            }

            // show the end of the chain
            std::cout << "nullptr" << std::endl;
        
        }
    }
}