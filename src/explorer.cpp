#include <iostream>
#include <filesystem>
#include <fstream>
using namespace std;
namespace fs = std::filesystem;

// Search files and folders recursively
void searchFile(fs::path dir, string name) {
    try {
        for (auto &p : fs::recursive_directory_iterator(dir)) {
            if (p.path().filename().string().find(name) != string::npos)
                cout << p.path().string() << endl;
        }
    } catch (...) {
        cerr << "Error while searching.\n";
    }
}

// Show file permissions (fixed version)
void showPerm(string fname) {
    try {
        auto p = fs::status(fname).permissions();
        cout << "Permissions for " << fname << " : ";
        cout << (((p & fs::perms::owner_read)  != fs::perms::none) ? "r" : "-");
        cout << (((p & fs::perms::owner_write) != fs::perms::none) ? "w" : "-");
        cout << (((p & fs::perms::owner_exec)  != fs::perms::none) ? "x" : "-");
        cout << endl;
    } catch (...) {
        cerr << "Unable to get permissions.\n";
    }
}

int main() {
    string cmd, path = fs::current_path().string();

    cout << "=========================================\n";
    cout << "   File Explorer - C++ (Linux Terminal)\n";
    cout << "   Type 'help' for available commands.\n";
    cout << "=========================================\n";

    while (true) {
        cout << path << " > ";
        getline(cin, cmd);

        if (cmd == "exit") break;

        // Help menu
        if (cmd == "help") {
            cout << "Commands:\n";
            cout << "  ls                  List files and folders\n";
            cout << "  cd <dir>            Change directory\n";
            cout << "  create <file>       Create a new file\n";
            cout << "  del <file>          Delete a file\n";
            cout << "  copy <src> <dest>   Copy file\n";
            cout << "  move <src> <dest>   Move file\n";
            cout << "  search <name>       Search file/folder recursively\n";
            cout << "  perm <file>         Show file permissions\n";
            cout << "  exit                Quit explorer\n";
        }

        // List directory contents
        else if (cmd == "ls") {
            try {
                for (auto &p : fs::directory_iterator(fs::current_path())) {
                    cout << (p.is_directory() ? "[DIR]  " : "[FILE] ")
                         << p.path().filename().string() << endl;
                }
            } catch (...) {
                cerr << "Error listing directory.\n";
            }
        }

        // Change directory
        else if (cmd.rfind("cd ", 0) == 0) {
            string newp = cmd.substr(3);
            try {
                fs::current_path(newp);
                path = fs::current_path().string();
            } catch (...) {
                cerr << "Invalid path.\n";
            }
        }

        // Create file
        else if (cmd.rfind("create ", 0) == 0) {
            string f = cmd.substr(7);
            ofstream file(f);
            if (file) cout << "File created: " << f << endl;
            else cerr << "Error creating file.\n";
        }

        // Delete file
        else if (cmd.rfind("del ", 0) == 0) {
            string f = cmd.substr(4);
            try {
                if (fs::remove(f)) cout << "Deleted: " << f << endl;
                else cerr << "File not found.\n";
            } catch (...) {
                cerr << "Error deleting file.\n";
            }
        }

        // Copy file
        else if (cmd.rfind("copy ", 0) == 0) {
            size_t pos = cmd.find(' ', 5);
            if (pos == string::npos) {
                cerr << "Usage: copy <src> <dest>\n";
                continue;
            }
            string s = cmd.substr(5, pos - 5);
            string d = cmd.substr(pos + 1);
            try {
                fs::copy(s, d, fs::copy_options::overwrite_existing);
                cout << "Copied " << s << " -> " << d << endl;
            } catch (...) {
                cerr << "Error copying.\n";
            }
        }

        // Move file
        else if (cmd.rfind("move ", 0) == 0) {
            size_t pos = cmd.find(' ', 5);
            if (pos == string::npos) {
                cerr << "Usage: move <src> <dest>\n";
                continue;
            }
            string s = cmd.substr(5, pos - 5);
            string d = cmd.substr(pos + 1);
            try {
                fs::rename(s, d);
                cout << "Moved " << s << " -> " << d << endl;
            } catch (...) {
                cerr << "Error moving.\n";
            }
        }

        // Search files
        else if (cmd.rfind("search ", 0) == 0) {
            string name = cmd.substr(7);
            searchFile(fs::current_path(), name);
        }

        // Show permissions
        else if (cmd.rfind("perm ", 0) == 0) {
            string f = cmd.substr(5);
            showPerm(f);
        }

        // Invalid command
        else {
            cout << "Unknown command. Type 'help' for commands.\n";
        }
    }

    cout << "Exiting File Explorer.\n";
    return 0;
}
