# File Explorer Application (Linux OS Project)

## 📘 Overview
This is a console-based File Explorer written in **C++ (C++17)**.
It allows users to navigate directories, list files, create and delete files/folders, and perform basic file operations — all from the terminal.

## ⚙️ Features
- List directory contents (`ls`)
- Change directory (`cd`)
- Create files and folders (`createfile`, `mkdir`)
- Delete files or folders (`delete`)
- Copy files (`copy`)
- Display help (`help`)
- Exit program (`exit`)

## 🧠 Concepts Used
- **C++17 filesystem library**
- File and directory handling
- Command parsing and terminal I/O
- Linux file system operations

## 🚀 How to Run
```bash
g++ -std=c++17 main.cpp -o explorer
./explorer
