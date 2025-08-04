#pragma once
#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <ctime>
#include <cstring> 
using namespace std;

class GitCommands {
private: //private data types and functions 
    char** commitHistory;
    int historySize;
    int historyCapacity;

    // function that resizes the commit history array when it exceeds the capacity
    void resizeHistory() {
        if (historySize >= historyCapacity) {
            historyCapacity *= 2;
            char** newHistory = new char* [historyCapacity];

            // copying the old history into the new array
            for (int i = 0; i < historySize; ++i) {
                newHistory[i] = commitHistory[i];
            }

            //deletion
            delete[] commitHistory;
            commitHistory = newHistory; //pointer updation 
        }
    }

public:
    // constructor that initializes the historysize and historycapacity
    GitCommands() : historySize(0), historyCapacity(10) {
        commitHistory = new char* [historyCapacity]; //initizalization
    }

    // destructor that cleans up the dynamically allocated memory 
    ~GitCommands() {
        for (int i = 0; i < historySize; ++i) {
            delete[] commitHistory[i];
        }
        delete[] commitHistory;
    }

    int displayOptions() {
        int choice = -1;
        cout << "1. Create a new Branch" << endl;
        cout << "2. Merge 2 Branches" << endl;
        cout << "3. Commit Changes" << endl;
        cout << "4. Switch Branches" << endl;
        cout << "5. View Commit History" << endl;
        cout << "6. Delete a Branch" << endl;
        cout << "7. Make changes such as UPDATE or DELETE to the current branch" << endl;
        cout << "8. Input Data" << endl;
        cout << "9. Delete a file" << endl;
        cout << "10. Print current branch" << endl;
        cout << "11. End the program" << endl;
        cin >> choice;
        return choice;
    }

    // function to commit messages
    void commitChanges(const char* message) {
        // generate a unique timestamp using ctime 
        stringstream commitID;
        commitID << "commit_" << time(0); 

        // get the current time as a timestamp
        time_t rawtime;
        struct tm timeinfo;
        char buffer[80];
        time(&rawtime);

        // use localtime_s for safer thread-safe conversion
        localtime_s(&timeinfo, &rawtime);
        strftime(buffer, sizeof(buffer), "%Y-%m-%d %H:%M:%S", &timeinfo);

        //prepare the cimmit message 
        string commitRecord = commitID.str() + " - " + message + " - " + buffer;

        // go inside the resizehistory function. if resizing is needed, do so. otherwise, exit the function
        resizeHistory();

        // memmory allocation for new commit record
        commitHistory[historySize] = new char[commitRecord.length() + 1];
        strcpy_s(commitHistory[historySize], commitRecord.length() + 1, commitRecord.c_str());

        historySize++;

        cout << "Commit successfully created: " << commitHistory[historySize - 1] << endl;
    }

    // this function displays the commit history
    void displayCommitHistory() {
        if (historySize == 0) {
            cout << "No commits available." << endl;
            return;
        }
        //displays commit history by iterating through the array
        cout << "Commit History: " << endl;
        for (int i = 0; i < historySize; ++i) {
            cout << commitHistory[i] << endl;
        }
    }
};