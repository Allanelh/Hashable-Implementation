#include <iostream>
#include <limits>

using namespace std;

/**
 * @class Hashtable
 * @brief Implements a hashtable with linear probing collision resolution
 * 
 * This class provides basic hashtable operations including insertion, 
 * searching, and display functionality. It uses modulo-based hashing
 * and linear probing to handle collisions.
 */
class Hashtable {
private:
    int size;       ///< Size of the hashtable array
    int *table;     ///< Dynamic array storing the keys
    
    /**
     * @brief Hash function using modulo operation
     * @param key The key to hash
     * @return The computed hash index
     */
    int hashFunction(int key) const {
        return key % size;
    }

public:
    /**
     * @brief Constructor initializes the hashtable
     * @param s The size of the hashtable
     */
    Hashtable(int s) : size(s) {
        table = new int[size];
        for (int i = 0; i < size; i++) {
            table[i] = -1;  // -1 indicates empty slot
        }
    }
    
    /**
     * @brief Destructor cleans up dynamic memory
     */
    ~Hashtable() {
        delete[] table;
    }
    
    /**
     * @brief Inserts a key into the hashtable using linear probing
     * @param key The key to insert
     * @return true if insertion successful, false if table is full or key exists
     */
    bool insert(int key) {
        if (isFull()) {
            cout << "Error: Hashtable is full!" << endl;
            return false;
        }
        
        if (search(key) != -1) {
            cout << "Error: Key " << key << " already exists!" << endl;
            return false;
        }
        
        int index = hashFunction(key);
        int startIndex = index;
        
        // Linear probing: find next available slot
        while (table[index] != -1) {
            index = (index + 1) % size;
            if (index == startIndex) {  // Full circle, table is full
                return false;
            }
        }
        
        table[index] = key;
        return true;
    }
    
    /**
     * @brief Searches for a key in the hashtable
     * @param key The key to search for
     * @return Index of the key if found, -1 otherwise (1-based indexing)
     */
    int search(int key) const {
        int index = hashFunction(key);
        int startIndex = index;
        
        // Search until empty slot or full circle
        while (table[index] != -1) {
            if (table[index] == key) {
                return index + 1;  // Return 1-based index
            }
            index = (index + 1) % size;
            if (index == startIndex) {
                break;
            }
        }
        return -1;
    }
    
    /**
     * @brief Displays all slots in the hashtable with 1-based indexing
     * Shows both occupied and empty slots with their indices
     */
    void display() const {
        cout << "\n=== Hashtable Contents ===" << endl;
        for (int i = 0; i < size; i++) {
            if (table[i] != -1) {
                cout << "Index " << (i + 1) << " --> " << table[i] << endl;
            } else {
                cout << "Index " << (i + 1) << " --> EMPTY" << endl;
            }
        }
    }
    
    /**
     * @brief Checks if the hashtable is full
     * @return true if no empty slots remain, false otherwise
     */
    bool isFull() const {
        for (int i = 0; i < size; i++) {
            if (table[i] == -1) {
                return false;
            }
        }
        return true;
    }
    
    /**
     * @brief Searches for a key and displays the result with 1-based indexing
     * @param key The key to search for
     */
    void searchAndDisplay(int key) const {
        int index = search(key);
        if (index != -1) {
            cout << "Key " << key << " found at index " << index << endl;
        } else {
            cout << "Key " << key << " not found!" << endl;
        }
    }
};

/**
 * @brief Utility function to get validated integer input from user
 * @param prompt The message to display to the user
 * @return Validated integer input
 */
int getIntegerInput(const string& prompt) {
    int value;
    while (true) {
        cout << prompt;
        cin >> value;
        if (cin.fail()) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Error: Please enter a valid integer!" << endl;
        } else {
            return value;
        }
    }
}

/**
 * @brief Main function demonstrating hashtable functionality
 * Provides interactive interface for user to create and query hashtable
 */
int main() {
    cout << "=== Hashtable Manager ===" << endl;
    
    // Get table size from user
    int tableSize = getIntegerInput("Enter the size of the hashtable: ");
    while (tableSize <= 0) {
        cout << "Error: Size must be positive!" << endl;
        tableSize = getIntegerInput("Enter the size of the hashtable: ");
    }
    
    // Create hashtable
    Hashtable ht(tableSize);
    cout << "\nHashtable created with size " << tableSize << endl;
    cout << "Please enter " << tableSize << " keys:" << endl;
    
    // Get keys from user
    for (int i = 0; i < tableSize; i++) {
        int key = getIntegerInput("Key " + to_string(i + 1) + ": ");
        
        if (!ht.insert(key)) {
            cout << "Failed to insert key " << key << ". Trying again..." << endl;
            i--; // Retry this key
        }
    }
    
    // Display the final hashtable
    ht.display();
    
    // Interactive key access loop
    cout << "\n=== Key Access ===" << endl;
    
    while (true) {
        cout << "\nEnter a key to search for (or -1 to exit): ";
        int keyToSearch;
        cin >> keyToSearch;
        
        if (keyToSearch == -1) {
            break;
        }
        
        ht.searchAndDisplay(keyToSearch);
    }
    
    cout << "\nProgram ended. Thank you!" << endl;
    return 0;
}
