# Hashtable Implementation with Linear Probing
A professional C++ implementation of a hashtable data structure using linear probing for collision resolution. This project demonstrates core computer science concepts including hashing, collision handling, and dynamic memory management.

## Features
- Linear Probing Collision Resolution: Handles hash collisions by sequentially searching for the next available slot
- Dynamic Size Configuration: User-defined hashtable size
- Input Validation: Robust error handling for invalid inputs
- Interactive Interface: User-friendly command-line interface
- Memory Safety: Proper resource management with RAII principles

## Prerequisites
Make sure you have a C++ compiler installed:
- g++ (Linux / macOS)
- MinGW or MSVC (Windows)

## Running the Program
1. Clone the repository:
  ```C
  git clone https://github.com/YOUR-USERNAME/hashtable-cpp.git
  cd hashtable-cpp
  ```

2. Compile the program:
  ```C
  g++ -std=c++11 -o hashtable main.cpp
  ```

3. Run the program:
  ```C
  ./hashtable // Linux / macOS
  hashtable.exe // Windows
  ```

4. Enter the desired size for the hashtable

5. Input the specified number of keys when prompted

6. Search for keys in the hashtable or exit the program

The program will display:
- Hashtable structure with all slots (occupied and empty)
- Search results with key locations
- Real-time feedback for all operations

The program features a loop allowing you to:
- Search for multiple keys sequentially.
- Get immediate feedback on key existence and locations.
- Exit when finished.
