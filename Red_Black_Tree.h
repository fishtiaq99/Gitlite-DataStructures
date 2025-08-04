#include <iostream>
#include <fstream>
#include <sstream>
#include <filesystem>
#include "thePointer.h"
using namespace std;

// Define integer constants for Red and Black
const int RED = 0;
const int BLACK = 1;

namespace RBFileUtils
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
    void creating_node(const char* file_path, const char* key, const char* Hash, const char* color, const char* parent, const char* left, const char* right, const char* data)
    {
        // create and open the file
        std::ofstream file(file_path);
        file << "key=" << key << "\n"; // write key-value pair for key
        file << "Hash=" << Hash<<"\n";//Write the Hash value
        file << "color=" << color << "\n"; // write color of node
        file << "parent=" << parent << "\n"; // write parent path
        file << "left=" << left << "\n"; // write left child path
        file << "right=" << right << "\n"; // write right child path
        file << "data=\n" << data << "\n"; // write the data
        file.close(); // close the file after writing
    }

};

class RB_Tree:public tree
{
private:
    char* rootFilePath; // the root node's file path

    // function to get the value of a specific field from the file
    char* getting(const char* file_path, const char* field)
    {
        // fetch the value of the specified field from the file
        char* value = RBFileUtils::reading(file_path, field);
        return value; // send back the value
    }

    // function to set a specific field in the file with a new value
    void setting(const char* file_path, const char* field, const char* val)
    {
        // update the field in the file with the given value
        RBFileUtils::writing(file_path, field, val);
    }

    // function to get the color of a node (red or black)
    int get_color(const char* file_path)
    {
        const char* color = getting(file_path, "color"); // get the "color" field
        return my_own_strcmp(color, "RED") == 0 ? RED : BLACK; // check if it's red, otherwise it's black
    }

    // function to get the parent file path of a node
    const char* get_parent(const char* file_path)
    {
        if (file_path == nullptr || file_path[0] == '\0')
        {
            return ""; // if the file path is empty, there's no parent
        }

        return getting(file_path, "parent"); // read and return the "parent" field
    }

    // function to get the sibling's file path of a node
    char* get_sibling(const char* node, const char* parent)
    {
        if (parent == nullptr || parent[0] == '\0')
        {
            return nullptr; // no sibling if there's no parent
        }
        // get the parent's left and right child file paths
        char* left = RBFileUtils::reading(parent, "left");
        char* right = RBFileUtils::reading(parent, "right");
        // if the node is the left child, return the right sibling; otherwise, return the left sibling
        return my_own_strcmp(left, node) == 0 ? right : left;
    }

    // function to check if a node is the left child of its parent
    bool is_left_child(const char* node, const char* parent)
    {
        // compare the node file path with the parent's left child
        return my_own_strcmp(RBFileUtils::reading(parent, "left"), node) == 0;
    }

    // function to set the color of a node (red or black)
    void set_color(const char* file_path, int color)
    {
        // write the color to the "color" field of the file
        setting(file_path, "color", color == RED ? "RED" : "BLACK");
    }

    void rotate_left(const char* node)
    {
        // get the right child of the current node
        char* right = RBFileUtils::reading(node, "right");
        if (right == nullptr || right[0] == '\0')
        {
            return; // no rotation if no right child
        }

        // update the current node's right child to the right child's left subtree
        char* right_left = RBFileUtils::reading(right, "left");
        RBFileUtils::writing(node, "right", right_left);
        if (right_left != nullptr && right_left[0] != '\0')
        {
            RBFileUtils::writing(right_left, "parent", node);
        }

        // update the right child's parent to the current node's parent
        char* parent = RBFileUtils::reading(node, "parent");
        RBFileUtils::writing(right, "parent", parent);

        // update the parent's child pointer to point to the right child
        if (parent == nullptr || parent[0] == '\0')
        {
            // the current node is the root, update the root reference
            rootFilePath = right;
        }
        else
        {
            char* parent_left = RBFileUtils::reading(parent, "left");
            if (my_own_strcmp(parent_left, node) == 0)
            {
                RBFileUtils::writing(parent, "left", right);
            }
            else
            {
                RBFileUtils::writing(parent, "right", right);
            }
        }

        // update the right child's left pointer to point to the current node
        RBFileUtils::writing(right, "left", node);

        // update the current node's parent to the right child
        RBFileUtils::writing(node, "parent", right);
    }

    void rotate_right(const char* node)
    {
        // get the left child of the current node
        char* left = RBFileUtils::reading(node, "left");
        if (left == nullptr || left[0] == '\0')
        {
            return; // no rotation if no left child
        }

        // update the current node's left child to the left child's right subtree
        char* left_right = RBFileUtils::reading(left, "right");
        RBFileUtils::writing(node, "left", left_right);
        if (left_right != nullptr && left_right[0] != '\0')
        {
            RBFileUtils::writing(left_right, "parent", node);
        }

        // update the left child's parent to the current node's parent
        char* parent = RBFileUtils::reading(node, "parent");
        RBFileUtils::writing(left, "parent", parent);

        // update the parent's child pointer to point to the left child
        if (parent == nullptr || parent[0] == '\0')
        {
            // the current node is the root, update the root reference
            rootFilePath = left;
        }
        else
        {
            char* parentLeftPath = RBFileUtils::reading(parent, "left");
            if (my_own_strcmp(parentLeftPath, node) == 0)
            {
                RBFileUtils::writing(parent, "left", left);
            }
            else
            {
                RBFileUtils::writing(parent, "right", left);
            }
        }

        // update the left child's right pointer to point to the current node
        RBFileUtils::writing(left, "right", node);

        // update the current node's parent to the left child
        RBFileUtils::writing(node, "parent", left);
    }

    char* insert_node(const char* file_path, const char* key, const char* data, const char* parent)
    {
        if (file_path == nullptr || file_path[0] == '\0')
        {
            // if there's no node here, create a new one
            char new_path[256];
            char Hash[256];
            ////////////Call the Hash Func///////////////

            sprintf_s(new_path, "%s.txt", key); // generate a file name for the new node
            RBFileUtils::creating_node(new_path, key,Hash, "RED", parent, "", "", data);
            return my_own_strdup(new_path); // return the path of the new node
        }

        // read the key of the current node
        char* curr_key = RBFileUtils::reading(file_path, "key");

        char* inserted;
        // if the key is smaller, go to the left subtree
        if (my_own_strcmp(key, curr_key) < 0)
        {
            char* left = RBFileUtils::reading(file_path, "left");
            inserted = insert_node(left, key, data, file_path);
            RBFileUtils::writing(file_path, "left", inserted);
        }
        else if (my_own_strcmp(key, curr_key) > 0)
        {
            // if the key is larger, go to the right subtree
            char* right = RBFileUtils::reading(file_path, "right");
            inserted = insert_node(right, key, data, file_path);
            RBFileUtils::writing(file_path, "right", inserted);
        }

        // return the path of the current node
        return my_own_strdup(file_path);
    }

    void fix_insertion(const char* node)
    {
        // start from the current node
        char* curr_path = my_own_strdup(node);

        while (true)
        {
            char* parent = RBFileUtils::reading(curr_path, "parent");
            char* grandparent = RBFileUtils::reading(parent, "parent");

            // if the parent is null or black, the tree is valid
            if (parent == nullptr || parent[0] == '\0' || strcmp(RBFileUtils::reading(parent, "color"), "BLACK") == 0)
            {
                break;  // tree is valid, exit
            }

            // if the parent is red, we need to fix the tree
            if (parent != nullptr && my_own_strcmp(RBFileUtils::reading(parent, "color"), "RED") == 0)
            {
                // case 1: parent is left child of the grandparent
                if (is_left_child(parent, grandparent))
                {
                    char* uncle = RBFileUtils::reading(grandparent, "right");

                    // case 1a: uncle is red, recolor and move up the tree
                    if (uncle != nullptr && my_own_strcmp(RBFileUtils::reading(uncle, "color"), "RED") == 0)
                    {
                        RBFileUtils::writing(grandparent, "color", "RED");
                        RBFileUtils::writing(parent, "color", "BLACK");
                        RBFileUtils::writing(uncle, "color", "BLACK");
                        curr_path = my_own_strdup(grandparent);  // move up the tree
                    }
                    else
                    {
                        // case 1b: node is right child of the parent (left-right case)
                        if (!is_left_child(curr_path, parent))
                        {
                            rotate_left(parent);  // perform left rotation on parent
                            curr_path = my_own_strdup(parent);
                            parent = RBFileUtils::reading(curr_path, "parent");
                        }
                        rotate_right(grandparent);  // perform right rotation on grandparent
                        RBFileUtils::writing(parent, "color", "BLACK");
                        RBFileUtils::writing(grandparent, "color", "RED");
                        break;  // balancing done
                    }
                }
                else
                {
                    // case 2: parent is right child of the grandparent
                    char* uncle = RBFileUtils::reading(grandparent, "left");

                    // case 2a: uncle is red, recolor and move up the tree
                    if (uncle != nullptr && my_own_strcmp(RBFileUtils::reading(uncle, "color"), "RED") == 0)
                    {
                        RBFileUtils::writing(grandparent, "color", "RED");
                        RBFileUtils::writing(parent, "color", "BLACK");
                        RBFileUtils::writing(uncle, "color", "BLACK");
                        curr_path = my_own_strdup(grandparent);  // move up the tree
                    }
                    else
                    {
                        // case 2b: node is left child of the parent (right-left case)
                        if (is_left_child(curr_path, parent))
                        {
                            rotate_right(parent);  // perform right rotation on parent
                            curr_path = my_own_strdup(parent);
                            parent = RBFileUtils::reading(curr_path, "parent");
                        }
                        rotate_left(grandparent);  // perform left rotation on grandparent
                        RBFileUtils::writing(parent, "color", "BLACK");
                        RBFileUtils::writing(grandparent, "color", "RED");
                        break;  // balancing done
                    }
                }
            }
        }

        // root is always black
        RBFileUtils::writing(rootFilePath, "color", "BLACK");
    }

    // find the file node to delete based on the key (file path)
    char* find_node_to_delete(const char* key)
    {
        // start from the root of the tree
        char* curr = rootFilePath;

        // traverse the tree while comparing the key
        while (curr != nullptr && curr[0] != '\0')
        {
            int comparison = my_own_strcmp(key, getting(curr, "key"));

            if (comparison == 0)
            {
                // found the matching node, return it
                return curr;
            }
            else if (comparison < 0)
            {
                // if the key is smaller, move to the left child
                curr = getting(curr, "left");
            }
            else
            {
                // if the key is larger, move to the right child
                curr = getting(curr, "right");
            }
        }

        // key not found, return nullptr
        return nullptr;
    }

    // find the minimum node (the leftmost leaf) in the tree
    char* find_min(char* file_path)
    {
        char curr[1024];
        my_own_strcpy(curr, file_path); // start at the given node

        // keep going left until there's no more left child
        while (curr[0] != '\0' && getting(curr, "left")[0] != '\0')
        {
            my_own_strcpy(curr, getting(curr, "left")); // move to the left child
        }

        // return a copy of the path to the minimum node
        return my_own_strdup(curr);
    }

    // replace one node with another in the tree
    void transfer(char* t1, char* t2)
    {
        char* parent = getting(t1, "parent");
        if (parent == nullptr || parent[0] == '\0')
        {
            // if t1 is the root, update the root pointer
            rootFilePath = t2;
        }
        else if (my_own_strcmp(getting(parent, "left"), t1) == 0)
        {
            // if t1 is the left child, update the parent's left pointer
            setting(parent, "left", t2);
        }
        else
        {
            // if t1 is the right child, update the parent's right pointer
            setting(parent, "right", t2);
        }

        // if t2 isn't empty, update its parent to point to t1's parent
        if (t2 != nullptr && t2[0] != '\0')
        {
            setting(t2, "parent", getting(t1, "parent"));
        }
    }

    // fix any red-black tree violations after deleting a node
    void fix_deletion(char* node)
    {
        // move up the tree while fixing violations
        while (node != rootFilePath && node != nullptr && node[0] != '\0' && getting(node, "color") == "BLACK")
        {
            char* parent = getting(node, "parent");
            char* sibling = nullptr;

            // figure out if the node is a left or right child and set its sibling
            if (getting(parent, "left") == node)
            {
                sibling = getting(parent, "right");
            }
            else
            {
                sibling = getting(parent, "left");
            }

            // case 1: sibling is red
            if (getting(sibling, "color") == "RED")
            {
                // flip colors and rotate to make the sibling black
                setting(sibling, "color", "BLACK");
                setting(parent, "color", "RED");

                if (getting(parent, "left") == node)
                {
                    rotate_left(parent);
                    sibling = getting(parent, "right");
                }
                else
                {
                    rotate_right(parent);
                    sibling = getting(parent, "left");
                }
            }

            // case 2: sibling's children are both black or null
            if ((getting(sibling, "left") == nullptr || getting(sibling, "left")[0] == '\0' || getting(getting(sibling, "left"), "color") == "BLACK") &&
                (getting(sibling, "right") == nullptr || getting(sibling, "right")[0] == '\0' || getting(getting(sibling, "right"), "color") == "BLACK"))
            {
                setting(sibling, "color", "RED"); // make the sibling red
                node = parent; // move up the tree
            }
            else
            {
                // case 3: sibling has at least one red child
                if ((node == getting(parent, "right")) && (getting(sibling, "left") == nullptr || getting(sibling, "left")[0] == '\0' || getting(getting(sibling, "left"), "color") == "BLACK"))
                {
                    if (getting(sibling, "right") != nullptr)
                    {
                        setting(getting(sibling, "right"), "color", "BLACK");
                    }
                    setting(sibling, "color", "RED");
                    rotate_left(sibling);
                    sibling = getting(parent, "left");
                }
                else if ((node == getting(parent, "left")) && (getting(sibling, "right") == nullptr || getting(sibling, "right")[0] == '\0' || getting(getting(sibling, "right"), "color") == "BLACK"))
                {
                    if (getting(sibling, "left") != nullptr)
                    {
                        setting(getting(sibling, "right"), "color", "BLACK");
                    }
                    setting(sibling, "color", "RED");
                    rotate_right(sibling);
                    sibling = getting(parent, "right");
                }

                // fix colors and rotate
                setting(sibling, "color", getting(parent, "color"));
                setting(parent, "color", "BLACK");

                if (node == getting(parent, "right"))
                {
                    if (getting(sibling, "left") != nullptr)
                    {
                        setting(getting(sibling, "left"), "color", "BLACK");
                    }
                    rotate_right(parent);
                }
                else
                {
                    if (getting(sibling, "right") != nullptr)
                    {
                        setting(getting(sibling, "right"), "color", "BLACK");
                    }
                    rotate_left(parent);
                }
                node = rootFilePath;
            }
        }

        // make sure the node is black at the end
        setting(node, "color", "BLACK");
    }



    // function to print the tree in tree-form
    void print_node(const char* file_path, int level = 0)
    {
        if (file_path == nullptr || file_path[0] == '\0')
        {
            return;  // if the node is null, do nothing
        }

        // print the right subtree first (to display it on the right side)
        char* right = RBFileUtils::reading(file_path, "right");
        if (right != nullptr && right[0] != '\0')
        {
            print_node(right, level + 1); // increase the indentation for the right subtree
        }

        // print the current node's key and color with indentation to indicate depth
        for (int i = 0; i < level; ++i)
        {
            cout << "    ";  // indentation for visual hierarchy
        }

        char* key = RBFileUtils::reading(file_path, "key");
        int color = get_color(file_path); // get the color of the node

        const char* color_str = (color == RED) ? "RED" : "BLACK";

        cout << key << " (" << color_str[0] << ")" << endl;  // print the key with color

        // print the left subtree
        char* left = RBFileUtils::reading(file_path, "left");
        if (left != nullptr && left[0] != '\0')
        {
            print_node(left, level + 1); // increase the indentation for the left subtree
        }
    }


public:
    RB_Tree()
    {
        rootFilePath = nullptr; // start with an empty tree
    }

    void insert(const char* key, const char* data) override
    {
        char name[256];
        my_own_strcpy(name, key); // copy the key into a buffer
        my_own_strcat(name, ".txt"); // add ".txt" to form the filename for the node

        if (filesystem::exists(name))
        {
            // if the file already exists, append the data to it
            RBFileUtils::appending_data(name, data);
        }
        else
        {
            // otherwise, insert the node and update the root if needed
            rootFilePath = insert_node(rootFilePath, key, data, "");
            fix_insertion(name); // fix any violations
        }
        set_color(rootFilePath, BLACK); // ensure root is always black
    }

    void delete_node(const char* key)override
    {
        // find the node with the given key in the tree
        char* c = find_node_to_delete(key);

        if (c == nullptr)
        {
            cout << "key not found in the tree" << endl;
            return;
        }

        char* b = c; // this will track the node being worked on (starts as the node to delete)
        char initial_color_b[10];
        my_own_strcpy(initial_color_b, getting(b, "color")); // save the original color of the node

        char* a = nullptr; // this will be the node replacing the one we're deleting
        char* parent = nullptr;

        if (getting(c, "left")[0] == '\0' || getting(c, "left") == nullptr)
        {
            // if the node to delete doesn't have a left child, replace it with its right child
            a = getting(c, "right");
            transfer(c, a);
        }
        else if (getting(c, "right")[0] == '\0' || getting(c, "right") == nullptr)
        {
            // if the node to delete doesn't have a right child, replace it with its left child
            a = getting(c, "left");
            transfer(c, a);
        }
        else
        {
            // if the node has two children, find the smallest node in the right subtree (the successor)
            b = find_min(getting(c, "right")); // this node will take the place of the one being deleted
            my_own_strcpy(initial_color_b, getting(b, "color")); // save the original color of the successor
            a = getting(b, "right");

            if (getting(b, "parent") == c)
            {
                // if the successor is directly below the node being deleted, just update its parent
                if (a != nullptr)
                    setting(a, "parent", b);
            }
            else
            {
                // move the successor up to replace its old position
                transfer(b, a);
                setting(b, "right", getting(c, "right")); // connect the successor to the right child of the deleted node
                setting(getting(b, "right"), "parent", b); // make sure the right child's parent points to the successor
            }

            // now, replace the node to delete with the successor
            transfer(c, b);
            setting(b, "left", getting(c, "left")); // connect the successor to the left child of the deleted node
            setting(getting(b, "left"), "parent", b); // update the left child's parent to point to the successor
            setting(b, "color", getting(c, "color")); // make sure the successor has the same color as the deleted node
        }

        // remove the file for the deleted node
        filesystem::remove(c);

        // if the deleted node was black, fix any red-black tree violations
        if (my_own_strcmp(initial_color_b, "BLACK") == 0)
        {
            fix_deletion(a);
        }
    }


    void print_tree() override
    {
        print_node(rootFilePath);
    }
   
};