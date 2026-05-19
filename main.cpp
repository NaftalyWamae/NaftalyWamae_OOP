#include <iostream>
#include <vector>
#include <string>
#include <stack>
#include <queue>
#include <cmath>

// ============================================================================
// 1. DATA ABSTRACTION & ENCAPSULATION
// ============================================================================
class UserProfile {
private:
    std::string name;
    double weightKg;
    double heightCm;
    int age;
    char gender; // 'M' or 'F'

public:
    // Constructor to initialize the object
    UserProfile(std::string n, double w, double h, int a, char g)
        : name(n), weightKg(w), heightCm(h), age(a), gender(g) {}

    // Getters and Setters (Controlled access to encapsulated data)
    std::string getName() const { return name; }
    double getWeight() const { return weightKg; }
    double getHeight() const { return heightCm; }
    int getAge() const { return age; }
    char getGender() const { return gender; }
};

// ============================================================================
// 2. INHERITANCE (Base Class)
// HealthModule acts as a parent class. It allows us to use Polymorphism later.
// ============================================================================
class HealthModule {
protected:
    std::string moduleName;

public:
    HealthModule(std::string name) : moduleName(name) {}

    // Helper getter to display menu items dynamically
    std::string getModuleName() const { return moduleName; }

    // Virtual function enabling POLYMORPHISM
    virtual void runModule(const UserProfile& user) = 0;
    virtual ~HealthModule() {}
};

// ============================================================================
// 3. POLYMORPHISM & SPECIFIC HEALTH MODULES (Derived Classes)
// Each class overrides the runModule function to perform its specific logic.
// ============================================================================

class BmiModule : public HealthModule {
public:
    BmiModule() : HealthModule("BMI Calculator") {}

    void runModule(const UserProfile& user) override {
        std::cout << "\n--- " << moduleName << " ---\n";
        double heightMeters = user.getHeight() / 100.0;
        double bmi = user.getWeight() / (heightMeters * heightMeters);

        std::cout << "Your BMI is: " << bmi << "\n";

        // Contextual Health Comments based on results
        if (bmi < 18.5) {
            std::cout << "Health Comment: You are classified as Underweight. Consider consulting a nutritionist to build muscle mass safely.\n";
        } else if (bmi >= 18.5 && bmi < 24.9) {
            std::cout << "Health Comment: Excellent! You are in the Normal/Healthy weight range. Maintain your current active lifestyle.\n";
        } else {
            std::cout << "Health Comment: You are classified in the Overweight/Obese range. Focusing on balanced whole foods and cardio can assist physical health.\n";
        }
    }
};

class BmrAndMacroModule : public HealthModule {
public:
    BmrAndMacroModule() : HealthModule("BMR & Macro Nutrient Splitter") {}

    void runModule(const UserProfile& user) override {
        std::cout << "\n--- " << moduleName << " ---\n";
        double bmr = 0;

        // Harris-Benedict Formula
        if (user.getGender() == 'M' || user.getGender() == 'm') {
            bmr = 88.362 + (13.397 * user.getWeight()) + (4.799 * user.getHeight()) - (5.677 * user.getAge());
        } else {
            bmr = 447.593 + (9.247 * user.getWeight()) + (3.098 * user.getHeight()) - (4.330 * user.getAge());
        }

        std::cout << "Your Basal Metabolic Rate (BMR): " << bmr << " calories/day.\n";
        std::cout << "Health Comment: This is what your body burns at complete rest.\n";

        // Macro Nutrient Splitter implementation (40% Carbs, 30% Protein, 30% Fat)
        double proteinCalories = bmr * 0.30;
        double carbCalories = bmr * 0.40;
        double fatCalories = bmr * 0.30;

        std::cout << "\n--- Base Macro Split Recommendation ---\n";
        std::cout << "Protein (30%): " << (proteinCalories / 4) << "g\n";
        std::cout << "Carbs (40%):   " << (carbCalories / 4) << "g\n";
        std::cout << "Fats (30%):    " << (fatCalories / 9) << "g\n";
        std::cout << "Health Comment: Prioritize hitting your target protein intake to maintain lean mass while managing caloric thresholds.\n";
    }
};

class HydrationModule : public HealthModule {
public:
    HydrationModule() : HealthModule("Hydration Target Tracker") {}

    void runModule(const UserProfile& user) override {
        std::cout << "\n--- " << moduleName << " ---\n";
        // Baseline: 35ml per kg of body weight
        double targetMl = user.getWeight() * 35.0;

        std::cout << "Your recommended daily water intake target is: " << targetMl << " ml (" << (targetMl / 1000.0) << " Liters).\n";

        if (targetMl > 3000) {
            std::cout << "Health Comment: Your body composition requires significant hydration. Space out water intake evenly across your waking hours.\n";
        } else {
            std::cout << "Health Comment: A standard hydration target. Ensure you drink an extra 500ml if exercising today.\n";
        }
    }
};

class IdealWeightModule : public HealthModule {
public:
    IdealWeightModule() : HealthModule("Ideal Body Weight Predictor") {}

    void runModule(const UserProfile& user) override {
        std::cout << "\n--- " << moduleName << " ---\n";
        // Devine Formula (Requires converting height to inches over 5ft)
        double heightInInches = user.getHeight() / 2.54;
        double inchesOver5Ft = heightInInches - 60.0;
        double idealWeightKg = 0.0;

        if (inchesOver5Ft < 0) inchesOver5Ft = 0; // Baseline safety

        if (user.getGender() == 'M' || user.getGender() == 'm') {
            idealWeightKg = 50.0 + (2.3 * inchesOver5Ft);
        } else {
            idealWeightKg = 45.5 + (2.3 * inchesOver5Ft);
        }

        std::cout << "According to medical baselines, your Ideal Body Weight is approximately: " << idealWeightKg << " kg.\n";

        double variance = std::abs(user.getWeight() - idealWeightKg);
        if (variance <= 5.0) {
            std::cout << "Health Comment: You are incredibly close to your clinical ideal physiological weight. Great job balance-building!\n";
        } else {
            std::cout << "Health Comment: Remember, this is a baseline statistical calculation. Muscle mass distributions vary widely per individual lifestyle.\n";
        }
    }
};

class SleepAdvisorModule : public HealthModule {
public:
    SleepAdvisorModule() : HealthModule("Sleep & Recovery Advisor") {}

    void runModule(const UserProfile& user) override {
        std::cout << "\n--- " << moduleName << " ---\n";
        double hours;
        std::cout << "How many hours of sleep did you achieve last night?: ";
        std::cin >> hours;

        if (hours < 6.0) {
            std::cout << "Health Comment: Warning! Sleep deprivation flags active. Growth hormones and mental recovery are compromised. Rest or limit high intensity lifting today.\n";
        } else if (hours >= 6.0 && hours <= 8.0) {
            std::cout << "Health Comment: Moderate Recovery. Your body got enough time to run standard physical repair. You are cleared for baseline routines.\n";
        } else {
            std::cout << "Health Comment: High Recovery State detected. Optimal tissue regeneration achieved. Perfect day to push PRs or perform heavy compounds!\n";
        }
    }
};

class StepCalorieModule : public HealthModule {
public:
    StepCalorieModule() : HealthModule("Daily Step & Calorie Burner") {}

    void runModule(const UserProfile& user) override {
        std::cout << "\n--- " << moduleName << " ---\n";
        int steps;
        std::cout << "Enter total steps walked today: ";
        std::cin >> steps;

        // Approx 0.04 calories burned per average step
        double activeCalories = steps * 0.04;
        std::cout << "You burned roughly " << activeCalories << " active kilocalories from walking.\n";

        if (steps >= 10000) {
            std::cout << "Health Comment: Outstanding! You hit the golden cardiovascular standard threshold of 10k steps. Metabolic activity is high.\n";
        } else if (steps >= 5000) {
            std::cout << "Health Comment: Moderately active day, but you are sitting in a semi-sedentary pattern. Try to go for a brief 15-minute evening walk.\n";
        } else {
            std::cout << "Health Comment: High sedentary pattern warning. Extended stillness impacts metabolic metrics. Stand up and shake out every hour.\n";
        }
    }
};

// ============================================================================
// 4. WORKOUT LOGGER WITH ADVANCED DATA STRUCTURES (STACKS & QUEUES)
// ============================================================================
class WorkoutLoggerModule : public HealthModule {
public:
    WorkoutLoggerModule() : HealthModule("Workout Session Logger") {}

    void runModule(const UserProfile& user) override {
        std::cout << "\n--- " << moduleName << " ---\n";

        // 🧮 QUEUE: First In, First Out (FIFO). Perfect for mapping our target circuit order.
        std::queue<std::string> exerciseCircuit;
        // 🧮 STACK: Last In, First Out (LIFO). Perfect for logging/undoing performance weights.
        std::stack<double> weightHistory;

        std::cout << "Setting up a standard 3-Stage Circuit Plan for safety validation...\n";
        exerciseCircuit.push("Compound Movement (e.g., Squats/Press)");
        exerciseCircuit.push("Accessory Movement (e.g., Lunges/Extensions)");
        exerciseCircuit.push("Core Stabilization (e.g., Planks)");

        while (!exerciseCircuit.empty()) {
            std::cout << "\nActive Target: " << exerciseCircuit.front() << "\n";
            double weightUsed;
            std::cout << "Enter peak working weight used (kg): ";
            std::cin >> weightUsed;

            weightHistory.push(weightUsed);
            exerciseCircuit.pop(); // Progress to the next structural item in the queue
        }

        std::cout << "\n--- Performance Logs Saved (Reviewing Stack in Reverse Order) ---\n";
        while (!weightHistory.empty()) {
            std::cout << "Logged Weight entry checked off: " << weightHistory.top() << " kg\n";
            weightHistory.pop(); // Pop off top of stack
        }
        std::cout << "Health Comment: Logged successfully! Reviewing exercises backward helps cross-examine neurological output relative to accumulating systemic fatigue.\n";
    }
};

// ============================================================================
// MAIN APPLICATION ENGINE
// ============================================================================
int main() {
    std::cout << "==========================================\n";
    std::cout << " Welcome to FitTrack Premium OOP Console \n";
    std::cout << "==========================================\n\n";

    // Collecting primary details to build our core user profile
    std::string name;
    double weight, height;
    int age;
    char gender;

    std::cout << "Enter Name: ";
    std::getline(std::cin, name);
    std::cout << "Enter Weight (kg): ";
    std::cin >> weight;
    std::cout << "Enter Height (cm): ";
    std::cin >> height;
    std::cout << "Enter Age: ";
    std::cin >> age;
    std::cout << "Enter Gender (M/F): ";
    std::cin >> gender;

    // 🧮 OBJECT creation based on the UserProfile CLASS blueprints
    UserProfile user(name, weight, height, age, gender);

    // 🧮 VECTOR: Dynamic array holding pointers to our polymorphism-driven modules
    std::vector<HealthModule*> applicationModules;

    // Dynamic compilation initialization
    applicationModules.push_back(new BmiModule());
    applicationModules.push_back(new BmrAndMacroModule());
    applicationModules.push_back(new HydrationModule());
    applicationModules.push_back(new IdealWeightModule());
    applicationModules.push_back(new SleepAdvisorModule());
    applicationModules.push_back(new StepCalorieModule());
    applicationModules.push_back(new WorkoutLoggerModule());

    int choice = 0;
    while (true) {
        std::cout << "\n==========================================";
        std::cout << "\n MAIN METRIC SELECTION MENU";
        std::cout << "\n==========================================\n";

        // --- FIXED MENU ITERATOR ---
        // Loops through the pointer array and accesses the virtual name values correctly.
        for (size_t i = 0; i < applicationModules.size(); ++i) {
            std::cout << (i + 1) << ". " << applicationModules[i]->getModuleName() << "\n";
        }
        std::cout << (applicationModules.size() + 1) << ". Exit Platform System\n";
        std::cout << "Choose an evaluation option (1-" << (applicationModules.size() + 1) << "): ";
        std::cin >> choice;

        if (choice == applicationModules.size() + 1) {
            std::cout << "\nClosing profile metrics engine safely. Keep training hard, " << user.getName() << "!\n";
            break;
        }

        if (choice >= 1 && choice <= static_cast<int>(applicationModules.size())) {
            // Polymorphically invoking the exact module logic at runtime via the pointer array
            applicationModules[choice - 1]->runModule(user);
        } else {
            std::cout << "System Input Selection Error. Try an explicit numerical menu option.\n";
        }
    }

    // Cleanup allocated memory pointers within vectors to prevent leakage
    for (HealthModule* mod : applicationModules) {
        delete mod;
    }

    return 0;
}
