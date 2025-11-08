#include <iostream>
#include <filesystem>
#include <fstream>
#include <string>
#include <sys/stat.h>
#include <unistd.h>

namespace fs = std::filesystem;

void listDir(const fs::path& path) {
    for (const auto& entry : fs::directory_iterator(path)) {
        std::cout << (entry.is_directory() ? "[DIR]  " : "       ");
        std::cout << entry.path().filename().string() << std::endl;
    }
}

void changeDir(fs::path& current, const std::string& dir) {
    fs::path newPath = current / dir;
    if (fs::exists(newPath) && fs::is_directory(newPath)) {
        current = fs::canonical(newPath);
    } else {
        std::cout << "Directory not found!" << std::endl;
    }
}

void copyFile(const fs::path& src, const fs::path& dest) {
    std::ifstream in(src, std::ios::binary);
    std::ofstream out(dest, std::ios::binary);
    if (!in || !out) {
        std::cout << "Copy failed!" << std::endl;
        return;
    }
    out << in.rdbuf();
    std::cout << "File copied successfully." << std::endl;
}

void moveFile(const fs::path& src, const fs::path& dest) {
    fs::rename(src, dest);
    std::cout << "File moved successfully." << std::endl;
}

void deleteFile(const fs::path& file) {
    if (fs::remove(file))
        std::cout << "Deleted successfully." << std::endl;
    else
        std::cout << "Delete failed!" << std::endl;
}

void makeFile(const fs::path& filepath) {
    std::ofstream out(filepath);
    std::cout << "File created successfully." << std::endl;
}


void findFile(const fs::path& path, const std::string& name) {
    for (const auto& entry : fs::recursive_directory_iterator(path)) {
        if (entry.path().filename() == name)
            std::cout << "Found: " << entry.path() << std::endl;
    }
}

void changePermissions(const fs::path& file, const std::string& permStr) {
    mode_t mode = std::stoi(permStr, nullptr, 8);
    if (chmod(file.c_str(), mode) == 0)
        std::cout << "Permissions changed." << std::endl;
    else
        std::cout << "Failed to change permissions." << std::endl;
}

int main() {
    fs::path current = fs::current_path();
    std::string command;

    std::cout << "Simple File Explorer (type 'help' for commands)" << std::endl;

    while (true) {
        std::cout << "Explorer(" << current.string() << ")> ";
        std::cin >> command;

        if (command == "ls") listDir(current);
        else if (command == "cd") {
            std::string dir; std::cin >> dir;
            changeDir(current, dir);
        }
        else if (command == "cp") {
            std::string s, d; std::cin >> s >> d;
            copyFile(current / s, current / d);
        }
        else if (command == "mv") {
            std::string s, d; std::cin >> s >> d;
            moveFile(current / s, current / d);
        }
        else if (command == "rm") {
            std::string f; std::cin >> f;
            deleteFile(current / f);
        }
        else if (command == "touch") {
            std::string f; std::cin >> f;
            makeFile(current / f);
        }
        else if (command == "find") {
            std::string f; std::cin >> f;
            findFile(current, f);
        }
        else if (command == "chmod") {
            std::string f, p; std::cin >> f >> p;
            changePermissions(current / f, p);
        }
        else if (command == "help") {
            std::cout << "Commands:\n"
                      << "  ls             - list directory contents\n"
                      << "  cd <dir>       - change directory\n"
                      << "  cp <src> <dst> - copy file\n"
                      << "  mv <src> <dst> - move file\n"
                      << "  rm <file>      - delete file\n"
                      << "  touch <file>   - create file\n"
                      << "  find <name>    - search for file\n"
                      << "  chmod <f> <p>  - change permissions (e.g., 755)\n"
                      << "  exit           - quit program\n";
        }
        else if (command == "exit") break;
        else std::cout << "Unknown command. Type 'help' for list.\n";
    }
    return 0;
}
