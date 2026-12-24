
/*
 * ChronoCache v1.0
 * Lightweight In-Memory Cache Engine
 * Author: Deep Datta Chaudhury
 * Standard: C++17
 */

#include <iostream>
#include <unordered_map>
#include <list>
#include <chrono>
#include <sstream>
#include <iomanip>
#include <string>

using namespace std;
using Clock = chrono::steady_clock;

class ChronoCache {
private:
    struct Entry {
        string value;
        Clock::time_point expiry;
        bool hasExpiry;
        list<string>::iterator position;
    };

    unordered_map<string, Entry> cache;
    list<string> usage;

    size_t capacity;
    size_t hits = 0;
    size_t misses = 0;
    size_t evictions = 0;

    bool expired(const Entry& entry) const {
        return entry.hasExpiry &&
               Clock::now() >= entry.expiry;
    }

    void remove(const string& key) {
        auto it = cache.find(key);

        if (it != cache.end()) {
            usage.erase(it->second.position);
            cache.erase(it);
        }
    }

    void touch(const string& key) {
        usage.splice(
            usage.begin(),
            usage,
            cache.at(key).position
        );
    }

public:
    explicit ChronoCache(size_t limit)
        : capacity(limit == 0 ? 1 : limit) {}

    void cleanup() {
        for (auto it = cache.begin();
             it != cache.end();) {

            if (expired(it->second)) {
                usage.erase(it->second.position);
                it = cache.erase(it);
            } else {
                ++it;
            }
        }
    }

    void set(const string& key,
             const string& value,
             int ttl = 0) {

        cleanup();
        remove(key);

        if (cache.size() >= capacity) {
            string victim = usage.back();
            remove(victim);
            ++evictions;
        }

        usage.push_front(key);

        cache.emplace(key, Entry{
            value,
            Clock::now() + chrono::seconds(ttl),
            ttl > 0,
            usage.begin()
        });

        cout << "[OK] Stored: " << key << '\n';
    }

    void get(const string& key) {
        auto it = cache.find(key);

        if (it == cache.end() ||
            expired(it->second)) {

            remove(key);
            ++misses;

            cout << "[MISS] Key unavailable\n";
            return;
        }

        ++hits;
        touch(key);

        cout << "[HIT] "
             << it->second.value << '\n';
    }

    void erase(const string& key) {
        auto it = cache.find(key);

        if (it == cache.end() ||
            expired(it->second)) {

            remove(key);
            cout << "[ERROR] Key not found\n";
            return;
        }

        remove(key);
        cout << "[OK] Deleted\n";
    }

    void display() {
        cleanup();

        cout << "\n--- ACTIVE CACHE ---\n";

        for (const auto& key : usage) {
            const auto& entry = cache.at(key);

            cout << key << " = " << entry.value;

            if (entry.hasExpiry) {
                auto remaining =
                    chrono::duration_cast<
                        chrono::seconds>(
                        entry.expiry - Clock::now()
                    ).count();

                cout << " | TTL: "
                     << remaining << "s";
            } else {
                cout << " | No expiry";
            }

            cout << '\n';
        }

        if (cache.empty())
            cout << "Cache is empty.\n";
    }

    void stats() {
        cleanup();

        size_t requests = hits + misses;

        double hitRate = requests
            ? 100.0 * hits / requests
            : 0.0;

        cout << "\n--- CACHE TELEMETRY ---\n";
        cout << "Capacity  : " << capacity << '\n';
        cout << "Used      : " << cache.size() << '\n';
        cout << "Hits      : " << hits << '\n';
        cout << "Misses    : " << misses << '\n';
        cout << "Evictions : " << evictions << '\n';

        cout << "Hit Rate  : "
             << fixed << setprecision(2)
             << hitRate << "%\n";
    }

    void clear() {
        cache.clear();
        usage.clear();

        cout << "[OK] Cache cleared\n";
    }
};

int main() {
    ChronoCache engine(5);

    cout << "================================\n";
    cout << "       CHRONOCACHE v1.0\n";
    cout << "   In-Memory Storage Engine\n";
    cout << "================================\n";
    cout << "Type HELP to view commands.\n";

    string line;

    while (true) {
        cout << "\nchrono > ";

        if (!getline(cin, line))
            break;

        istringstream input(line);

        string command, key, value;
        input >> command;

        if (command.empty())
            continue;

        if (command == "SET") {
            int ttl = 0;

            if (!(input >> key >> quoted(value))) {
                cout << "Usage: SET key value [ttl]\n";
                continue;
            }

            input >> ws;

            if (!input.eof()) {
                if (!(input >> ttl) || ttl < 0) {
                    cout << "Invalid TTL.\n";
                    continue;
                }
            }

            input >> ws;

            if (!input.eof()) {
                cout << "Unexpected arguments.\n";
                continue;
            }

            engine.set(key, value, ttl);
        }
        else if (command == "GET") {
            if (input >> key)
                engine.get(key);
            else
                cout << "Usage: GET key\n";
        }
        else if (command == "DEL") {
            if (input >> key)
                engine.erase(key);
            else
                cout << "Usage: DEL key\n";
        }
        else if (command == "LIST") {
            engine.display();
        }
        else if (command == "STATS") {
            engine.stats();
        }
        else if (command == "CLEAR") {
            engine.clear();
        }
        else if (command == "HELP") {
            cout << "\nAVAILABLE COMMANDS\n";
            cout << "SET key value [ttl_seconds]\n";
            cout << "GET key\n";
            cout << "DEL key\n";
            cout << "LIST\n";
            cout << "STATS\n";
            cout << "CLEAR\n";
            cout << "EXIT\n";
        }
        else if (command == "EXIT") {
            cout << "ChronoCache shutting down.\n";
            break;
        }
        else {
            cout << "[ERROR] Unknown command\n";
        }
    }

    return 0;
}
