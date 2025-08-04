
#include <iostream>
#include <fstream>
#include <sstream>
#include "String.h"
#include "thePointer.h"
#include <filesystem>
using namespace std;

namespace AVLFileUtils
{

    // function to read a field from a file by matching the key
    char* reading(const char* file_path, const char* key)
    {
        std::ifstream file(file_path);
        char line[1024];
        char key_plus_equal[1024];

        // creating the key with the '=' character appended
        my_own_strcpy(key_plus_equal, key);
        my_own_strcat(key_plus_equal, "=");

        // read each line in the file and check if it matches the key
        while (file.getline(line, sizeof(line)))
        {
            // if the line starts with the key, return the value part
            if (my_own_strncmp(line, key_plus_equal, my_own_strlen(key_plus_equal)) == 0)
            {
                char* value = my_own_strdup(line + my_own_strlen(key_plus_equal));
                return value; // return the value found
            }
        }

        return nullptr; // return null if the key was not found
    }

    // function to append data to a file
    void appending_data(const char* file_path, const char* data)
    {
        // open the file in append mode
        std::ofstream file(file_path, std::ios::app);
        if (file.is_open())
        {
            file << data << "\n"; // write the data followed by a newline
            file.close(); // close the file
        }
    }

    // function to write or update a key-value pair in a file
    void writing(const char* file_path, const char* key, const char* val)
    {
        // open the file for reading
        std::ifstream file(file_path);
        if (!file.is_open())
        {
            return; // if file can't be opened, exit the function
        }

        char temp[256];
        my_own_strcpy(temp, file_path);
        my_own_strcat(temp, ".tmp"); // create a temporary file name

        // open the temporary file for writing
        std::ofstream temp_file(temp);
        if (!temp_file.is_open())
        {
            file.close();
            return; // exit if the temp file can't be opened
        }

        char line[1024];
        bool updated = false;

        // read each line from the original file
        while (file.getline(line, sizeof(line)))
        {
            // if the line starts with the key, update it with the new value
            if (my_own_strncmp(line, key, my_own_strlen(key)) == 0 && line[my_own_strlen(key)] == '=')
            {
                if (val == nullptr)
                {
                    temp_file << key << "=" << "" << "\n";
                }
                else
                {
                    temp_file << key << "=" << val << "\n";
                }
                updated = true;
            }
            else
            {
                temp_file << line << "\n"; // copy the line as it is
            }
        }

        // if the key was not found, add the key-value pair at the end
        if (!updated)
        {
            temp_file << key << "=" << val << "\n";
        }

        file.close();
        temp_file.close();

        try
        {
            // replace the original file with the updated one
            filesystem::rename(temp, file_path);
        }
        catch (const std::filesystem::filesystem_error& e)
        {
            // handle any errors during renaming the file
            cerr << "Error renaming file: " << e.what() << endl;
        }
    }

    // function to create a new node file with initial details
    void creating_node(const char* file_path, const char* key,const char* Hash, int height, const char* parent, const char* left, const char* right, const char* data)
    {
        // create and open the file
        std::ofstream file(file_path);
        file << "key=" << key << "\n"; // write key-value pair for key
        file << "Hash=" << Hash<<"\n"; //Write the Hash value
        file << "height=" << height << "\n"; // write height
        file << "parent=" << parent << "\n"; // write parent path
        file << "left=" << left << "\n"; // write left child path
        file << "right=" << right << "\n"; // write right child path
        file << "data=\n" << data << "\n"; // write the data
        file.close(); // close the file after writing
    }

};

class AVL_Tree:public tree
{
private:
    char* rootFilePath; // variable to store the root file path

    // function to get the value of a specific field from the file
    char* getting(const char* file_path, const char* field)
    {
        // use the reading function to fetch the value corresponding to the field from the file
        char* value = AVLFileUtils::reading(file_path, field);
        return value; // return the value fetched
    }

    // function to set a specific field in the file with a new value
    void setting(const char* file_path, const char* field, const char* val)
    {
        // use the writing function to set the field in the file to the provided value
        AVLFileUtils::writing(file_path, field, val);
    }

    // function to get the height of the node from the file
    int get_height(const char* file_path)
    {
        // fetch the height field value from the file
        char* height_str = getting(file_path, "height");

        // convert the height string to an integer; if height is not found, default to 0
        int height = height_str ? atoi(height_str) : 0;
        return height; // return the height value
    }

    // function to update the height of a node in the file based on the heights of its children
    void update_height(const char* file_path)
    {
        if (!file_path) // check if the file path is valid
        {
            return; // exit if the file path is null or invalid
        }

        // fetch the paths of the left and right child nodes
        char* left = getting(file_path, "left");
        char* right = getting(file_path, "right");

        // calculate the new height by taking the maximum height of the children and adding 1
        int new_height = 1 + std::max(get_height(left), get_height(right));

        // update the height field in the file with the new height value
        setting(file_path, "height", to_string(new_height).c_str());
    }

    // this function inserts a node in the AVL tree based on the key
    char* insert_node(char* file_path, const char* key, const char* data, const char* parent)
    {
        if (!file_path || my_own_strlen(file_path) == 0)
        {
            // if the file path doesn't exist, create a new node file with the given key
            char new_path[256]; 
            char Hash[256];
            ////////////Call the Hash Func///////////////

            sprintf_s(new_path, "%s.txt", key); // generate a new file path using the key
            AVLFileUtils::creating_node(new_path, key,Hash, 1, parent, "", "", data); // create the node file
            char* new_copy = my_own_strdup(new_path); // return a copy of the new file path
            return new_copy;
        }

        // if the file path exists, compare the current node's key with the one we're inserting
        char* key1 = getting(file_path, "key");
        if (my_own_strcmp(key, key1) < 0)
        {
            // if the key is smaller, insert the node into the left subtree
            char* left = getting(file_path, "left");
            char* new_left = insert_node(left, key, data, file_path); // recursively insert
            setting(file_path, "left", new_left); // update the left child pointer
        }
        else if (my_own_strcmp(key, key1) > 0)
        {
            // if the key is larger, insert the node into the right subtree
            char* right = getting(file_path, "right");
            char* new_right = insert_node(right, key, data, file_path); // recursively insert
            setting(file_path, "right", new_right); // update the right child pointer
        }

        // after insertion, update the height and balance the node to keep the AVL properties
        update_height(file_path);
        return balance_node(file_path); // balance the tree after insertion
    }

    // this function finds the minimum node (the leftmost leaf) in the tree
    char* find_min(char* file_path)
    {
        char curr[1024];
        my_own_strcpy(curr, file_path); // copy the current node path

        // traverse left until we find a leaf (no left child)
        while (curr[0] != '\0' && getting(curr, "left")[0] != '\0')
        {
            my_own_strcpy(curr, getting(curr, "left")); // move to the left child
        }

        // return a copy of the path of the minimum node
        return my_own_strdup(curr);
    }

    // function to delete a node from the AVL tree based on the key
    char* delete_node(char* file_path, const char* key)
    {
        if (file_path == nullptr || file_path[0] == '\0')
        {
            // invalid file path, return nullptr
            return nullptr;
        }

        // get the key of the current node
        char* key1 = getting(file_path, "key");

        if (my_own_strcmp(key, key1) < 0)
        {
            // key is smaller, delete from the left subtree
            char* left = getting(file_path, "left");
            char* new_left = delete_node(left, key);
            setting(file_path, "left", new_left); // update the left child
        }
        else if (my_own_strcmp(key, key1) > 0)
        {
            // key is larger, delete from the right subtree
            char* right = getting(file_path, "right");
            char* new_right = delete_node(right, key);
            setting(file_path, "right", new_right); // update the right child
        }
        else
        {
            // key matches the current node
            char* left = getting(file_path, "left");
            char* right = getting(file_path, "right");
            char* parent = getting(file_path, "parent");

            if ((left == nullptr || left[0] == '\0') && (right == nullptr || right[0] == '\0'))
            {
                // case 1: no children (leaf node)
                filesystem::remove(file_path); // delete the node's file
                return nullptr;
            }
            else if (left == nullptr || left[0] == '\0')
            {
                // case 2: one child (right child exists)
                setting(right, "parent", parent); // update the child's parent
                filesystem::remove(file_path);   // delete the current node's file
                return right; // return the non-empty child
            }
            else if (right == nullptr || right[0] == '\0')
            {
                // case 2: one child (left child exists)
                setting(left, "parent", parent); // update the child's parent
                filesystem::remove(file_path);  // delete the current node's file
                return left; // return the non-empty child
            }
            else
            {
                // case 3: two children (both exist)
                char* successor = find_min(right);

                // update links for the successor's parent
                char* successor_parent = getting(successor, "parent");
                if (successor_parent != nullptr && successor_parent[0] != '\0')
                {
                    if (my_own_strcmp(getting(successor_parent, "left"), successor) == 0)
                    {
                        // successor is the left child of its parent
                        setting(successor_parent, "left", getting(successor, "right"));
                    }
                    else if (my_own_strcmp(getting(successor_parent, "right"), successor) == 0)
                    {
                        // successor is the right child of its parent
                        setting(successor_parent, "right", getting(successor, "right"));
                    }
                }

                // update links for the successor's children
                char* successor_right = getting(successor, "right");
                if (successor_right != nullptr && successor_right[0] != '\0')
                {
                    setting(successor_right, "parent", successor_parent);
                }

                // update the node-to-be-deleted's children to point to the successor
                setting(successor, "left", getting(file_path, "left"));
                setting(successor, "right", getting(file_path, "right"));
                if (left != nullptr && left[0] != '\0')
                {
                    setting(getting(file_path, "left"), "parent", successor);
                }
                if (right != nullptr && right[0] != '\0')
                {
                    setting(getting(file_path, "right"), "parent", successor);
                }

                // update the parent's child pointer to point to the successor
                if (parent != nullptr && parent[0] != '\0')
                {
                    if (my_own_strcmp(getting(parent, "left"), file_path) == 0)
                    {
                        setting(parent, "left", successor);
                    }
                    else
                    {
                        setting(parent, "right", successor);
                    }
                }

                // delete the node's file
                filesystem::remove(file_path);
                update_height(successor);
                return balance_node_for_deletion(successor);
            }
        }

        update_height(file_path);
        return balance_node_for_deletion(file_path);
    }

    // calculate the balance factor of a node
    int get_bf(const char* file_path)
    {
        if (file_path == nullptr || file_path[0] == '\0')
        {
            // if the file path is empty, the balance factor is 0
            return 0;
        }

        // get the heights of the left and right subtrees
        int left = get_height(getting(file_path, "left"));
        int right = get_height(getting(file_path, "right"));

        // return the balance factor (difference between left and right heights)
        return left - right;
    }

    // perform a right rotation on a node
    char* rotate_right(char* file_path)
    {
        char* left = getting(file_path, "left"); // get the left child
        char* left_right = getting(left, "right"); // get the right child of the left subtree

        // update pointers to perform the rotation
        setting(left, "right", file_path);
        setting(file_path, "left", left_right);


        // update parent paths
        setting(left, "parent", getting(file_path, "parent"));
        setting(file_path, "parent", left);
        if (left_right != nullptr && left_right[0] != '\0')
        {
            setting(left_right, "parent", file_path);
        }

        // update the heights of the rotated nodes
        update_height(file_path);
        update_height(left);

        return left; // return the new root of the rotated subtree
    }

    // perform a left rotation on a node
    char* rotate_left(char* file_path)
    {
        char* right = getting(file_path, "right"); // get the right child
        char* right_left = getting(right, "left"); // get the left child of the right subtree

        // update pointers to perform the rotation
        setting(right, "left", file_path);
        setting(file_path, "right", right_left);


        // update parent paths
        setting(right, "parent", getting(file_path, "parent"));
        setting(file_path, "parent", right);
        if (right_left != nullptr && right_left[0] != '\0')
        {
            setting(right_left, "parent", file_path);
        }

        // update the heights of the rotated nodes
        update_height(file_path);
        update_height(right);

        return right; // return the new root of the rotated subtree
    }

    // perform a right rotation on a node
    char* rotate_right_for_deletion(char* file_path)
    {
        char* left = getting(file_path, "left"); // get the left child
        char* left_right = getting(left, "right"); // get the right child of the left subtree

        // update pointers to perform the rotation
        setting(left, "right", file_path);
        setting(file_path, "left", left_right);

        char* parent = getting(file_path, "parent");
        if (parent != nullptr && parent[0] != '\0')
        {
            setting(parent, "left", left);
        }

        // update parent paths
        setting(left, "parent", getting(file_path, "parent"));
        setting(file_path, "parent", left);
        if (left_right != nullptr && left_right[0] != '\0')
        {
            setting(left_right, "parent", file_path);
        }

        // update the heights of the rotated nodes
        update_height(file_path);
        update_height(left);

        return left; // return the new root of the rotated subtree
    }

    // perform a left rotation on a node
    char* rotate_left_for_deletion(char* file_path)
    {
        char* right = getting(file_path, "right"); // get the right child
        char* right_left = getting(right, "left"); // get the left child of the right subtree

        // update pointers to perform the rotation
        setting(right, "left", file_path);
        setting(file_path, "right", right_left);

        char* parent = getting(file_path, "parent");
        if (parent != nullptr && parent[0] != '\0')
        {
            setting(parent, "right", right);
        }

        // update parent paths
        setting(right, "parent", getting(file_path, "parent"));
        setting(file_path, "parent", right);
        if (right_left != nullptr && right_left[0] != '\0')
        {
            setting(right_left, "parent", file_path);
        }

        // update the heights of the rotated nodes
        update_height(file_path);
        update_height(right);

        return right; // return the new root of the rotated subtree
    }

    // balance a node to ensure the tree remains an avl tree
    char* balance_node(char* file_path)
    {
        if (file_path == nullptr || file_path[0] == '\0')
        {
            // nothing to balance if the file path is empty
            return file_path;
        }

        int bf = get_bf(file_path); // calculate the balance factor

        // if the node is left-heavy
        if (bf > 1)
        {
            if (get_bf(getting(file_path, "left")) < 0)
            {
                // left-right case: perform a left rotation on the left child first
                char* left = getting(file_path, "left");
                setting(file_path, "left", rotate_left(left));
            }
            // left-left case: perform a right rotation
            return rotate_right(file_path);
        }

        // if the node is right-heavy
        if (bf < -1)
        {
            if (get_bf(getting(file_path, "right")) > 0)
            {
                // right-left case: perform a right rotation on the right child first
                char* right = getting(file_path, "right");
                setting(file_path, "right", rotate_right(right));
            }
            // right-right case: perform a left rotation
            return rotate_left(file_path);
        }

        return file_path; // no rotation needed if the balance factor is within [-1, 1]
    }

    char* balance_node_for_deletion(char* file_path)
    {
        if (file_path == nullptr || file_path[0] == '\0')
        {
            // nothing to balance if the file path is empty
            return file_path;
        }

        int bf = get_bf(file_path); // calculate the balance factor

        // if the node is left-heavy
        if (bf > 1)
        {
            if (get_bf(getting(file_path, "left")) < 0)
            {
                // left-right case: perform a left rotation on the left child first
                char* left = getting(file_path, "left");
                setting(file_path, "left", rotate_left_for_deletion(left));
            }
            // left-left case: perform a right rotation
            return rotate_right_for_deletion(file_path);
        }

        // if the node is right-heavy
        if (bf < -1)
        {
            if (get_bf(getting(file_path, "right")) > 0)
            {
                // right-left case: perform a right rotation on the right child first
                char* right = getting(file_path, "right");
                setting(file_path, "right", rotate_right_for_deletion(right));
            }
            // right-right case: perform a left rotation
            return rotate_left_for_deletion(file_path);
        }

        return file_path; // no rotation needed if the balance factor is within [-1, 1]
    }

    // function to print the tree in tree-form
    void print_node(const char* file_path, int level = 0)
    {
        if (file_path == nullptr || file_path[0] == '\0')
        {
            return;  // if the node is null, do nothing
        }

        // print the right subtree first (to display it on the right side)
        char* right = AVLFileUtils::reading(file_path, "right");
        if (right != nullptr && right[0] != '\0')
        {
            print_node(right, level + 1); // increase the indentation for the right subtree
        }

        // print the current node's key with indentation to indicate depth
        for (int i = 0; i < level; ++i)
        {
            cout << "    ";  // indentation for visual hierarchy
        }
        char* key = AVLFileUtils::reading(file_path, "key");
        cout << key << endl;

        // print the left subtree
        char* left = AVLFileUtils::reading(file_path, "left");
        if (left != nullptr && left[0] != '\0')
        {
            print_node(left, level + 1); // increase the indentation for the left subtree
        }
    }


public:
    AVL_Tree()
    {
        rootFilePath = nullptr; // start with an empty tree
    }

    // function to insert a new key into the tree
    void insert(const char* key, const char* data) override
    {
        char name[256];
        my_own_strcpy(name, key); // copy the key into a buffer
        my_own_strcat(name, ".txt"); // add ".txt" to form the filename for the node

        if (filesystem::exists(name))
        {
            // if the file already exists, append the data to it
            AVLFileUtils::appending_data(name, data);
        }
        else
        {
            // otherwise, insert the node and update the root if needed
            rootFilePath = insert_node(rootFilePath, key, data, "");
        }
    }

    // function to delete a node by its key
    void delete_node(const char* key) override
    {
        if (rootFilePath == nullptr || rootFilePath[0] == '\0')
        {
            // tree is empty, there’s nothing to delete
            return;
        }

        // delete the node and update the root file path
        char* newRoot = delete_node(rootFilePath, key);

        if (newRoot != nullptr && newRoot[0] != '\0')
        {
            // after deletion, if the tree isn't empty, ensure the root has no parent
            setting(newRoot, "parent", "");
        }

        // Update the root file path
        my_own_strcpy(rootFilePath, newRoot);
    }

    // function to print the tree structure
    void print_tree() override
    {
        // start printing from the root node
        print_node(rootFilePath);
    }

};


