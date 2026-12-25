
/*
 * NexusRoute v1.0
 * Intelligent Network Routing Engine
 * Author: Deep Datta Chaudhury
 * Standard: C++17
 */

#include <iostream>
#include <vector>
#include <queue>
#include <map>
#include <algorithm>
#include <limits>
#include <string>
#include <functional>
#include <utility>

using namespace std;

class NexusRoute {
private:
    map<string, map<string, int>> network;

public:
    void connect(const string& a,
                 const string& b,
                 int latency) {

        if (latency <= 0 || a == b) {
            cout << "[ERROR] Invalid connection.\n";
            return;
        }

        network[a][b] = latency;
        network[b][a] = latency;

        cout << "[CONNECTED] " << a
             << " <-> " << b
             << " | " << latency << " ms\n";
    }

    void disconnect(const string& a,
                    const string& b) {

        if (!network.count(a) ||
            !network.at(a).count(b)) {

            cout << "[ERROR] Connection not found.\n";
            return;
        }

        network[a].erase(b);
        network[b].erase(a);

        cout << "[FAILURE] Connection "
             << a << " <-> " << b
             << " removed.\n";
    }

    void findRoute(const string& source,
                   const string& destination) const {

        if (!network.count(source) ||
            !network.count(destination)) {

            cout << "[ERROR] Unknown network node.\n";
            return;
        }

        const long long INF =
            numeric_limits<long long>::max();

        map<string, long long> distance;
        map<string, string> parent;

        for (const auto& node : network)
            distance[node.first] = INF;

        using State = pair<long long, string>;

        priority_queue<
            State,
            vector<State>,
            greater<State>
        > pq;

        distance[source] = 0;
        pq.push({0, source});

        while (!pq.empty()) {
            auto [cost, current] = pq.top();
            pq.pop();

            if (cost != distance[current])
                continue;

            if (current == destination)
                break;

            for (const auto& [next, latency] :
                 network.at(current)) {

                if (cost > INF - latency)
                    continue;

                long long newCost = cost + latency;

                if (newCost < distance[next]) {
                    distance[next] = newCost;
                    parent[next] = current;

                    pq.push({newCost, next});
                }
            }
        }

        if (distance[destination] == INF) {
            cout << "[UNREACHABLE] No route exists.\n";
            return;
        }

        vector<string> path;

        string current = destination;

        while (current != source) {
            path.push_back(current);
            current = parent.at(current);
        }

        path.push_back(source);

        reverse(path.begin(), path.end());

        cout << "\n======= ROUTING REPORT =======\n";

        cout << "Source      : " << source << '\n';
        cout << "Destination : " << destination << '\n';

        cout << "Best route  : ";

        for (size_t i = 0; i < path.size(); ++i) {
            cout << path[i];

            if (i + 1 < path.size())
                cout << " -> ";
        }

        cout << "\nTotal latency: "
             << distance[destination] << " ms\n";

        cout << "Network hops : "
             << path.size() - 1 << '\n';

        cout << "Status       : ROUTE OPTIMIZED\n";
        cout << "==============================\n";
    }

    void displayNetwork() const {
        cout << "\n======= NETWORK TOPOLOGY =======\n";

        size_t links = 0;

        for (const auto& [node, neighbors] : network) {

            cout << node << " : ";

            for (const auto& [next, latency] : neighbors) {
                cout << next
                     << "(" << latency << "ms) ";

                ++links;
            }

            cout << '\n';
        }

        cout << "\nTotal nodes : "
             << network.size() << '\n';

        cout << "Active links: "
             << links / 2 << '\n';
    }
};

int main() {
    NexusRoute router;

    cout << "================================\n";
    cout << "        NEXUSROUTE v1.0\n";
    cout << "   Intelligent Routing Engine\n";
    cout << "================================\n\n";

    // Initialize a sample network.

    router.connect("A", "B", 4);
    router.connect("A", "C", 2);
    router.connect("B", "C", 1);
    router.connect("B", "D", 5);
    router.connect("C", "D", 8);
    router.connect("C", "E", 10);
    router.connect("D", "E", 2);
    router.connect("D", "F", 6);
    router.connect("E", "F", 3);

    while (true) {

        cout << "\n1. Find optimal route\n";
        cout << "2. Add network connection\n";
        cout << "3. Simulate connection failure\n";
        cout << "4. Display network topology\n";
        cout << "5. Exit\n";

        cout << "\nSelect option: ";

        int choice;

        if (!(cin >> choice))
            break;

        string source, destination;

        switch (choice) {

            case 1:
                cout << "Source node: ";
                if (!(cin >> source)) return 1;

                cout << "Destination node: ";
                if (!(cin >> destination)) return 1;

                router.findRoute(source, destination);
                break;

            case 2: {
                int latency;

                cout << "First node: ";
                if (!(cin >> source)) return 1;

                cout << "Second node: ";
                if (!(cin >> destination)) return 1;

                cout << "Latency (ms): ";
                if (!(cin >> latency)) return 1;

                router.connect(
                    source, destination, latency
                );

                break;
            }

            case 3:
                cout << "First node: ";
                if (!(cin >> source)) return 1;

                cout << "Second node: ";
                if (!(cin >> destination)) return 1;

                router.disconnect(source, destination);
                break;

            case 4:
                router.displayNetwork();
                break;

            case 5:
                cout << "NexusRoute shutting down.\n";
                return 0;

            default:
                cout << "[ERROR] Invalid option.\n";
        }
    }

    return 0;
}
