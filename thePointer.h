#pragma once
#include <iostream>
using namespace std;

class tree {
public:
	tree() {}
    //virtual void functions 
	virtual void insert(const char* key, const char* data) {} 
	virtual void delete_node(const char* key){}
	virtual void print_tree(){}

    //function the allows the user to pick and then executes UPDATION or DELETION in the file contents
    void displayOptions(int categoryNum) {
        int choice = -1;
        do {
            cout << "Would you ike to: " << endl;
            cout << "1. Delete" << endl;
            cout << "2. Update" << endl;
            cin >> choice;
        } while (choice != 1 && choice != 2); //to ensure that a valid coice is made

        if (choice == 1) {//Deletion picked
            choice = -1;
            do {                //picking the type of Deletion : ranged data or specific data
                cout << "Would you like to: " << endl;
                cout << "1. Delete Data that falls within a specific range" << endl;
                cout << "2. Delete a specific DATA" << endl;
                cin >> choice;
            } while (choice != 1 && choice != 2);//to ensure that a valid coice is made

            if (choice == 1) {
                //entering ranges 
                int lowerBound;
                int upperBound;
                cout << "Enter the lower bound: ";
                cin >> lowerBound;
                cout << "Enter the upper bound: ";
                cin >> upperBound;
                processFolderForRangeDeletion(lowerBound, upperBound, categoryNum);
            }
            else if (choice == 2) {
                char keyToDelete[100];
                cout << "Enter the key to delete: ";
                cin.ignore();
                cin.getline(keyToDelete, sizeof(keyToDelete));
                processFolderForDeletion(keyToDelete, categoryNum);
            }
        }
        else if (choice == 2) {//Updation picked
            choice = -1;
            do {               //picking the type of Updation : ranged data or specific data
                cout << "Would you like to: " << endl;
                cout << "1. Update Data that falls within a specific range" << endl;
                cout << "2. Update a specific DATA" << endl;
                cin >> choice;
            } while (choice != 1 && choice != 2);

            if (choice == 1) {
                //entering ranges
                int lowerBound;
                int upperBound;
                cout << "Enter the lower bound: ";
                cin >> lowerBound;
                cout << "Enter the upper bound: ";
                cin >> upperBound;
                char newValue[100];
                cout << "Enter the key to delete: ";
                cin.ignore();
                cin.getline(newValue, sizeof(newValue));
                processFolderForRangUpdation(lowerBound, upperBound, newValue, categoryNum);
            }
            else if (choice == 2) {
                char keyToDelete[100];
                cout << "Enter the key to update: ";
                cin.ignore(); 
                cin.getline(keyToDelete, sizeof(keyToDelete));

                char newKey[100];
                cout << "Enter the new key: ";
                cin.getline(newKey, sizeof(newKey)); 

                processFolderForUpdation(keyToDelete, newKey, categoryNum);
            }
        }
    }

#define MAX_COLUMNS 100      // define a maximum number of columns in a row
#define MAX_LINE_LENGTH 500  // define a maximum line length
    void processFolderForDeletion(const char* keyToDelete, int categoryNum) {
        // store the current working directory
        string folderPath = filesystem::current_path().string();

        // go through each file in the directory and pass it to the function
        for (const auto& entry : filesystem::directory_iterator(folderPath)) {
            // ensuring that the entry is a file and not a folder
            if (entry.is_regular_file()) {
                string filePath = entry.path().string(); // get file path as a string
                cout << "Processing file: " << filePath << endl;

                // this function will delete lines based on key and category
                deleteLineFromFile(keyToDelete, categoryNum, filePath.c_str());
            }
        }
    }
    void deleteLineFromFile(const char* key, int categoryNum, const char* filePath) {
        cout << "Processing file: " << filePath << endl;

        ifstream file(filePath);  // open the file for reading
        if (!file.is_open()) {
            cerr << "Error: Unable to open file " << filePath << endl; //display error message to aid in debugging
            return;
        }

        ofstream tempFile("temp.txt");  // open a temporary file for writing
        if (!tempFile.is_open()) {
            cerr << "Error: Unable to open temporary file for writing" << endl; //display error message to aid in debugging
            file.close();
            return;
        }

        char line[MAX_LINE_LENGTH];
        bool check;
        check= false;
        while (file.getline(line, sizeof(line))) {
            char originalLine[MAX_LINE_LENGTH];
            my_own_strncpy(originalLine, line, sizeof(originalLine) - 1);  // copying the original line 
            originalLine[sizeof(originalLine) - 1] = '\0';  // ensure null termination to ensure that garbage isnt concatenated

            char tokens[MAX_COLUMNS][MAX_LINE_LENGTH];
            int tokenCount;
            tokenCount = 0;

            char* context = nullptr; 
            char* token = strtok_s(line, ",", &context);

            while (token && tokenCount < MAX_COLUMNS) {
                my_own_strncpy(tokens[tokenCount], token, sizeof(tokens[tokenCount]) - 1);  // copy the token
                tokens[tokenCount][sizeof(tokens[tokenCount]) - 1] = '\0';  // ensure null termination to ensure that garbage isnt concatenated
                tokenCount++;
                token = strtok_s(nullptr, ",", &context);  
            }
            //cout << "token           " << tokens[categoryNum] << endl;
            // Check if the specified category matches the key
            check = (categoryNum < tokenCount && strcmp(tokens[categoryNum], key) == 0);
            if (check) {
                cout << "Deleting row: " << originalLine << endl;  //display message to aid in debugging
                continue;  // Skip this row to the temp file
            }
            tempFile << originalLine << "\n";
        }

        file.close();
        tempFile.close();

        // replacing the original file with the temp file
        if (remove(filePath) != 0) {  //the original file is deleted here
            cerr << "Error: Unable to delete original file " << filePath << endl;
        }
        if (rename("temp.txt", filePath) != 0) {  // renaming the temp file to the origial file
            cerr << "Error: Unable to rename temporary file to " << filePath << endl;
        }
    }

    // function to delete a node by its key
    void processFolderForUpdation(const char* keyToDelete, const char* keyToUpdate, int categoryNum) {
        cout << keyToDelete << endl;
        cout << keyToUpdate << endl;

        // store the current working directory
        string folderPath = filesystem::current_path().string();

        //iterating through each file in the directory
        for (const auto& entry : filesystem::directory_iterator(folderPath)) {
            // ensuring that the entry is a file and not a folder
            if (entry.is_regular_file()) {
                string filePath = entry.path().string();
                cout << "Processing file: " << filePath << endl;

                // calling the function to delete lines based on key and category
                updateLineInFile(keyToDelete, keyToUpdate, categoryNum, filePath.c_str());
            }
        }
    }
    void updateLineInFile(const char* key, const char* newKey, int categoryNum, const char* filePath) {
        //categoryNum--;

        ifstream file(filePath);  // opening the file for reading
        if (!file.is_open()) {
            cerr << "Error: Unable to open file " << filePath << endl;
            return;
        }

        ofstream tempFile("temp.txt");  // a temporary file for writing is opened
        if (!tempFile.is_open()) {
            cerr << "Error: Unable to open temporary file for writing" << endl;
            file.close();
            return;
        }
        bool check;
        check = false;
        char line[MAX_LINE_LENGTH];
        while (file.getline(line, sizeof(line))) {
            char originalLine[MAX_LINE_LENGTH];
            my_own_strncpy(originalLine, line, sizeof(originalLine) - 1);  //copyying the original line
            originalLine[sizeof(originalLine) - 1] = '\0';   // ensure null termination to ensure that garbage isnt concatenated

         
            char tokens[MAX_COLUMNS][MAX_LINE_LENGTH];
            int tokenCount;
            tokenCount= 0;

            char* context = nullptr;  
            char* token = strtok_s(line, ",", &context);

            while (token && tokenCount < MAX_COLUMNS) {
                my_own_strncpy(tokens[tokenCount], token, sizeof(tokens[tokenCount]) - 1);
                tokens[tokenCount][sizeof(tokens[tokenCount]) - 1] = '\0';   // ensure null termination to ensure that garbage isnt concatenated
                tokenCount++;
                token = strtok_s(nullptr, ",", &context); 
            }

            check = (categoryNum < tokenCount && strcmp(tokens[categoryNum], key) == 0);
            if (check) {
                cout << "Updating row: " << originalLine << endl;  // display message to aid in debugging


                my_own_strncpy(tokens[categoryNum], newKey, sizeof(tokens[categoryNum]) - 1);
                tokens[categoryNum][sizeof(tokens[categoryNum]) - 1] = '\0';
            }

            // Reconstruct the updated line
            string updatedLine;
            for (int i = 0; i < tokenCount; i+=1) {
                if (i > 0) updatedLine += ",";
                updatedLine += tokens[i];
            }

            // Write the updated line to the temp file
            tempFile << updatedLine << "\n";
        }

        file.close();
        tempFile.close();

        // Replace the original file with the temp file
        if (remove(filePath) != 0) {  // Delete the original file
            cerr << "Error: Unable to delete original file " << filePath << endl;
        }
        if (rename("temp.txt", filePath) != 0) {  // Rename the temp file to the original file
            cerr << "Error: Unable to rename temporary file to " << filePath << endl;
        }
    }


    void processFolderForRangeDeletion(int lowerBound, int upperBound, int categoryNum) {
        string folderPath = filesystem::current_path().string();

        // iterate through each file in the directory to pass it and process it in the function
        for (const auto& entry : filesystem::directory_iterator(folderPath)) {
            // ensuring that a file and not a folder is passed
            if (entry.is_regular_file()) {
                string filePathStr = entry.path().string(); //storing file path as a string
                char filePath[500]; 
                strncpy_s(filePath, sizeof(filePath), filePathStr.c_str(), _TRUNCATE);

                deleteRangeFromFile(lowerBound, upperBound, categoryNum, filePath);
            }
        }
    }

    void deleteRangeFromFile(int lowerBound, int upperBound, int categoryNum, const char* filePath) {
        cout << "Processing file: " << filePath << endl;

        ifstream file(filePath);  // opening the file for reading
        if (!file.is_open()) {
            cerr << "Error: Unable to open file " << filePath << endl;
            return;
        }

        ofstream tempFile("temp.txt");  // opening a temporary file for writing
        if (!tempFile.is_open()) {
            cerr << "Error: Unable to open temporary file for writing" << endl;
            file.close();
            return;
        }

        char line[MAX_LINE_LENGTH];
        bool check1;
        bool check2;
        bool check3;
        check1 = false;
        check2 = false;
        check3 = false;
        while (file.getline(line, sizeof(line))) {
            char originalLine[MAX_LINE_LENGTH];
            my_own_strncpy(originalLine, line, sizeof(originalLine) - 1);  // copying the original line
            originalLine[sizeof(originalLine) - 1] = '\0';  // ensure null termination to ensure that garbage isnt concatenated


            char tokens[MAX_COLUMNS][MAX_LINE_LENGTH];
            int tokenCount = 0;

            char* context = nullptr;  
            char* token = strtok_s(line, ",", &context);

            while (token && tokenCount < MAX_COLUMNS) {
                my_own_strncpy(tokens[tokenCount], token, sizeof(tokens[tokenCount]) - 1);  // copying the token
                tokens[tokenCount][sizeof(tokens[tokenCount]) - 1] = '\0';   // ensure null termination to ensure that garbage isnt concatenated
                tokenCount++;
                token = strtok_s(nullptr, ",", &context);
            }

            check1 = (categoryNum < tokenCount);
            if (check1) {
                // convert the category value to an integer for proper comparision
                int categoryValue = atoi(tokens[categoryNum]);
                check2 = (categoryValue >= lowerBound && categoryValue <= upperBound);
                if (check2) {
                    cout << "Deleting row: " << originalLine << endl;   //display message to aid in debugging
                    continue; 
                }
            }

            tempFile << originalLine << "\n";
        }

        file.close();
        tempFile.close();

        // replacing the original file with the temp file
        if (remove(filePath) != 0) {  // deleting the original file
            cerr << "Error: Unable to delete original file " << filePath << endl;
        }
        if (rename("temp.txt", filePath) != 0) {  // renaming the temp file to the original file
            cerr << "Error: Unable to rename temporary file to " << filePath << endl;
        }
    }


    void processFolderForRangUpdation(int lowerBound, int upperBound, const char* newValue, int categoryNum) {

        string folderPath = filesystem::current_path().string();

        // iterate through each file in the directory to pass it and process it in the function
        for (const auto& entry : filesystem::directory_iterator(folderPath)) {
            // ensuring that a file and not a folder is passed
            if (entry.is_regular_file()) {
                string filePathStr = entry.path().string(); //storing the file path as a string
                char filePath[500]; // ensuring this size can accommodate the longest expected file path
                strncpy_s(filePath, sizeof(filePath), filePathStr.c_str(), _TRUNCATE);
                // calling the function to delete lines based on key and category
                updateRangeInFile(lowerBound, upperBound, newValue, categoryNum, filePath);
            }
        }
    }


    void updateRangeInFile(int lowerBound, int upperBound, const char* newValue, int categoryNum, const char* filePath) {
        cout << "Processing file: " << filePath << endl;

        ifstream file(filePath); // opening the file for reading
        if (!file.is_open()) {
            cerr << "Error: Unable to open file " << filePath << endl;
            return;
        }

        ofstream tempFile("temp.txt");  // opening a temporary file for writing
        if (!tempFile.is_open()) {
            cerr << "Error: Unable to open temporary file for writing" << endl;
            file.close();
            return;
        }
        bool check1;
        bool check2;
        bool check3;
        check1 = false;
        check2 = false;
        check3 = false;
        char line[MAX_LINE_LENGTH];
        while (file.getline(line, sizeof(line))) {
            char originalLine[MAX_LINE_LENGTH];
            my_own_strncpy(originalLine, line, sizeof(originalLine) - 1);  // copying the original line
            originalLine[sizeof(originalLine) - 1] = '\0'; // ensure null termination to ensure that garbage isnt concatenated

            char tokens[MAX_COLUMNS][MAX_LINE_LENGTH];
            int tokenCount = 0;

            char* context = nullptr; 
            char* token = strtok_s(line, ",", &context);

            while (token && tokenCount < MAX_COLUMNS) {
                my_own_strncpy(tokens[tokenCount], token, sizeof(tokens[tokenCount]) - 1);  
                tokens[tokenCount][sizeof(tokens[tokenCount]) - 1] = '\0';  // ensure null termination to ensure that garbage isnt concatenated
                tokenCount++;
                token = strtok_s(nullptr, ",", &context);  
            }
            check1 = (categoryNum < tokenCount);
            if (check1) {
                // converts the category value to an integer for proper comparison
                int categoryValue = atoi(tokens[categoryNum]);
                check2 = (categoryValue >= lowerBound && categoryValue <= upperBound);
                if (check2) {
                    cout << "Updating row: " << originalLine << endl;  //display message to aid in debugging
                    my_own_strncpy(tokens[categoryNum], newValue, sizeof(tokens[categoryNum]) - 1);  // updates the category value
                    tokens[categoryNum][sizeof(tokens[categoryNum]) - 1] = '\0'; // ensure null termination to ensure that garbage isnt concatenated
                }
            }

            // writinge updated line to the temp file
            for (int i = 0; i < tokenCount; i+=1) {
                if (i > 0) tempFile << ",";  // this part adds a comma separator between tokens
                tempFile << tokens[i];
            }
            tempFile << "\n";
        }

        file.close();
        tempFile.close();

        //replacement of the original file with the temp file
        if (remove(filePath) != 0) {  // deletion of the original file
            cerr << "Error: Unable to delete original file " << filePath << endl;
        }
        if (rename("temp.txt", filePath) != 0) {  // renaming the temp file to the original file
            cerr << "Error: Unable to rename temporary file to " << filePath << endl;
        }
    }
};