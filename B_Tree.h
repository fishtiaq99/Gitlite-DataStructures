#pragma once
#include <iostream>
#include <fstream>
#include <sstream>
#include <filesystem>
#include "thePointer.h"
using namespace std;

//0 for size
//1 for isleaf
//2 for key



class BTreeNode
{
public:
    int k;                  // order of the B-tree, which determines the maximum number of keys and children
    int size;               // current number of keys in the node
    char** keys;            // array to store keys in the node (max of k keys)
    char** children;        // array to store paths to child nodes (max of k+1 children)
    bool isLeaf;            // flag to indicate if the node is a leaf node (no children)

    // constructor to initialize the node with a specific order
    BTreeNode(int order)
    {
        k = order;                          // set the order of the tree
        this->size = 0;                     // initially, the node has no keys
        keys = new char* [k + 1];            // allocate space for k+1 keys
        for (int i = 0; i < k + 1; i++)
        {
            keys[i] = new char[200];         // allocate space for each key (200 characters max)
            my_own_strcpy(keys[i], "-1");    // initialize each key with a placeholder value
        }

        children = new char* [k + 2];         // allocate space for k+2 children (one more than keys)
        for (int i = 0; i < k + 2; i++)
        {
            children[i] = new char[200];     // allocate space for each child (200 characters max)
            my_own_strcpy(children[i], "NULL");  // initialize each child with a placeholder value
        }
        isLeaf = true;                       // initially, assume the node is a leaf node
    }

    // function to move data up from the child node to the parent node
    void moveDataUp(const char* parent, const char* child, int extraction, int insertion)
    {
        // open the files for child and parent
        fstream childfile(child);
        fstream parentfile(parent);
        char childline[1024];    // temporary buffer to read each line from the child file
        char temp_parent[100];   // temporary path for parent file
        my_own_strcpy(temp_parent, parent);
        my_own_strcat(temp_parent, ".tmp");  // create a temporary file for the parent

        ofstream tempParentFile(temp_parent);   // open the temp file for writing

        int childkeysPassed = 0;
        // skip the first 2*k + 6 lines in the child file (some setup/formatting lines)
        for (int i = 0; i < 2 * k + 6; i++)
        {
            childfile.getline(childline, 1024);  // read each line in the child file
        }

        // move through the child file to find the extraction point
        while (childfile.getline(childline, 1024))
        {
            if (std::strcmp(childline, "#") == 0)
            {
                childkeysPassed++;
            }
            if (childkeysPassed == extraction)
            {
                break;  // stop when we reach the extraction point
            }
        }

        int parentkeysPassed = 0;
        char parentLine[1024];   // temporary buffer for reading the parent file
        // move through the parent file to insert the extracted data at the right position
        while (parentfile.getline(parentLine, 1024))
        {
            if (my_own_strcmp(parentLine, "#") == 0)
            {
                parentkeysPassed++;
            }
            if (parentkeysPassed == insertion)
            {
                tempParentFile << parentLine << endl;  // write parent line to temp file
                // add the child data after the parent data at the specified point
                while (childfile.getline(childline, 1024))
                {
                    if (my_own_strcmp(childline, "#") == 0)
                    {
                        break;
                    }
                    tempParentFile << childline << endl;
                }
                parentkeysPassed++;
            }
            else
                tempParentFile << parentLine << endl;  // write the remaining parent data
        }

        parentfile.close();
        tempParentFile.close();

        // try renaming the temporary parent file to replace the original parent file
        try
        {
            filesystem::rename(temp_parent, parent);
        }
        catch (const std::filesystem::filesystem_error& e)
        {
            std::cerr << "Error renaming file: " << e.what() << std::endl;
        }

        // reset the file pointer for child and create a temporary file for the child
        childfile.seekg(std::ios::beg);
        char tempChildFilePath[100];  // temporary path for child file
        my_own_strcpy(tempChildFilePath, child);
        my_own_strcat(tempChildFilePath, ".tmp");

        ofstream tempChildFile(tempChildFilePath);  // open the temp file for writing

        childkeysPassed = 0;
        // move through the child file to find the extraction point
        while (childfile.getline(childline, 100))
        {
            if (my_own_strcmp(childline, "#") == 0)
            {
                childkeysPassed++;
            }
            if (childkeysPassed == extraction)
            {
                // skip over the extracted line and write the rest of the child data
                if (my_own_strcmp(childline, "#") == 0)
                {
                    tempChildFile << childline << endl;
                    childkeysPassed++;
                    break;
                }
                continue;
            }
            tempChildFile << childline << endl;  // write the remaining child data
        }

        // write placeholders for remaining spaces in the child file
        for (int i = extraction; i <= k; i++)
        {
            tempChildFile << "#" << std::endl;
        }

        childfile.close();
        tempChildFile.close();

        // try renaming the temporary child file to replace the original child file
        try
        {
            filesystem::rename(tempChildFilePath, child);
        }
        catch (const std::filesystem::filesystem_error& e)
        {
            std::cerr << "Error renaming file: " << e.what() << std::endl;
        }
    }

    // function to insert a key and a child into the current node
    void insertKey(const char* key, const char* child)
    {
        int index;
        // find the correct index where the new key should be inserted
        for (index = size - 1; index >= 0; index--)
        {
            if (my_own_strcmp(key, keys[index]) < 0)
            {
                // shift the existing keys and children to make space for the new key
                my_own_strcpy(keys[index + 1], keys[index]);
                my_own_strcpy(children[index + 2], children[index + 1]);
            }
            else
            {
                break;
            }
        }
        // insert the new key and child at the correct index
        my_own_strcpy(keys[index + 1], key);
        my_own_strcpy(children[index + 2], child);
        size++;  // increase the size of the node
    }

    // overloaded insert function that also moves data up from child to parent node
    void insertKey(const char* key, const char* newChild, const char* child, const char* parent, int extraction)
    {
        int index;
        // find the correct index for the new key
        for (index = size - 1; index >= 0; index--)
        {
            if (my_own_strcmp(key, keys[index]) < 0)
            {
                // shift the existing keys and children to make space for the new key
                my_own_strcpy(keys[index + 1], keys[index]);
                my_own_strcpy(children[index + 2], children[index + 1]);
            }
            else
            {
                break;
            }
        }
        // insert the new key and new child
        my_own_strcpy(keys[index + 1], key);
        my_own_strcpy(children[index + 2], newChild);
        size++;  // increase the size of the node
        moveDataUp(parent, child, extraction, index + 1);  // move data from child to parent
    }

    // function to check if the node exceeds its maximum allowed size
    bool exceededMax()
    {
        return (this->size > k);  // check if the current size exceeds the max (k)
    }

};

class BTree : public tree
{
private:

    void shiftData(const char* left, const char* right, BTreeNode* leftNode, BTreeNode* rightNode)
    {

        ofstream rightfile(right);
        fstream leftfile(left);
        char line[1024];  // buffer to read each line

        // Write meta data to the right node's file
        rightfile << to_string(k) << endl;
        rightfile << to_string(rightNode->size) << endl;
        rightfile << to_string(rightNode->isLeaf) << endl;

        for (int i = 0; i < k + 1; i++)
        {
            rightfile << rightNode->keys[i] << endl;
        }

        for (int i = 0; i < k + 2; i++)
        {
            rightfile << rightNode->children[i] << endl;
        }

        int keysPassed = 0;

        while (leftfile.getline(line, 1024))
        {

            if (keysPassed >= (leftNode->size / 2) + 1)
            {
                rightfile << line << endl;
            }
            if (my_own_strcmp(line, "#") == 0)
            {
                keysPassed++;
            }
        }

        for (int i = (leftNode->size / 2); i <= k; i++)
        {
            rightfile << "#" << endl;
        }

        //leftfile.close();
        //leftfile.open(leftNodePath);
        leftfile.clear();
        leftfile.seekg(0, ios::beg);
        leftfile.seekp(0, ios::beg);

        char tempFilePath[1024];
        my_own_strcpy(tempFilePath, left);
        my_own_strcat(tempFilePath, ".tmp");

        ofstream tempFile(tempFilePath, std::ios::trunc);
        keysPassed = 0;

        // Clear left child data
        while (leftfile.getline(line, 1024))
        {
            tempFile << line << endl;
            if (my_own_strcmp(line, "#") == 0)
            {
                keysPassed++;
            }
            if (keysPassed >= (leftNode->size / 2) + 1)
            {
                break;
            }
        }

        for (int i = (leftNode->size / 2) + 1; i < (leftNode->size); i++)
        {
            tempFile << "#" << endl;
        }

        leftfile.close();
        rightfile.close();
        tempFile.close();

        try {
            std::filesystem::rename(tempFilePath, left);
        }
        catch (const std::filesystem::filesystem_error& e)
        {
            std::cerr << "Error renaming file: " << e.what() << std::endl;
        }
    }


    void splitNode(BTreeNode* curr, BTreeNode* leftNode, int childIndex, const char* thisNodePath)
    {

        BTreeNode* rightNode = new BTreeNode(k);

        rightNode->size = 0;
        rightNode->isLeaf = leftNode->isLeaf;

        int i;
        for (i = (leftNode->size / 2) + 1; i < (leftNode->size); i++)
        {
            my_own_strcpy(rightNode->keys[i - (leftNode->size / 2 + 1)], leftNode->keys[i]);
            my_own_strcpy(leftNode->keys[i], "-1");
            my_own_strcpy(rightNode->children[i - (leftNode->size / 2 + 1)], leftNode->children[i]);
            rightNode->size++;
        }
        my_own_strcpy(rightNode->children[i - (leftNode->size / 2 + 1)], leftNode->children[i]);

        char rightNodePath[1024];
        my_own_strcpy(rightNodePath, "node");
        my_own_strcat(rightNodePath, std::to_string(numNodes).c_str());
        my_own_strcat(rightNodePath, ".txt");
        numNodes++; // Assign accordingly

        int midIndex = (leftNode->size / 2);

        shiftData(curr->children[childIndex], rightNodePath, leftNode, rightNode);

        curr->insertKey(leftNode->keys[midIndex], rightNodePath, curr->children[childIndex], thisNodePath, leftNode->size / 2);

        my_own_strcpy(leftNode->keys[midIndex], "-1");
        leftNode->size = leftNode->size / 2;

        delete rightNode;

    }


    void readNodeMetaData(const char* thisNodePath, BTreeNode* thisNode)
    {

        ifstream file(thisNodePath);

        char line[1024];

        file.getline(line, 1024);
        // GET ORDER

        file.getline(line, 1024);
        thisNode->size = std::stoi(line);

        file.getline(line, 1024);
        thisNode->isLeaf = std::stoi(line);

        for (int i = 0; i < k + 1; i++) {
            file.getline(line, 1024);
            my_own_strcpy(thisNode->keys[i], line);
        }

        for (int i = 0; i < k + 2; i++) {
            file.getline(line, 1024);
            my_own_strcpy(thisNode->children[i], line);
        }
        file.close();
    }


    void writeNodeData(const char* thisNodePath, BTreeNode* thisNode, int appendIndex, const char* newRecord)
    {

        ifstream file(thisNodePath);

        char line[1024];
        char tempFilePath[1024];
        my_own_strcpy(tempFilePath, thisNodePath);
        my_own_strcat(tempFilePath, ".tmp");

        ofstream tempFile(tempFilePath);

        // Write meta data
        tempFile << to_string(k) << endl;
        tempFile << to_string(thisNode->size) << endl;
        tempFile << to_string(thisNode->isLeaf) << endl;

        for (int i = 0; i < k + 1; i++)
        {
            tempFile << thisNode->keys[i] << endl;
        }

        for (int i = 0; i < k + 2; i++)
        {
            tempFile << thisNode->children[i] << endl;
        }

        // Skip meta data lines
        for (int i = 0; i < 2 * k + 6; i++)
        {
            file.getline(line, 1024);
        }

        int keysPassed = 0;
        bool added = false;

        // Write to new file
        while (file.getline(line, 1024))
        {

            if ((keysPassed == appendIndex) && !added && my_own_strcmp(newRecord, "") != 0)
            {
                tempFile << newRecord << endl;
                added = true;
            }

            if (my_own_strcmp(line, "#") == 0) {
                keysPassed++;
            }

            tempFile << line << endl;
        }

        file.close();
        tempFile.close();

        // Rename the temporary file to replace the original
        try
        {
            std::filesystem::rename(tempFilePath, thisNodePath);
        }
        catch (const std::filesystem::filesystem_error& e)
        {
            std::cerr << "Error renaming file: " << e.what() << std::endl;
        }
    }


    char* makeNewRoot(BTreeNode* newNode, BTreeNode* leftNode, const char* leftNodePath)
    {
        BTreeNode* rightNode = new BTreeNode(k);

        rightNode->size = 0;
        rightNode->isLeaf = leftNode->isLeaf;

        int i;
        for (i = (leftNode->size / 2) + 1; i < (leftNode->size); i++)
        {
            my_own_strcpy(rightNode->keys[i - (leftNode->size / 2 + 1)], leftNode->keys[i]);
            my_own_strcpy(leftNode->keys[i], "-1");
            my_own_strcpy(rightNode->children[i - (leftNode->size / 2 + 1)], leftNode->children[i]);
            my_own_strcpy(leftNode->children[i], "NULL");
            rightNode->size++;
        }
        my_own_strcpy(rightNode->children[i - (leftNode->size / 2 + 1)], leftNode->children[i]);
        my_own_strcpy(leftNode->children[i], "NULL");

        char rightNodePath[1024];
        my_own_strcpy(rightNodePath, "node");
        my_own_strcat(rightNodePath, to_string(numNodes).c_str());
        my_own_strcat(rightNodePath, ".txt");
        numNodes++;

        shiftData(leftNodePath, rightNodePath, leftNode, rightNode);
        newNode->insertKey(leftNode->keys[leftNode->size / 2], rightNodePath);

        int midIndex = leftNode->size / 2;
        my_own_strcpy(leftNode->keys[leftNode->size / 2], "-1");
        leftNode->size = leftNode->size / 2;

        char newRootPath[1024];
        my_own_strcpy(newRootPath, "node");
        my_own_strcat(newRootPath, to_string(numNodes).c_str());
        my_own_strcat(newRootPath, ".txt");
        numNodes++;

        writeNodeData(newRootPath, newNode, 0, "");

        fstream childfile(leftNodePath);
        fstream parentfile(newRootPath);
        char childline[1024];

        char tempParentFilePath[1024];
        my_own_strcpy(tempParentFilePath, newRootPath);
        my_own_strcat(tempParentFilePath, ".tmp");

        ofstream tempParentFile(tempParentFilePath);

        int keysPassed = 0;
        bool adding = false;

        // Skip meta data lines
        for (int i = 0; i < 2 * k + 6; i++)
        {
            childfile.getline(childline, 1024);
        }

        while (childfile.getline(childline, 1024))
        {
            if (my_own_strcmp(childline, "#") == 0)
            {
                keysPassed++;
            }
            if (keysPassed == midIndex)
            {
                break;
            }
        }

        char parentLine[1024];
        for (int i = 0; i < 2 * k + 6; i++)
        {
            parentfile.getline(parentLine, 1024);
            tempParentFile << parentLine << endl;
        }

        while (childfile.getline(childline, 1024))
        {
            if (my_own_strcmp(childline, "#") == 0)
            {
                tempParentFile << childline << endl;
                break;
            }
            tempParentFile << childline << endl;
        }

        for (int i = 0; i < k; i++)
        {
            tempParentFile << "#" << endl;
        }

        parentfile.close();
        tempParentFile.close();

        // Rename the temporary file to replace the original
        try
        {
            std::filesystem::rename(tempParentFilePath, newRootPath);
        }
        catch (const std::filesystem::filesystem_error& e)
        {
            std::cerr << "Error renaming file: " << e.what() << std::endl;
        }

        childfile.clear();
        childfile.seekg(0, ios::beg);
        childfile.seekp(0, ios::beg);
        char tempChildFilePath[1024];
        my_own_strcpy(tempChildFilePath, leftNodePath);
        my_own_strcat(tempChildFilePath, ".tmp");

        ofstream tempChildFile(tempChildFilePath);

        keysPassed = 0;

        while (childfile.getline(childline, 1024))
        {

            if (keysPassed == midIndex)
            {
                if (my_own_strcmp(childline, "#") == 0)
                {
                    tempChildFile << childline << endl;
                    keysPassed++;
                }
                continue;
            }
            if (my_own_strcmp(childline, "#") == 0)
            {
                keysPassed++;
            }
            tempChildFile << childline << endl;
        }

        childfile.close();
        tempChildFile.close();

        try
        {
            std::filesystem::rename(tempChildFilePath, leftNodePath);
        }
        catch (const std::filesystem::filesystem_error& e)
        {
            std::cerr << "Error renaming file: " << e.what() << std::endl;
        }

        delete rightNode;
        return newRootPath;
    }

public:

    char rootFilePath[1024];
    int numNodes;
    int k;
    BTree(){}
    void BTreeConstructor(int order)
    {
        k = order;
        numNodes = 1;
        my_own_strcpy(rootFilePath, "node");
        my_own_strcat(rootFilePath, to_string(numNodes).c_str());
        my_own_strcat(rootFilePath, ".txt");
        numNodes++;
        ofstream file(rootFilePath);

        file << k << endl;
        file << 0 << endl;
        file << 1 << endl;
        for (int i = 0; i < k + 1; i++)
        {
            file << "-1" << endl;
        }
        for (int i = 0; i < k + 2; i++)
        {
            file << "NULL" << endl;
        }
        for (int i = 0; i < k + 1; i++)
        {
            file << "#" << endl;
        }
    }

    void insert(const char* key, const char* newRecord) override
    {
        BTreeInsertInNode(rootFilePath, key, newRecord);
        BTreeNode* curr = new BTreeNode(k);
        readNodeMetaData(rootFilePath, curr);
        if (curr->exceededMax())
        {

            BTreeNode* newNode = new BTreeNode(k);
            newNode->children[0] = rootFilePath;
            newNode->isLeaf = false;

            char newNodePath[1024];
            my_own_strcpy(newNodePath, makeNewRoot(newNode, curr, rootFilePath));
            writeNodeData(rootFilePath, curr, 0, "");
            my_own_strcpy(rootFilePath, newNodePath);
            //rootFilePath = newNodePath;
            delete newNode;
        }
        else
        {
            writeNodeData(rootFilePath, curr, 0, "");
        }

        delete curr;
    }

    void BTreeInsertInNode(char* currNodePath, const char* key, const char* newRecord)
    {
        int index;
        BTreeNode* curr = new BTreeNode(k);
        readNodeMetaData(currNodePath, curr);

        for (index = curr->size - 1; index >= 0; index--)
        {
            if (my_own_strcmp(key, curr->keys[index]) == 0)
            {
                writeNodeData(currNodePath, curr, index, newRecord);
                return;
            }
            if (my_own_strcmp(key, curr->keys[index]) > 0)
            {
                break;
            }
        }

        if (curr->isLeaf)
        {
            curr->insertKey(key, "NULL"); //this one's done, I believe
            writeNodeData(currNodePath, curr, index + 1, newRecord);
            delete curr;
            return;
        }

        char childPath[1024];
        my_own_strcpy(childPath, curr->children[index + 1]);
        delete curr;
        curr = nullptr;
        BTreeInsertInNode(childPath, key, newRecord);
        curr = new BTreeNode(k);
        readNodeMetaData(currNodePath, curr);

        BTreeNode* leftNode = new BTreeNode(k);
        readNodeMetaData(curr->children[index + 1], leftNode);

        if (leftNode->exceededMax())
        {
            splitNode(curr, leftNode, index + 1, currNodePath);
        }
        writeNodeData(curr->children[index + 1], leftNode, 0, "");
        delete leftNode;
        writeNodeData(currNodePath, curr, 0, "");
        delete curr;
    }
    void print_tree(const char* nodePath, int level = 0)
    {
        // Read the node metadata from the file
        BTreeNode* node = new BTreeNode(k);
        readNodeMetaData(nodePath, node);

        // Indentation for tree structure
        for (int i = 0; i < level; i++) {
            std::cout << "    ";
        }

        // Print keys in the current node
        std::cout << "[ ";
        for (int i = 0; i < node->size; i++) {
            if (my_own_strcmp(node->keys[i], "-1") != 0) {
                std::cout << node->keys[i];
                if (i < node->size - 1) std::cout << ", ";
            }
        }
        std::cout << " ]" << std::endl;

        // Recursively print children if the node is not a leaf
        if (!node->isLeaf) {
            for (int i = 0; i <= node->size; i++) {
                if (my_own_strcmp(node->children[i], "NULL") != 0) {
                    print_tree(node->children[i], level + 1);
                }
            }
        }

        delete node;
    }
};

