
#include <iostream>
#include <vector>
#include <random>
#include <chrono>
#include <thread>
#include <cmath>
#include <iomanip>

using namespace std;

constexpr int WIDTH = 48;
constexpr int HEIGHT = 18;

struct Position {
    int x, y;
};

class Phantom {
private:
    Position current{WIDTH / 2, HEIGHT / 2};
    vector<Position> memories;
    mt19937 rng{random_device{}()};
    int energy = 100;
    int awareness = 0;

    int randomMove(int limit) {
        uniform_int_distribution<int> dist(-limit, limit);
        return dist(rng);
    }

    void remember() {
        memories.push_back(current);

        if (memories.size() > 30)
            memories.erase(memories.begin());
    }

    void move() {
        int dx = randomMove(2);
        int dy = randomMove(1);

        current.x = clamp(current.x + dx, 1, WIDTH - 2);
        current.y = clamp(current.y + dy, 1, HEIGHT - 2);

        remember();
        awareness = min(100, awareness + 2);
        energy = max(0, energy - 1);
    }

    void render(int iteration) const {
        vector<string> screen(
            HEIGHT, string(WIDTH, ' ')
        );

        for (const auto& p : memories)
            screen[p.y][p.x] = '.';

        screen[current.y][current.x] = '@';

        cout << "\033[2J\033[H";

        cout << "===============================================\n";
        cout << "             P H A N T O M\n";
        cout << "===============================================\n";

        for (const auto& line : screen)
            cout << "|" << line << "|\n";

        cout << "===============================================\n";
        cout << "Cycle      : " << iteration << '\n';
        cout << "Energy     : " << energy << "%\n";
        cout << "Awareness  : " << awareness << "%\n";
        cout << "Memories   : " << memories.size() << '\n';

        if (awareness >= 80)
            cout << "\n[!] Entity is becoming self-aware...\n";

        cout << "===============================================\n";
    }

public:
    void simulate(int cycles) {
        for (int i = 1; i <= cycles && energy > 0; i++) {
            move();
            render(i);

            this_thread::sleep_for(
                chrono::milliseconds(180)
            );
        }

        cout << "\n[PHANTOM] Simulation terminated.\n";
        cout << "[PHANTOM] Final memories: "
             << memories.size() << '\n';
    }
};

int main() {
    cout << "Initializing PHANTOM...\n";
    cout << "Press ENTER to awaken the entity.";

    cin.get();

    Phantom entity;
    entity.simulate(150);

    return 0;
}
