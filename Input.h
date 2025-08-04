#include <iostream>
#include <fstream>
#include <sstream>
#include <filesystem>
using namespace std;

void displayCSVHeaders(char* file_path)
{
    // open the file at the given filePath
    std::ifstream file(file_path);

    // if the file can't be opened, print an error and return
    if (!file.is_open())
    {
        cerr << "Error: Unable to open file " << file_path << "\n";
        return;
    }

    // create a buffer to hold one line of data from the file
    char buffer[1024];

    // read the first line (header) of the CSV file into the buffer
    if (file.getline(buffer, sizeof(buffer)))
    {
        // tokenize the line based on commas to separate columns
        char* column = my_own_strtok(buffer, ",");
        int index = 0;  // start counting the columns from 0

        // print out the column names along with their index
        cout << "Available columns:\n";
        while (column != nullptr)
        {
            cout << index << ": " << column << "\n";  // print the column index and its name
            ++index;  // move to the next column
            column = my_own_strtok(nullptr, ",");  // get the next column
        }
    }

    // close the file after reading
    file.close();
}

// function to process each row in the CSV file
bool processRow(char* row, int index, char* key, char* data)
{
    bool insideQuotes = false;  // flag to track if we're inside quotes (to handle quoted fields)
    char* start = row;     // pointer to the start of the current token (field)
    int column_index = 0;        // to track the current column number

    // clear the key and data fields to prepare for processing
    key[0] = '\0';  // clear key
    if (data != nullptr)
    {
        data[0] = '\0';  // clear data
    }

    // iterate over each character in the row
    for (char* p = row; *p != '\0'; ++p)
    {
        if (*p == '"')
        {
            // toggle the insideQuotes flag when encountering a quote
            insideQuotes = !insideQuotes;
        }
        else if (*p == ',' && !insideQuotes)
        {
            // when a comma is found outside quotes, process the token (field)
            if (column_index == index) {
                // if this is the key column, extract the key value
                my_own_strncpy(key, start, p - start);
                key[p - start] = '\0';  // ensure null termination
            }
            else
            {
                // if this is not the key column, append to the data
                if (my_own_strlen(data) > 0)
                {
                    my_own_strcat(data, ",");  // add a comma separator if data already has something
                }
                my_own_strncat(data, start, p - start);  // append the field to data
            }
            ++column_index;  // move to the next column
            start = p + 1;  // move to the start of the next field
        }
    }

    // handle the last field after the loop ends (because the last field doesn't end with a comma)
    if (column_index == index)
    {
        // if the last field is the key column, copy the key
        my_own_strncpy(key, start, row + strlen(row) - start);
        key[row + strlen(row) - start] = '\0';  // ensure null termination
    }
    else
    {
        // if it's not the key column, append to data
        if (my_own_strlen(data) > 0)
        {
            my_own_strcat(data, ",");  // add a comma if there is data already
        }
        my_own_strncat(data, start, row + strlen(row) - start);  // append the field to data
    }

    // return true if the key was successfully extracted, otherwise false
    return key[0] != '\0';  // key will be empty if no key was found
}

