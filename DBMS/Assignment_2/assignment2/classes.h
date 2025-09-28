#include <string>
#include <vector>
#include <iostream>
#include <map>
#include <fstream>
#include <sstream>
#include <bitset>

using namespace std;

class Record {
public:
    int id, manager_id;
    std::string bio, name;

    Record() : id(0), manager_id(0), bio(""), name("") {}

    Record(const std::vector<std::string>& fields) {
        id = std::stoi(fields[0]);
        name = fields[1];
        bio = fields[2];
        manager_id = std::stoi(fields[3]);
    }

    void print() const {
        std::cout << "\tID: " << id << "\n";
        std::cout << "\tNAME: " << name << "\n";
        std::cout << "\tBIO: " << bio << "\n";
        std::cout << "\tMANAGER_ID: " << manager_id << "\n";
    }

    std::string toCSVString() const {
        return std::to_string(id) + "," + name + "," + bio + "," + std::to_string(manager_id);
    }
};

class StorageBufferManager {
private:
    const int BLOCK_SIZE = 4096;
    int numRecords = 0;
    int currentBlockIndex = 0;
    std::vector<std::vector<Record>> blocks;
    std::vector<string*> slot; 

    ofstream outFile;

public:
    StorageBufferManager(const std::string& NewFileName) {
        std::string filename = NewFileName;

        // Check if the file exists
        std::ifstream file(filename.c_str());

        if (!file.good()) {
            // File doesn't exist, so create a new file
            outFile.open(filename.c_str());
            if (outFile.is_open()) {
                std::cout << "New file created: " << filename << std::endl;
            } else {
                std::cerr << "Error creating file: " << filename << std::endl;
            }
        } else {
            // File already exists, open it in append mode
            outFile.open(filename.c_str(), ios::app);
            std::cout << "File already exists: " << filename << std::endl;
        }
    }

    void insertRecord(const Record& record) {

        if (outFile.is_open()) {
            outFile << record.toCSVString() << "\n";
        } else {
            std::cerr << "Error opening file for writing: EmployeeRelation" << std::endl;
        }
    }

    void createFromFile(const std::string& csvFName) {
        std::ifstream file(csvFName);

        if (!file.is_open()) {
            std::cerr << "Error opening file: " << csvFName << std::endl;
            return;
        }

        std::string line;
        while (std::getline(file, line)) {
            std::istringstream iss(line);
            std::vector<std::string> fields;
            std::string token;

            while (std::getline(iss, token, ',')) {
                fields.push_back(token);
            }

            Record record(fields);

            if (numRecords == 0) {
                // Initialize first block
                blocks.push_back(std::vector<Record>());
            }

            // Add record to current block
            blocks[currentBlockIndex].push_back(record);
            numRecords++;

            // Check if current block is full
            if (blocks[currentBlockIndex].size() >= BLOCK_SIZE or file.eof() != 0) {
                // Flush current block to file
                for (const auto& blockRecord : blocks[currentBlockIndex]) {
                    insertRecord(blockRecord);
                }
            }

            
        }

        // Flush all records to the file
        for (const auto& blockRecord : blocks[currentBlockIndex]) {
            insertRecord(blockRecord);
        }

        // Clear blocks vector after writing all records
        blocks.clear();

        file.close();
    };

    bool findRecordById(int id, Record& foundRecord) {
        std::ifstream inFile("EmployeeRelation");

        if (inFile.is_open()) {
            std::string line;
            while (getline(inFile, line)) {
                istringstream iss(line);
                std::vector<std::string> fields;
                std::string token;

                while (getline(iss, token, ',')) {
                    fields.push_back(token);
                }

                Record record(fields);

                if (record.id == id) {
                    foundRecord = record; // Set the found record
                    inFile.close();       // Close the file
                    return true;          // Return true to indicate success
                }
            }

            inFile.close(); // Close the file
        }

        // Return false to indicate that the record was not found
        return false;
    }

    
};
