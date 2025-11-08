# Console-Based File Explorer in C++ (Linux OS & LSP)

### Wipro TalentNext Capstone Project  
**Student Name:** Chandan Sahoo  
**Submission Date:** 09 November 2025  

---

### 1. Project Overview

This project is a simple console-based File Explorer application developed in C++ for the Linux operating system.  
It allows users to manage files and directories using terminal commands.  
The program provides a text-based interface to perform operations like listing, navigation, file creation, deletion, copying, moving, searching, and checking permissions.  

The idea behind this project was to apply concepts learned from Linux OS and Linux System Programming modules in a practical way.

---

### 2. Features Implemented

- List all files and folders in the current directory  
- Navigate through directories (similar to the `cd` command)  
- Create and delete files  
- Copy and move files from one location to another  
- Search files and folders by name (recursive search)  
- Display file permissions for the current user  

---

### 3. Technology Stack

- **Language:** C++ (C++17 standard)  
- **Library Used:** `<filesystem>` for file and directory handling  
- **Compiler:** GNU g++  
- **Platform:** Ubuntu 22.04 (via Windows Subsystem for Linux)  
- **Editor Used:** Visual Studio Code / Nano  

---

### 4. How to Compile and Run

```bash
# Step 1: Compile the code
g++ -std=c++17 src/explorer.cpp -o explorer

# Step 2: Run the program
./explorer
