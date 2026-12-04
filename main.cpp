#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <utility>
#include <iomanip>
#include <ctime>

using namespace std;

struct WorkoutInput {
    string exerciseName;
    double weight;
    int reps;
    int sets;
    string goal;
};

struct WorkoutResult {
    string date;
    string exerciseName;
    double oneRepMax;
    double minWorkWeight;
    double maxWorkWeight;
    double tonnage;
};

class GymCalculator {
public:
    bool validate(const WorkoutInput& input) {
        return input.weight > 0 && input.reps > 0 && input.reps <= 50 && input.sets > 0;
    }

    // Epley formula: 1RM = W * (1 + R / 30)
    double calculate1RM(double weight, int reps) {
        if (reps == 1) return weight;
        return weight * (1.0 + static_cast<double>(reps) / 30.0);
    }

    pair<double, double> calculateWorkWeights(double oneRM, const string& goal) {
        if (goal == "1") {        // Strength: 85-95%
            return { oneRM * 0.85, oneRM * 0.95 };
        } else if (goal == "2") { // Hypertrophy: 70-80%
            return { oneRM * 0.70, oneRM * 0.80 };
        } else {                  // Endurance: 50-65%
            return { oneRM * 0.50, oneRM * 0.65 };
        }
    }

    double calculateTonnage(double weight, int reps, int sets) {
        return weight * reps * sets;
    }
};

class HistoryManager {
private:
    string filePath;

    string getCurrentDate() {
        time_t now = time(nullptr);
        tm* ltm = localtime(&now);
        char buf[20];
        strftime(buf, sizeof(buf), "%d.%m.%Y", ltm);
        return string(buf);
    }

public:
    HistoryManager(const string& path = "history.txt") : filePath(path) {}

    void saveResult(WorkoutResult res) {
        res.date = getCurrentDate();
        ofstream out(filePath, ios::app);
        if (out.is_open()) {
            out << fixed << setprecision(1);
            out << "[" << res.date << "] " << res.exerciseName
                << " | 1RM: " << res.oneRepMax << " kg"
                << " | Work weight: " << res.minWorkWeight << "-" << res.maxWorkWeight << " kg"
                << " | Tonnage: " << res.tonnage << " kg\n";
            out.close();
            cout << "Result successfully saved to " << filePath << "!\n";
        } else {
            cout << "Error: Could not open file for saving.\n";
        }
    }

    void loadHistory() {
        ifstream in(filePath);
        if (!in.is_open()) {
            cout << "History is empty.\n";
            return;
        }
        cout << "\n=== Workout History ===\n";
        string line;
        while (getline(in, line)) {
            cout << line << "\n";
        }
        in.close();
    }
};

int main() {
    GymCalculator calc;
    HistoryManager history;
    int choice = -1;

    while (choice != 0) {
        cout << "\n=== GymLoad: Menu ===\n";
        cout << "1. New load calculation\n";
        cout << "2. View history\n";
        cout << "0. Exit\n";
        cout << "Your choice: ";
        cin >> choice;
        cin.ignore();

        if (choice == 1) {
            WorkoutInput input;
            cout << "Enter exercise name: ";
            getline(cin, input.exerciseName);

            cout << "Enter working weight (kg): ";
            cin >> input.weight;

            cout << "Enter number of reps: ";
            cin >> input.reps;

            cout << "Enter number of sets: ";
            cin >> input.sets;

            cout << "Select goal (1 - Strength, 2 - Hypertrophy, 3 - Endurance): ";
            cin >> input.goal;

            if (!calc.validate(input)) {
                cout << "Error: Input values must be positive numbers (reps <= 50)!\n";
                continue;
            }

            double oneRM = calc.calculate1RM(input.weight, input.reps);
            auto workWeights = calc.calculateWorkWeights(oneRM, input.goal);
            double tonnage = calc.calculateTonnage(input.weight, input.reps, input.sets);

            cout << fixed << setprecision(1);
            cout << "\n--- Results for: " << input.exerciseName << " ---\n";
            cout << "One-Rep Max (1RM): " << oneRM << " kg\n";
            cout << "Recommended work weight: " << workWeights.first << " - " << workWeights.second << " kg\n";
            cout << "Total tonnage: " << tonnage << " kg\n";

            char saveChoice;
            cout << "Save result to history? (y/n): ";
            cin >> saveChoice;
            if (saveChoice == 'y' || saveChoice == 'Y') {
                WorkoutResult res{ "", input.exerciseName, oneRM, workWeights.first, workWeights.second, tonnage };
                history.saveResult(res);
            }
        } else if (choice == 2) {
            history.loadHistory();
        } else if (choice != 0) {
            cout << "Invalid menu option.\n";
        }
    }

    cout << "See you at the gym!\n";
    return 0;
}
