🩸 DiaWell System
A robust, C++ based Command Line Interface (CLI) application designed for comprehensive diabetes and wellness management. DiaWell features multi-user authentication, persistent local data storage, and a built-in algorithmic chatbot, all structured using advanced Object-Oriented Programming (OOP) principles.

🚀 Features
Multi-User Authentication: Secure registration and login system. Data is siloed so each user only sees their own medical history.

Insulin Dosage Calculator: Advanced calculator that factors in current blood sugar, carbohydrates consumed, target blood sugar, correction factors, and Active Insulin (IOB) to prevent dose stacking.

Blood Sugar Tracking & Analysis: Logs glucose readings with automated date/time stamping. Includes emergency alerting for Hypoglycemia (<70) and Hyperglycemia (>250), plus trend analysis for historical averages.

Diet & Carbohydrate Tracker: Allows users to log specific meals and calculates total daily carbohydrate intake.

Sleep & Hydration Monitoring: Tracks nightly sleep hours and daily water intake, providing warnings if averages fall below healthy thresholds.

Symptom & Family History Logging: Text-based tracking for long-term health monitoring.

DiaBot (Local AI Assistant): A keyword-driven, lightweight chatbot that provides instant, localized medical advice (e.g., GI index of dal/roti) without requiring an internet connection.

💻 Technical Architecture (OOP)
This project heavily utilizes Object-Oriented Programming to ensure modularity and code reuse:

Inheritance: A base WellnessTracker class defines core properties (username, date, time) and enforces a pure virtual logData() method. Derived classes (BloodSugarTracker, DietTracker, etc.) inherit these traits.

Polymorphism: The override keyword is used extensively to allow child classes to implement their own specific file-saving logic.

File I/O: Uses <fstream> and <sstream> to act as a local database, appending and parsing data from comma-separated values (CSV).

Exception Handling: Uses try-catch blocks for safe string-to-integer (stoi) conversions and custom runtime_error throwing for emergency health alerts.

📂 Data Storage (CSV Database)
DiaWell does not require an external database server. It automatically generates and manages local .csv files in the exact same directory as the executable to ensure data persistence across sessions:

users.csv

blood_sugar_logs.csv

diet_logs.csv

family_history.csv

symptom_logs.csv

sleep_hydration_logs.csv

🛠️ Prerequisites & Installation
Because this project uses modern C++ features (like stoi and override), you must compile it using C++11 or higher.

Compiling via Terminal (GCC/G++)
Open your terminal in the project directory and run:

Bash
g++ main.cpp -o diawell -std=c++11
Then, execute the program:

Windows: .\diawell.exe

Mac/Linux: ./diawell

Compiling via Dev-C++
Open Dev-C++ and go to Tools > Compiler Options.

Check the box for "Add the following commands when calling the compiler".

Enter -std=c++11 in the text box.

Click OK, then press F11 to Compile and Run.

📋 Usage Guide
Launch the App: You will be greeted by the Authentication Menu.

Register: Select Option 2 to create a new profile.

Login: Select Option 1 with your new credentials to access the Main Dashboard.

Navigate: Use the number keys (1-9) to navigate the dashboard features. If you input an invalid character (like a letter), the program's cin.fail() safety net will catch it and ask you to try again.

Exit: Always use Option 9 to safely log out and close the application.