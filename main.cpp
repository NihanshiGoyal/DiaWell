#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <stdexcept>
#include <sstream>
#include <algorithm>
#include <ctime>

using namespace std;

// ==========================================
// TIME UTILITIES (Dynamic Data)
// ==========================================
string getCurrentDate() {
    time_t now = time(0);
    tm *ltm = localtime(&now);
    char buffer[11];
    strftime(buffer, sizeof(buffer), "%Y-%m-%d", ltm); 
    return string(buffer);
}

string getCurrentTime() {
    time_t now = time(0);
    tm *ltm = localtime(&now);
    char buffer[10];
    strftime(buffer, sizeof(buffer), "%I:%M %p", ltm); 
    return string(buffer);
}

// ==========================================
// AUTHENTICATION SYSTEM
// ==========================================
class UserManager {
public:
    bool registerUser(string username, string password) {
        ifstream inFile("users.csv");
        string line, storedUser;
        if (inFile.is_open()) {
            while (getline(inFile, line)) {
                stringstream ss(line);
                getline(ss, storedUser, ',');
                if (storedUser == username) {
                    cout << "-> Error: Username already exists.\n";
                    inFile.close();
                    return false;
                }
            }
            inFile.close();
        }

        ofstream outFile("users.csv", ios::app);
        if (outFile.is_open()) {
            outFile << username << "," << password << "\n";
            outFile.close();
            cout << "-> Registration successful! You can now log in.\n";
            return true;
        }
        return false;
    }

    bool loginUser(string username, string password) {
        ifstream file("users.csv");
        if (!file.is_open()) {
            cout << "-> No users registered yet. Please register first.\n";
            return false;
        }

        string line, storedUser, storedPass;
        while (getline(file, line)) {
            stringstream ss(line);
            getline(ss, storedUser, ',');
            getline(ss, storedPass, ',');
            
            if (storedUser == username && storedPass == password) {
                file.close();
                return true;
            }
        }
        file.close();
        cout << "-> Error: Incorrect username or password.\n";
        return false;
    }
};

// ==========================================
// BASE CLASS
// ==========================================
class WellnessTracker {
protected:
    string username;
    string date;
    string time;
public:
    WellnessTracker(string user) : username(user) {
        date = getCurrentDate();
        time = getCurrentTime();
    }
    // Overload for searching a specific date rather than today
    WellnessTracker(string user, string specificDate) : username(user), date(specificDate) {
        time = ""; 
    }
    virtual ~WellnessTracker() {}
    virtual void logData() = 0; 
};

// ==========================================
// FEATURE 1: Insulin Dosage Calculator
// ==========================================
class InsulinCalculator {
private:
    int targetBloodSugar;
    int correctionFactor;
    int carbRatio;
    double actionDurationHours;

public:
    InsulinCalculator(int target, int cf, int cr, double duration = 4.0) 
        : targetBloodSugar(target), correctionFactor(cf), carbRatio(cr), actionDurationHours(duration) {}
    
    void calculateDose(int currentSugar, int carbsEaten, double lastDose = 0.0, double hoursSinceLastDose = 0.0) {
        double correctionDose = 0;
        double activeInsulin = 0;

        if (lastDose > 0 && hoursSinceLastDose < actionDurationHours) {
            activeInsulin = lastDose * (1.0 - (hoursSinceLastDose / actionDurationHours));
        }

        if (currentSugar > targetBloodSugar) {
            correctionDose = (double)(currentSugar - targetBloodSugar) / correctionFactor;
            correctionDose -= activeInsulin;
            if (correctionDose < 0) correctionDose = 0; 
        }

        double mealDose = (double)carbsEaten / carbRatio;
        double totalDose = correctionDose + mealDose;

        cout << "\n========================================\n";
        cout << "       INSULIN DOSE CALCULATION         \n";
        cout << "========================================\n";
        if (activeInsulin > 0) {
            cout << "! Active Insulin (IOB): " << activeInsulin << " units remaining.\n";
            cout << "  (Correction dose reduced to prevent stacking)\n";
        }
        cout << "Correction Dose:      " << correctionDose << " units\n";
        cout << "Meal Dose:            " << mealDose << " units\n";
        cout << "----------------------------------------\n";
        cout << "-> Recommended Dose:  " << totalDose << " units\n";
        cout << "========================================\n";
    }
};

// ==========================================
// FEATURE 2 & 3: Blood Sugar Tracker & Trends
// ==========================================
class BloodSugarTracker : public WellnessTracker {
private:
    int bloodSugarLevel;
public:
    BloodSugarTracker(string user, int level = 0) : WellnessTracker(user), bloodSugarLevel(level) {}

    void logData() override {
        ofstream file("blood_sugar_logs.csv", ios::app);
        if (file.is_open()) {
            file << username << "," << date << "," << time << "," << bloodSugarLevel << "\n";
            file.close();
            cout << "-> Blood sugar logged successfully.\n";
        }
    }

    void checkEmergencyAlert() {
        try {
            if (bloodSugarLevel < 70) throw runtime_error("HYPOGLYCEMIA! Eat 15g of fast-acting carbs immediately.");
            if (bloodSugarLevel > 250) throw runtime_error("HYPERGLYCEMIA! Check for ketones and administer correction dose.");
            cout << "-> Status: Blood sugar is in a safe range.\n";
        } catch (const runtime_error& e) {
            cout << "\n!!! EMERGENCY ALERT: " << e.what() << " !!!\n";
        }
    }

    void analyzeTrends() {
        ifstream file("blood_sugar_logs.csv");
        if (!file.is_open()) {
            cout << "-> No historical data available to analyze.\n";
            return;
        }

        string line, fileUser, fileDate, fileTime, valueStr;
        int totalSugar = 0, count = 0;
        int highest = 0, lowest = 9999; 

        while (getline(file, line)) {
            stringstream ss(line);
            getline(ss, fileUser, ',');
            getline(ss, fileDate, ','); 
            getline(ss, fileTime, ',');
            getline(ss, valueStr, ',');

            if (fileUser == username) {
                try {
                    int value = stoi(valueStr); 
                    totalSugar += value;
                    count++;
                    if (value > highest) highest = value;
                    if (value < lowest) lowest = value;
                } catch (...) {}
            }
        }
        file.close();

        if (count > 0) {
            int average = totalSugar / count;
            cout << "\n========================================\n";
            cout << "        GLUCOSE TREND ANALYSIS          \n";
            cout << "========================================\n";
            cout << "Total Readings Logged: " << count << "\n";
            cout << "Average Blood Sugar:   " << average << " mg/dL\n";
            cout << "Highest Reading:       " << highest << " mg/dL\n";
            cout << "Lowest Reading:        " << lowest << " mg/dL\n";
            cout << "----------------------------------------\n";
            
            if (average > 150) {
                cout << "! Trend Warning: Your average is running high.\n";
            } else if (average < 80) {
                cout << "! Trend Warning: Your average is running dangerously low.\n";
            } else {
                cout << "-> Excellent! Your average blood sugar is stable.\n";
            }
            cout << "========================================\n";
        } else {
            cout << "-> Not enough valid data for analysis.\n";
        }
    }
};

// ==========================================
// FEATURE 4: Diet Tracker
// ==========================================
class DietTracker : public WellnessTracker {
private:
    string mealItem;
    int carbs;
public:
    // For logging a new meal
    DietTracker(string user, string meal, int c) : WellnessTracker(user), mealItem(meal), carbs(c) {}
    // For calculating daily totals
    DietTracker(string user, string searchDate, bool isSearch) : WellnessTracker(user, searchDate), mealItem(""), carbs(0) {}

    void logData() override {
        ofstream file("diet_logs.csv", ios::app);
        if (file.is_open()) {
            file << username << "," << date << "," << time << "," << mealItem << "," << carbs << "\n";
            file.close();
            cout << "-> Meal logged successfully.\n";
        }
    }

    void calculateDailyCarbs() {
        ifstream file("diet_logs.csv");
        if (!file.is_open()) {
            cout << "-> No diet data available.\n";
            return;
        }

        string line, fileUser, fileDate, fileTime, fileMeal, fileCarbsStr;
        int totalCarbs = 0;

        while (getline(file, line)) {
            stringstream ss(line);
            getline(ss, fileUser, ',');
            getline(ss, fileDate, ','); 
            getline(ss, fileTime, ',');
            getline(ss, fileMeal, ',');
            getline(ss, fileCarbsStr, ',');

            if (fileUser == username && fileDate == date) {
                try {
                    totalCarbs += stoi(fileCarbsStr);
                } catch (...) {}
            }
        }
        file.close();

        cout << "\n========================================\n";
        cout << "       DAILY CARBOHYDRATE SUMMARY       \n";
        cout << "========================================\n";
        cout << "Date: " << date << "\n";
        cout << "Total Carbs Consumed: " << totalCarbs << " grams\n";
        cout << "========================================\n";
    }
};

// ==========================================
// FEATURE 5: Family History
// ==========================================
class FamilyHistory {
private:
    string username;
    string relation;
    string conditionType;
public:
    FamilyHistory(string user, string rel = "", string cond = "") : username(user), relation(rel), conditionType(cond) {}
    
    void saveHistory() {
        ofstream file("family_history.csv", ios::app);
        if (file.is_open()) {
            file << username << "," << relation << "," << conditionType << "\n";
            file.close();
            cout << "-> Family history updated.\n";
        }
    }

    void viewHistory() {
        ifstream file("family_history.csv");
        if (!file.is_open()) {
            cout << "-> No family history found.\n";
            return;
        }

        string line, fileUser, r, c;
        cout << "\n========================================\n";
        cout << "         FAMILY MEDICAL HISTORY         \n";
        cout << "========================================\n";
        while(getline(file, line)) {
            stringstream ss(line);
            getline(ss, fileUser, ',');
            getline(ss, r, ','); 
            getline(ss, c, ',');
            if (fileUser == username) {
                cout << "- " << r << " : " << c << "\n";
            }
        }
        file.close();
        cout << "========================================\n";
    }
};

// ==========================================
// FEATURE 6: AI Chatbot
// ==========================================
class AIChatbot {
public:
    void getResponse(string userInput) {
        transform(userInput.begin(), userInput.end(), userInput.begin(), ::tolower);

        cout << "\nDiaBot: ";

        if (userInput.find("diet") != string::npos || userInput.find("food") != string::npos || userInput.find("eat") != string::npos) {
            cout << "Focus on low glycemic index (GI) foods. Complex carbs like lentils (dal), whole wheat (roti), and leafy greens are great.\n";
        } 
        else if (userInput.find("hypoglycemia") != string::npos || userInput.find("low sugar") != string::npos) {
            cout << "If your blood sugar drops below 70 mg/dL, consume 15 grams of fast-acting carbs and wait 15 minutes to recheck.\n";
        } 
        else if (userInput.find("insulin") != string::npos || userInput.find("dose") != string::npos) {
            cout << "Insulin doses depend on your current blood sugar, carbs eaten, and active insulin. Use the Calculator (Option 1)!\n";
        } 
        else if (userInput.find("exercise") != string::npos || userInput.find("workout") != string::npos) {
            cout << "Light exercise like a 30-minute walk can help lower blood sugar.\n";
        } 
        else {
            cout << "I'm still learning! Try asking me about 'diet', 'low sugar', 'insulin', or 'exercise'.\n";
        }
        cout << "----------------------------------------\n";
    }
};

// ==========================================
// FEATURE 7: Symptom Tracker
// ==========================================
class SymptomTracker : public WellnessTracker {
private:
    string symptomDesc;
public:
    SymptomTracker(string user, string desc = "") : WellnessTracker(user), symptomDesc(desc) {}
    
    void logData() override {
        ofstream file("symptom_logs.csv", ios::app);
        if (file.is_open()) {
            file << username << "," << date << "," << time << "," << symptomDesc << "\n";
            file.close();
            cout << "-> Symptom logged successfully.\n";
        }
    }

    void viewSymptoms() {
        ifstream file("symptom_logs.csv");
        if (!file.is_open()) {
            cout << "-> No symptoms logged.\n";
            return;
        }

        string line, fileUser, fileDate, fileTime, sym;
        cout << "\n========================================\n";
        cout << "            SYMPTOM HISTORY             \n";
        cout << "========================================\n";
        while(getline(file, line)) {
            stringstream ss(line);
            getline(ss, fileUser, ',');
            getline(ss, fileDate, ','); 
            getline(ss, fileTime, ','); 
            getline(ss, sym, ',');
            if (fileUser == username) {
                cout << "[" << fileDate << " " << fileTime << "] " << sym << "\n";
            }
        }
        file.close();
        cout << "========================================\n";
    }
};

// ==========================================
// FEATURE 8: Sleep Quality & Hydration
// ==========================================
class SleepHydrationTracker : public WellnessTracker {
private:
    int hoursSlept;
    int waterGlasses;
public:
    SleepHydrationTracker(string user, int sleep = 0, int water = 0) : WellnessTracker(user), hoursSlept(sleep), waterGlasses(water) {}
    
    void logData() override {
        ofstream file("sleep_hydration_logs.csv", ios::app);
        if (file.is_open()) {
            file << username << "," << date << "," << time << "," << hoursSlept << "hrs," << waterGlasses << "glasses\n";
            file.close();
            cout << "-> Sleep and hydration logged successfully.\n";
        }
    }

    void analyzeSleepHydration() {
        ifstream file("sleep_hydration_logs.csv");
        if (!file.is_open()) {
            cout << "-> No sleep/hydration data found.\n";
            return;
        }

        string line, fileUser, fileDate, fileTime, slpStr, wtrStr;
        int totalSleep = 0, totalWater = 0, count = 0;

        while(getline(file, line)) {
            stringstream ss(line);
            getline(ss, fileUser, ',');
            getline(ss, fileDate, ','); 
            getline(ss, fileTime, ','); 
            getline(ss, slpStr, ','); 
            getline(ss, wtrStr, ',');

            if (fileUser == username) {
                try {
                    totalSleep += stoi(slpStr); 
                    totalWater += stoi(wtrStr); 
                    count++;
                } catch(...) {}
            }
        }
        file.close();

        if(count > 0) {
            int avgSleep = totalSleep / count;
            int avgWater = totalWater / count;
            
            cout << "\n========================================\n";
            cout << "       SLEEP & HYDRATION ANALYSIS       \n";
            cout << "========================================\n";
            cout << "Average Sleep: " << avgSleep << " hours/night\n";
            cout << "Average Water: " << avgWater << " glasses/day\n";
            cout << "----------------------------------------\n";
            
            if(avgSleep < 7) cout << "! Warning: You are averaging less than 7 hours of sleep.\n";
            else cout << "-> Your average sleep is looking good.\n";
            
            if(avgWater < 8) cout << "! Warning: Try to drink more water.\n";
            else cout << "-> Great job staying hydrated!\n";
            cout << "========================================\n";
        }
    }
};

// ==========================================
// MAIN FUNCTION: Multi-User Interface
// ==========================================
int main() {
    UserManager auth;
    string activeUser = "";
    bool loggedIn = false;

    cout << "========================================\n";
    cout << "       Welcome to DiaWell System        \n";
    cout << "========================================\n";

    // PHASE 1: AUTHENTICATION LOOP
    while (!loggedIn) {
        int authChoice;
        cout << "\n1. Login\n2. Register\n3. Exit App\nChoice: ";
        cin >> authChoice;

        if (cin.fail()) {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "Invalid input. Please enter a number.\n";
            continue;
        }

        if (authChoice == 1) {
            string user, pass;
            cout << "Username: "; cin >> user;
            cout << "Password: "; cin >> pass;
            if (auth.loginUser(user, pass)) {
                activeUser = user;
                loggedIn = true;
                cout << "\n-> Welcome back, " << activeUser << "!\n";
            }
        } 
        else if (authChoice == 2) {
            string user, pass;
            cout << "Choose Username: "; cin >> user;
            cout << "Choose Password: "; cin >> pass;
            auth.registerUser(user, pass);
        } 
        else if (authChoice == 3) {
            cout << "Exiting DiaWell. Stay healthy!\n";
            return 0; 
        } 
        else {
            cout << "Invalid choice.\n";
        }
    }

    // PHASE 2: MAIN DASHBOARD LOOP
    while (true) {
        int choice;
        cout << "\n========================================\n";
        cout << "         " << activeUser << "'s DASHBOARD\n";
        cout << "========================================\n";
        cout << "1. Insulin Dosage Calculator\n2. Log Blood Sugar & Check Alerts\n3. Log Diet & Carbs\n";
        cout << "4. Log Family History\n5. Ask AI Chatbot\n6. Log Symptoms\n7. Log Sleep & Hydration\n";
        cout << "8. Run Glucose Trend Analysis\n9. Logout & Exit\n";
        cout << "Choose an option: ";
        cin >> choice;

        if (cin.fail()) {
            cin.clear(); 
            cin.ignore(10000, '\n'); 
            cout << "Invalid input. Please enter a number.\n";
            continue; 
        }

        if (choice == 1) {
            int current, carbs;
            double lastDose = 0.0, hoursPassed = 0.0;
            char tookRecent;

            cout << "Enter current blood sugar: "; cin >> current;
            cout << "Enter carbs eaten (g): "; cin >> carbs;
            cout << "Did you take insulin in the last 4 hours? (y/n): "; cin >> tookRecent;
            
            if (tookRecent == 'y' || tookRecent == 'Y') {
                cout << "How many units did you take?: "; cin >> lastDose;
                cout << "How many hours ago? (e.g., 1.5): "; cin >> hoursPassed;
            }

            InsulinCalculator calc(100, 50, 15, 4.0); 
            calc.calculateDose(current, carbs, lastDose, hoursPassed);
        } 
        else if (choice == 2) {
            int sugar;
            cout << "Enter blood sugar reading: "; cin >> sugar;
            
            BloodSugarTracker bst(activeUser, sugar); 
            bst.logData();
            bst.checkEmergencyAlert();
        }
        else if (choice == 3) {
            int dietChoice;
            cout << "1. Log a Meal\n2. View Daily Total Carbs\nChoice: "; cin >> dietChoice;
            
            if (dietChoice == 1) {
                string meal; int carbs;
                cout << "Enter meal name: "; 
                cin.ignore(); getline(cin, meal);
                cout << "Enter carbs (g): "; cin >> carbs;
                
                DietTracker dt(activeUser, meal, carbs); 
                dt.logData();
            } else {
                string searchDate;
                cout << "Enter date to search (YYYY-MM-DD): "; cin >> searchDate;
                
                DietTracker dt(activeUser, searchDate, true); 
                dt.calculateDailyCarbs();
            }
        }
        else if (choice == 4) {
            int sub;
            cout << "1. Log Family History\n2. View History\nChoice: "; cin >> sub;
            if (sub == 1) {
                string rel, cond;
                cout << "Enter relation (e.g., Father): "; cin >> rel;
                cout << "Enter condition: "; 
                cin.ignore(); getline(cin, cond);
                
                FamilyHistory fh(activeUser, rel, cond);
                fh.saveHistory();
            } else {
                FamilyHistory fh(activeUser);
                fh.viewHistory();
            }
        }
        else if (choice == 5) {
            string userQuestion;
            cout << "\nAsk DiaBot a question: ";
            cin.ignore(); 
            getline(cin, userQuestion); 
            
            AIChatbot bot;
            bot.getResponse(userQuestion);
        }
        else if (choice == 6) {
            int sub;
            cout << "1. Log Symptom\n2. View Symptoms\nChoice: "; cin >> sub;
            if (sub == 1) {
                string symp;
                cout << "Enter symptom: "; 
                cin.ignore(); getline(cin, symp);
                
                SymptomTracker st(activeUser, symp);
                st.logData();
            } else {
                SymptomTracker st(activeUser);
                st.viewSymptoms();
            }
        }
        else if (choice == 7) {
            int sub;
            cout << "1. Log Sleep & Hydration\n2. Analyze Data\nChoice: "; cin >> sub;
            if (sub == 1) {
                int sleep, water;
                cout << "Hours slept: "; cin >> sleep;
                cout << "Glasses of water: "; cin >> water;
                
                SleepHydrationTracker sht(activeUser, sleep, water);
                sht.logData();
            } else {
                SleepHydrationTracker sht(activeUser);
                sht.analyzeSleepHydration();
            }
        }
        else if (choice == 8) {
            BloodSugarTracker analyzer(activeUser); 
            analyzer.analyzeTrends();
        }
        else if (choice == 9) {
            cout << "Logging out " << activeUser << ". Stay healthy!\n";
            break; 
        } 
        else {
            cout << "Invalid choice.\n";
        }
    }
    return 0;
}
