/*
Skeleton code for storage and buffer management
*/

#include <string>
#include <ios>
#include <fstream>
#include <vector>
#include <string>
#include <string.h>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <cmath>
#include "classes.h"
using namespace std;


int main(int argc, char* const argv[]) {

    // Create the EmployeeRelation file from Employee.csv
    StorageBufferManager bufferManager("EmployeeRelation");
    bufferManager.createFromFile("Employee.csv");

    int input = 1;
    // Loop to look up IDs until the user is ready to quit
    while (input != 0) {
        printf("Enter the id you want to lookup. Enter '0' if you want to quit.");
        scanf("%d", &input);
        if (input != 0) {
            Record foundRecord;

            if (bufferManager.findRecordById(input, foundRecord)) {
                foundRecord.print();
            } else {
                std::cerr << "No record found." << std::endl;
            }
        }
    }

    return 0;
}
