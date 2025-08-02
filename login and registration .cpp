#include <iostream>
#include <fstream>
#include <string>
#include <unordered_map>

using namespace std;

const string USER_DB = "users.txt";

// Load users from file into a map
unordered_map<string, string> loadUsers() {
    unordered_map<string, string> users;
    ifstream file(USER_DB);
    string username, password;
    while (file >> username >> password) {
        users[username] = password;
    }
    file.close();
    return users;
}

// Save a new user to the file
void saveUser(const string& username, const string& password) {
    ofstream file(USER_DB, ios::app);
    file << username << " " << password << endl;
    file.close();
}

// Register a new user
void registerUser() {
    auto users = loadUsers();
    string username, password;
    cout << "Enter a new username: ";
    cin >> username;
    if (users.find(username) != users.end()) {
        cout << "Username already exists. Try logging in.\n";
        return;
    }
    cout << "Enter a new password: ";
    cin >> password;
    saveUser(username, password);
    cout << "Registration successful!\n";
}

// Login with existing credentials
void loginUser() {
    auto users = loadUsers();
    string username, password;
    cout << "Enter your username: ";
    cin >> username;
    cout << "Enter your password: ";
    cin >> password;
    if (users.find(username) != users.end() && users[username] == password) {
        cout << "Login successful!\n";
    } else {
        cout << "Invalid username or password.\n";
    }
}

int main() {
    int choice;
    while (true) {
        cout << "\n--- Welcome ---\n";
        cout << "1. Register\n";
        cout << "2. Login\n";
        cout << "3. Exit\n";
        cout << "Choose an option: ";
        cin >> choice;

        switch (choice) {
            case 1:
                registerUser();
                break;
            case 2:
                loginUser();
                break;
            case 3:
                cout << "Goodbye!\n";
                return 0;
            default:
                cout << "Invalid choice. Try again.\n";
        }
    }
}
