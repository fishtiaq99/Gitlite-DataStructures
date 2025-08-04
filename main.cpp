#include <iostream>
#include <fstream>
#include <sstream>
#include <filesystem>
#include "AVL_Tree.h"
#include "Red_Black_Tree.h"
#include "B_Tree.h"
#include "Input.h"
#include "thePointer.h"
#include "GitCommands.h"
#include <string>
using namespace std;
////////////////////////////////////////////////////////////////////////////////       23i-0666 Noumaan Siddiqui      ////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////        23i-0696 Fatima Ishtiaq       ////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////         23i-0732 Eshaal Malik        ////////////////////////////////////////////////////////////////////////////////

void createDirectory(const char* directoryPath)
{
    if (!filesystem::exists(directoryPath))
    {
        filesystem::create_directory(directoryPath);
        cout << "Directory created: " << directoryPath << endl;
    }
    else
    {
        cout << "Directory already exists: " << directoryPath << endl;
    }
}

void changeWorkingDirectory(const char* directoryPath)
{
    try
    {
        filesystem::current_path(directoryPath);
        cout << "Changed working directory to: " << directoryPath << endl;
    }
    catch (const std::filesystem::filesystem_error& e)
    {
        cerr << "Error changing working directory: " << e.what() << endl;
    }
}

void moveFile(const char* sourcePath, const char* destinationFolder)
{
    try
    {
        filesystem::path source(sourcePath);
        filesystem::path destination = std::filesystem::path(destinationFolder) / source.filename();
        filesystem::rename(source, destination);
        cout << "File moved to: " << destination << endl;
    }
    catch (const std::filesystem::filesystem_error& e)
    {
        cerr << "Error moving file: " << e.what() << endl;
    }
}

namespace fs = std::filesystem;
void copyFolder(const std::string& sourcePath, const std::string& destinationPath) {
    try {
        // Check if the source path exists and is a directory
        if (!fs::exists(sourcePath) || !fs::is_directory(sourcePath)) {
            std::cerr << "Error: Source path does not exist or is not a directory." << std::endl;
            return;
        }

        // Create the destination directory if it doesn't exist
        if (!fs::exists(destinationPath)) {
            fs::create_directories(destinationPath);
        }

        // Iterate through the source directory
        for (const auto& entry : fs::recursive_directory_iterator(sourcePath)) {
            const auto& sourceEntryPath = entry.path();
            auto relativePath = fs::relative(sourceEntryPath, sourcePath);
            auto destinationEntryPath = fs::path(destinationPath) / relativePath;

            if (fs::is_directory(sourceEntryPath)) {
                // Create directories in the destination
                fs::create_directories(destinationEntryPath);
            }
            else if (fs::is_regular_file(sourceEntryPath)) {
                // Copy files to the destination
                fs::copy_file(sourceEntryPath, destinationEntryPath, fs::copy_options::overwrite_existing);
            }
        }

        std::cout << "Folder copied successfully!" << std::endl;
    }
    catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << std::endl;
    }
}

void deleteFilesInDirectory(const char* dirPath)
{
    try
    {
        // Check if the directory exists
        if (!fs::exists(dirPath) || !fs::is_directory(dirPath))
        {
            cerr << "Error: The specified path is not a valid directory.\n";
            return;
        }

        // Iterate over the directory and remove files
        for (const auto& entry : fs::directory_iterator(dirPath))
        {
            if (fs::is_regular_file(entry))
            {  // Ensure it's a file (not a subdirectory)
                fs::remove(entry);  // Delete the file
                cout << "Deleted file: " << entry.path() << endl;
            }
        }
        cout << "All files deleted in directory: " << dirPath << endl;
    }
    catch (const fs::filesystem_error& e)
    {
        cerr << "Error: " << e.what() << endl;
    }
}

void deleteFolder(const char* dirPath)
{
    try
    {
        // Check if the directory exists
        if (!fs::exists(dirPath) || !fs::is_directory(dirPath))
        {
            cerr << "Error: The specified path is not a valid directory.\n";
            return;
        }

        // Remove the directory and all its contents
        fs::remove_all(dirPath);  // Recursively removes the folder and its contents
        cout << "Successfully deleted the folder and its contents: " << dirPath << endl;
    }
    catch (const fs::filesystem_error& e)
    {
        cerr << "Error: " << e.what() << endl;
    }
}


#define MAX_COLUMN_LENGTH 100
void addDataToSpecificFile(const char* headerFilePath, const char* targetFilePath)
{
    // Open the header file to read headers
    ifstream headerFile(headerFilePath);
    if (!headerFile.is_open())
    {
        cerr << "Error: Unable to open header file " << headerFilePath << " for reading!" << endl;
        return;
    }

    // Read the header row to determine the columns
    char headerLine[MAX_COLUMNS * MAX_COLUMN_LENGTH];
    if (!headerFile.getline(headerLine, sizeof(headerLine))) {
        cerr << "Error: Unable to read headers from the file!" << endl;
        headerFile.close();
        return;
    }
    headerFile.close();

    // Tokenize the header line to get column names
    char headers[MAX_COLUMNS][MAX_COLUMN_LENGTH];
    int columnCount = 0;

    char* token = my_own_strtok(headerLine, ",");
    while (token && columnCount < MAX_COLUMNS)
    {
        my_own_strncpy(headers[columnCount], token, sizeof(headers[columnCount]) - 1);
        headers[columnCount][sizeof(headers[columnCount]) - 1] = '\0'; // Ensure null termination
        columnCount++;
        token = my_own_strtok(nullptr, ",");
    }

    if (columnCount == 0)
    {
        cerr << "No headers found in the file!" << endl;
        return;
    }

    // Display headers and prompt the user for input
    cout << "The file has the following columns:\n";
    for (int i = 0; i < columnCount; ++i) {
        cout << i + 1 << ": " << headers[i] << endl;
    }

    char rowData[MAX_COLUMNS * MAX_COLUMN_LENGTH] = "";
    for (int i = 0; i < columnCount; ++i) {
        char input[MAX_COLUMN_LENGTH];
        cout << "Enter data for column \"" << headers[i] << "\": ";
        cin.getline(input, MAX_COLUMN_LENGTH);

        my_own_strncat(rowData, input, sizeof(rowData) - my_own_strlen(rowData) - 1); // Append input to rowData
        if (i < columnCount - 1)
        {
            my_own_strncat(rowData, ",", sizeof(rowData) - my_own_strlen(rowData) - 1); // Add comma separator
        }
    }

    // Write the formatted row into the target file
    ofstream outFile(targetFilePath, ios::app);
    if (!outFile.is_open())
    {
        cerr << "Error: Unable to open target file " << targetFilePath << " for writing!" << endl;
        return;
    }

    outFile << rowData << "\n";
    outFile.close();

    cout << "Data successfully added to the file " << targetFilePath << "!" << endl;
}

void promptUserForDataFromCSVHeaders(const char* csvFilePath, char* dataBuffer, size_t bufferSize) {
    ifstream csvFile(csvFilePath);
    if (!csvFile.is_open()) {
        cerr << "Error: Unable to open CSV file: " << csvFilePath << endl;
        return;
    }

    // Read the header line
    string headerLine;
    if (!getline(csvFile, headerLine)) {
        cerr << "Error: Failed to read the headers from the CSV file." << endl;
        csvFile.close();
        return;
    }

    csvFile.close();

    // Split the headers
    char headers[MAX_COLUMNS][MAX_LINE_LENGTH];
    int headerCount = 0;

    char* context = nullptr;
    char headerLineBuffer[MAX_LINE_LENGTH];
    my_own_strncpy(headerLineBuffer, headerLine.c_str(), sizeof(headerLineBuffer) - 1);
    headerLineBuffer[sizeof(headerLineBuffer) - 1] = '\0';

    char* token = strtok_s(headerLineBuffer, ",", &context);
    while (token && headerCount < MAX_COLUMNS) {
        my_own_strncpy(headers[headerCount], token, sizeof(headers[headerCount]) - 1);
        headers[headerCount][sizeof(headers[headerCount]) - 1] = '\0';
        headerCount++;
        token = strtok_s(nullptr, ",", &context);
    }

    // Prompt the user for each column value
    cout << "Please enter data for each column:" << endl;
    stringstream userInput;

    for (int i = 0; i < headerCount; ++i) {
        cout << headers[i] << ": ";
        char input[MAX_LINE_LENGTH];
        cin.getline(input, sizeof(input));
        userInput << input;

        if (i < headerCount - 1) {
            userInput << ","; // Add a comma after each column except the last
        }
    }

    // Copy the user input into the data buffer
    string inputData = userInput.str();
    my_own_strncpy(dataBuffer, inputData.c_str(), bufferSize - 1);
    dataBuffer[bufferSize - 1] = '\0'; // Ensure null termination
}
void removeTxtExtension(char* filePath) {
    string filePathStr(filePath);

    // Check if the file path ends with ".txt"
    if (filePathStr.size() >= 4 && filePathStr.substr(filePathStr.size() - 4) == ".txt") {
        filePathStr = filePathStr.substr(0, filePathStr.size() - 4); // Remove ".txt"
        my_own_strncpy(filePath, filePathStr.c_str(), 500);                // Copy back to char array
        filePath[499] = '\0';                                       // Ensure null termination
    }
}

#define MAX_PATH_LENGTH 500
int main()
{
    char folderPath[1024];
    char csvFilePath[1024];

    string currentBranch= std::filesystem::current_path().string();

    char mainProjectPath[MAX_PATH_LENGTH] = { 0 }; // Ensure it is initialized
    char currBranch[MAX_PATH_LENGTH] = { 0 };
    // Get the current path as a string
    std::string currentPath = std::filesystem::current_path().string();

    // Copy the string into the char array safely
    my_own_strncpy(mainProjectPath, currentPath.c_str(), MAX_PATH_LENGTH - 1);
    mainProjectPath[MAX_PATH_LENGTH - 1] = '\0'; // Ensure null termination

    // Print the path
    std::cout << "Main Project Path: " << mainProjectPath << std::endl;



    cout << "Enter the path to the CSV file: ";
    cin >> csvFilePath;



    my_own_strcpy(folderPath, "Main");
    cout << "Creating a Main Branch..." << endl;
    createDirectory(folderPath);
    moveFile(csvFilePath, folderPath);
    changeWorkingDirectory(folderPath);
    currentBranch = std::filesystem::current_path().string();
    cout << "current branch "<<currentBranch << endl;
    createDirectory("My Main Directory");
    createDirectory("Working Directory");
    moveFile(csvFilePath, "Working Directory");
    changeWorkingDirectory("Working Directory");
    

    AVL_Tree AVLtree;
    BTree btree;
    RB_Tree RBtree;

    tree* Treeptr = nullptr;



    ifstream file(csvFilePath);
    if (!file.is_open()) {
        cerr << "Error: Unable to open file " << csvFilePath << "\n";
        return 1;
    }

    displayCSVHeaders(csvFilePath);
    int keyColumnIndex = -1;
    cout << "Select the column index to use as the key: ";
    cin >> keyColumnIndex;
    int order = -1;
    int TreeType = -1;
    do {
        cout << "Select the tree you would like to use: Enter 1 for AVL, 2 for B-Tree and 3 for Red-Black: ";
        cin >> TreeType;

        switch (TreeType) {
        case 1: {
            Treeptr = &AVLtree;
            cout << "AVL Tree selected" << endl;
            break;
        }
        case 2:
            cout << "B-tree selected" << endl;

            do {
                cout << "Enter the order of B-Tree ";
                cin >> order;
            } while (order < 1);

            btree.BTreeConstructor(order);
            Treeptr = &btree;
            break;
        case 3: {
            Treeptr = &RBtree;
            cout << "Red-Black Tree selected" << endl;
            break;
        }
        default:
            cout << "Invalid choice. Please select 1, 2, or 3." << endl;
        }
    } while (TreeType != 1 && TreeType != 2 && TreeType != 3);

    char line[1024];
    int lineNum = 0;
    while (file.getline(line, sizeof(line)))
    {
        if (lineNum == 0) {
            ++lineNum;
            continue;
        }

        char key[1024], data[1024];
        if (processRow(line, keyColumnIndex, key, data))
        {
            Treeptr->insert(key, data);
        }
        else
        {
            cerr << "Error: Could not process row " << lineNum << ".\n";
        }
        ++lineNum;
    }

    file.close();
    Treeptr->print_tree();
    cout << csvFilePath << endl;
    cout << mainProjectPath << endl;
    moveFile(csvFilePath, mainProjectPath);
    const int maxLength = 256;
    char key[maxLength];
    
    int choice = -1;
    fs::path current = fs::current_path();
    GitCommands gitCommands;
    gitCommands.commitChanges("This is the Initial Commit");
    while (1) {
        cout << endl << endl << endl << endl;
        choice = gitCommands.displayOptions();
        cout << endl;
        switch (choice) {
        case 1: {
            changeWorkingDirectory(mainProjectPath);
            cout << "Enter the name of the folder you want to create: ";
            cin >> folderPath;
            createDirectory(folderPath);
            copyFolder("Main", folderPath);
            changeWorkingDirectory(folderPath);
            currentBranch = std::filesystem::current_path().string();
            cout << "current branch " << currentBranch << endl;
            changeWorkingDirectory("Working Directory");
            

            break;
        }
        case 2:
            char currentPath[1024];
            // Use std::filesystem to get the current path
            current = fs::current_path();  // Current working directory
            // Convert path to std::string, then to C-style string
            my_own_strcpy(currentPath, current.string().c_str());

            cout << "Current path: " << currentPath << endl;
            changeWorkingDirectory(mainProjectPath);
            changeWorkingDirectory("Main");
            
            copyFolder(currentPath, "My Main Directory");
            my_own_strcpy(currentPath, current.string().c_str());
            char commitMessage[maxLength];
            cout << "Enter commit message: ";
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cin.getline(commitMessage, maxLength);
            gitCommands.commitChanges(commitMessage);
            changeWorkingDirectory("Working Directory");
            break;
        case 3:
        {
            my_own_strncpy(currBranch, currentBranch.c_str(), MAX_PATH_LENGTH - 1);
            currBranch[MAX_PATH_LENGTH - 1] = '\0'; // Ensure null termination
            changeWorkingDirectory(currBranch);
            deleteFilesInDirectory("My Main Directory");
            copyFolder("Working Directory", "My Main Directory");
            changeWorkingDirectory("Working Directory");

            break;
        }
        case 4: {
            changeWorkingDirectory(mainProjectPath);
            cout << "Enter the name of the branch you want to switch to: ";
            cin >> folderPath;

            //moveFile(csvFilePath, folderPath);
            changeWorkingDirectory(folderPath);
            current = fs::current_path();  // Current working directory
            // Convert path to std::string, then to C-style string
            my_own_strcpy(currentPath, current.string().c_str());
            changeWorkingDirectory("Working Directory");
            break;
        }
        case 5: {
            changeWorkingDirectory(mainProjectPath);
            gitCommands.displayCommitHistory();
            break;
        }
        case 6:
        {
            changeWorkingDirectory(mainProjectPath);
            cout << "Enter the name of the branch you want to delete: ";
            cin >> folderPath;
            deleteFolder(folderPath);
            changeWorkingDirectory(mainProjectPath);
            break;
        }
        case 7: {
            // Use a char array instead of std::string for currentPath
            char currentPath[1024];
            // Get the current path using filesystem and convert to C-style string
            fs::path current = fs::current_path();
            my_own_strcpy(currentPath, current.string().c_str());  // Copy the current path into char array

            changeWorkingDirectory(mainProjectPath);
            ifstream file(csvFilePath);
            if (!file.is_open()) {
                cerr << "Error: Unable to open file " << csvFilePath << "\n";
                return 1;
            }
            displayCSVHeaders(csvFilePath);
            changeWorkingDirectory(currentPath);  // Change back to the previous path

            cout << "Enter the Category number on which you would like to perform operations on: ";
            int categoryNum = -1;
            cin >> categoryNum;
            if (categoryNum < keyColumnIndex) {

            }
            else {
                categoryNum--;
            }
            Treeptr->displayOptions(categoryNum);
            break;
        }

        case 8: {
            char currentPath[1024];
            my_own_strcpy(currentPath, fs::current_path().string().c_str());  // Get and copy current path
            changeWorkingDirectory(mainProjectPath);

            char targetFilePath[500];
            cout << "Enter the file path where the data should be added: ";
            cin >> targetFilePath;
            moveFile(csvFilePath, currentPath);
            changeWorkingDirectory(currentPath);
            if (fs::exists(targetFilePath)) {
                cout << "File already exists. Adding data..." << endl;

                cin.ignore(); // Clear the input buffer
                addDataToSpecificFile(csvFilePath, targetFilePath); // Add data to the existing file
                moveFile(csvFilePath, mainProjectPath);            // Move the file back to the main project path
            }
            else {
                cout << "File does not exist. Adding it to the tree..." << endl;

                // Prompt for data using the CSV headers
                char data[MAX_LINE_LENGTH];
                promptUserForDataFromCSVHeaders(csvFilePath, data, sizeof(data));

                // Add the file to the tree
                removeTxtExtension(targetFilePath);
                Treeptr->insert(targetFilePath, data); // Assuming Treeptr handles insertion logic, including file creation

                cout << "New file created and added to the tree: " << targetFilePath << endl;
            }
            moveFile(csvFilePath, mainProjectPath);
            break;
        }

        case 9: {
            char currentPath[1024];
            // Get and display the current working directory
            my_own_strcpy(currentPath, fs::current_path().string().c_str());
            cout << currentPath << endl;

            cout << "Enter the Key you would like to remove: ";
            cin >> key;

            Treeptr->delete_node(key);
            break;
        }
        case 10: {
            char currentPath[1024];
            // Get and display the current working directory
            my_own_strcpy(currentPath, fs::current_path().string().c_str());
            cout << currentPath << endl;
            break;
        }
        case 11: {
            break;
        }

        default:
            cout << "Invalid choice." << endl;
        }
        if (choice == 11) {
            break;
        }

    }

    return 0;
}