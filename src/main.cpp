#include "ChainedHashTable.h"
#include <iostream>

// main function where the program begins
int main() {
    ChainedHashTable table;

    // creating the first flight record
    FlightRecord record1;
    record1.aircraftID = "F15-001";
    record1.altitude = 34000;
    record1.speed = 1500;
    record1.status = "cruising";
    record1.healthCheck = "nominal";

    // insert the first flight record into the hash table
    table.insert(record1);

    // creating the second flight record
    FlightRecord record2;
    record2.aircraftID = "F18-002";
    record2.altitude = 36000;
    record2.speed = 1800;
    record2.status = "climbing";
    record2.healthCheck = "nominal";

    // insert the second flight record into the hash table
    table.insert(record2);

    // creating the third flight record
    FlightRecord record3;
    record3.aircraftID = "B52-003";
    record3.altitude = 28000;
    record3.speed = 650;
    record3.status = "cruising";
    record3.healthCheck = "nominal";

    // insert the third flight record into the hash table
    table.insert(record3);

    // creating the fourth flight record
    FlightRecord record4;
    record4.aircraftID = "F22-004";
    record4.altitude = 45000;
    record4.speed = 1500;
    record4.status = "ascending";
    record4.healthCheck = "nominal";

    // insert the fourth flight record into the hash table
    table.insert(record4);

    // creating the fifth flight record
    FlightRecord record5;
    record5.aircraftID = "C17-005";
    record5.altitude = 31000;
    record5.speed = 520;
    record5.status = "climbing";
    record5.healthCheck = "warning";

    // insert the fifth flight record into the hash table
    table.insert(record5);

    // creating the sixth flight record
    FlightRecord record6;
    record6.aircraftID = "E3-006";
    record6.altitude = 29000;
    record6.speed = 430;
    record6.status = "holding";
    record6.healthCheck = "nominal";

    // insert the sixth flight record into the hash table
    table.insert(record6);

    // creating the seventh flight record
    FlightRecord record7;
    record7.aircraftID = "KC46-007";
    record7.altitude = 33000;
    record7.speed = 480;
    record7.status = "descending";
    record7.healthCheck = "nominal";

    // insert the seventh flight record into the hash table
    table.insert(record7);

    // creating the eighth flight record
    FlightRecord record8;
    record8.aircraftID = "RQ4-008";
    record8.altitude = 47000;
    record8.speed = 400;
    record8.status = "patrol";
    record8.healthCheck = "nominal";

    // insert the eighth flight record into the hash table
    table.insert(record8);

    // creating the ninth flight record
    FlightRecord record9;
    record9.aircraftID = "KC135-009";
    record9.altitude = 32000;
    record9.speed = 460;
    record9.status = "refueling";
    record9.healthCheck = "nominal";

    // insert the ninth flight record into the hash table
    table.insert(record9);

    // creating the tenth flight record
    FlightRecord record10;
    record10.aircraftID = "A10-010";
    record10.altitude = 25000;
    record10.speed = 350;
    record10.status = "attack";
    record10.healthCheck = "warning";
    
    // insert the tenth flight record into the hash table
    table.insert(record10);

    // display the contents of the hash table
    table.display();

    // a variable to store the found flight record
    FlightRecord foundRecord;

    // search for the first flight record by aircraft ID
    if (table.find("F15-001", foundRecord)) {
        std::cout << "Found record: " << foundRecord.aircraftID
                  << ", Altitude: " << foundRecord.altitude
                  << ", Speed: " << foundRecord.speed
                  << ", Status: " << foundRecord.status
                  << ", Health: " << foundRecord.healthCheck << std::endl;
    }   else {
            std::cout << "Record not found." << std::endl;
    }

    // create an updated version of the first flight record
    FlightRecord updatedRecord1;
    updatedRecord1.aircraftID = "F15-001";
    updatedRecord1.altitude = 38000;
    updatedRecord1.speed = 1555;
    updatedRecord1.status = "ascending";
    updatedRecord1.healthCheck = "nominal";

    if (table.update("F15-001", updatedRecord1)) {
        std::cout << "Record updated successfully." << std::endl;
    }   else {
        std::cout << "Update failed." << std::endl;
    }

    // remove the second flight record from the hash table
    if (table.remove("F18-002")) {
        std::cout << "Record removed successfully." << std::endl;
    }   else {
            std::cout << "Remove failed." << std::endl;
    }

    // display contents of table again after update and remove operations were included
    table.display();

    return 0;
}





