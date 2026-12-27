#include <iostream>
#include <unordered_map>
#include <memory>
#include <chrono>
#include <string>
#include <vector>
#include <algorithm>
#include <iomanip>

using namespace std;

class Memory {
private:
    int id;
    string content;
    chrono::system_clock::time_point createdAt;

public:
    Memory(int id, string content)
        : id(id), content(move(content)),
          createdAt(chrono::system_clock::now()) {}

    int getId() const { return id; }
    string getContent() const { return content; }

    void display() const {
        time_t timestamp =
            chrono::system_clock::to_time_t(createdAt);

        cout << "\n[" << id << "] " << content
             << "\nCreated: " << ctime(&timestamp);
    }
};

class ChronoVault {
private:
    unordered_map<int, unique_ptr<Memory>> vault;
    int nextId = 1;

public:
    void store(const string& content) {
        vault[nextId] =
            make_unique<Memory>(nextId, content);

        cout << "\nMemory stored successfully! ID: "
             << nextId++ << "\n";
    }

    void retrieve(int id) const {
        auto it = vault.find(id);

        if (it == vault.end()) {
            cout << "\nMemory not found.\n";
            return;
        }

        it->second->display();
    }

    void erase(int id) {
        if (vault.erase(id))
            cout << "\nMemory permanently erased.\n";
        else
            cout << "\nMemory not found.\n";
    }

    void showAll() const {
        if (vault.empty()) {
            cout << "\nYour vault is empty.\n";
            return;
        }

        cout << "\n======= CHRONOVAULT =======\n";

        for (const auto& [id, memory] : vault)
            memory->display();

        cout << "===========================\n";
    }

    void search(const string& keyword) const {
        bool found = false;

        for (const auto& [id, memory] : vault) {
            if (memory->getContent().find(keyword)
                != string::npos) {
                memory->display();
                found = true;
            }
        }

        if (!found)
            cout << "\nNo matching memories found.\n";
    }
};

int main() {
    ChronoVault app;
    int choice, id;
    string content;

    cout << "================================\n";
    cout << "       CHRONOVAULT v1.0\n";
    cout << "   Your Personal Memory Engine\n";
    cout << "================================\n";

    while (true) {
        cout << "\n1. Store Memory"
             << "\n2. Retrieve Memory"
             << "\n3. View All Memories"
             << "\n4. Search Memories"
             << "\n5. Delete Memory"
             << "\n0. Exit"
             << "\n\nChoose an operation: ";

        cin >> choice;
        cin.ignore();

        switch (choice) {
            case 1:
                cout << "Enter your memory: ";
                getline(cin, content);
                app.store(content);
                break;

            case 2:
                cout << "Enter memory ID: ";
                cin >> id;
                app.retrieve(id);
                break;

            case 3:
                app.showAll();
                break;

            case 4:
                cout << "Enter search keyword: ";
                getline(cin, content);
                app.search(content);
                break;

            case 5:
                cout << "Enter memory ID: ";
                cin >> id;
                app.erase(id);
                break;

            case 0:
                cout << "\nChronoVault shutting down. Goodbye!\n";
                return 0;

            default:
                cout << "\nInvalid operation. Try again.\n";
        }
    }
}
