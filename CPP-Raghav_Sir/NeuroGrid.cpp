
#include <iostream>
#include <vector>
#include <random>
#include <algorithm>
#include <iomanip>
using namespace std;

const int SIZE = 12;
const int MAX_ENERGY = 100;

struct Organism {
    int x, y;
    int energy;
    int mutation;
    int age;
};

class NeuroGrid {
    vector<Organism> population;
    mt19937 rng{random_device{}()};
    int generation = 1;

    int randomNumber(int low, int high) {
        return uniform_int_distribution<int>(low, high)(rng);
    }

public:
    NeuroGrid(int initialPopulation) {
        for (int i = 0; i < initialPopulation; i++) {
            population.push_back({
                randomNumber(0, SIZE - 1),
                randomNumber(0, SIZE - 1),
                randomNumber(30, 80),
                randomNumber(1, 10),
                0
            });
        }
    }

    void simulate() {
        vector<Organism> next;

        for (auto organism : population) {
            organism.age++;
            organism.energy -= randomNumber(2, 8);

            organism.x = (organism.x + randomNumber(-1, 1) + SIZE) % SIZE;
            organism.y = (organism.y + randomNumber(-1, 1) + SIZE) % SIZE;

            organism.energy += randomNumber(3, 12);

            if (organism.energy > MAX_ENERGY)
                organism.energy = MAX_ENERGY;

            if (organism.energy > 65) {
                organism.energy /= 2;

                Organism child = organism;
                child.x = randomNumber(0, SIZE - 1);
                child.y = randomNumber(0, SIZE - 1);
                child.age = 0;
                child.mutation = max(1, min(10,
                    child.mutation + randomNumber(-1, 1)));

                next.push_back(child);
            }

            if (organism.energy > 0 && organism.age < 50)
                next.push_back(organism);
        }

        population = move(next);
        generation++;
    }

    void display() {
        char grid[SIZE][SIZE] = {};

        for (const auto& organism : population)
            grid[organism.y][organism.x] = 'O';

        cout << "\nGeneration: " << generation << '\n';
        cout << "Population: " << population.size() << '\n';

        for (int y = 0; y < SIZE; y++) {
            for (int x = 0; x < SIZE; x++)
                cout << (grid[y][x] ? grid[y][x] : '.') << ' ';
            cout << '\n';
        }

        if (!population.empty()) {
            double avg = 0;

            for (const auto& organism : population)
                avg += organism.mutation;

            avg /= population.size();

            cout << "Average mutation trait: "
                 << fixed << setprecision(2) << avg << '\n';
        }
    }
};

int main() {
    NeuroGrid ecosystem(8);
    int steps;

    cout << "==============================\n";
    cout << "       NEUROGRID v1.0\n";
    cout << "   Artificial Life Simulator\n";
    cout << "==============================\n";

    cout << "Number of simulation steps: ";
    if (!(cin >> steps) || steps < 0) {
        cout << "Invalid input.\n";
        return 1;
    }

    for (int i = 0; i < steps; i++) {
        ecosystem.display();
        ecosystem.simulate();

        if (i != steps - 1)
            cout << "\n------------------------------\n";
    }

    cout << "\nSimulation completed.\n";
    return 0;
}
