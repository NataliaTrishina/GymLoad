#include <iostream>
#include <string>
#include <utility>
#include <iomanip>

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

int main() {
    GymCalculator calc;
    WorkoutInput input;

    cout << "=== GymLoad: Workout Load Calculator ===" << endl;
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
        cout << "Error: Input values must be positive numbers (reps <= 50)!" << endl;
        return 1;
    }

    double oneRM = calc.calculate1RM(input.weight, input.reps);
    auto workWeights = calc.calculateWorkWeights(oneRM, input.goal);
    double tonnage = calc.calculateTonnage(input.weight, input.reps, input.sets);

    cout << fixed << setprecision(1);
    cout << "\n--- Results for: " << input.exerciseName << " ---" << endl;
    cout << "One-Rep Max (1RM): " << oneRM << " kg" << endl;
    cout << "Recommended work weight: " << workWeights.first << " - " << workWeights.second << " kg" << endl;
    cout << "Total tonnage: " << tonnage << " kg" << endl;

    return 0;
}
