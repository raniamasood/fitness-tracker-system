#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
using namespace std;

// ---------- Base Class: Person ----------
class Person {
protected:
    string id, name, password;

public:
    string getID() { return id; }
    string getName() { return name; }
    string getPassword() { return password; }

    virtual void displayInfo() {
        cout << "Person: " << name << "\n";
    }

    virtual ~Person() {}
};

// ---------- Derived Class: Customer ----------
class Customer : public Person {
    int age;
    double weight, height;
    string goal;

public:
    Customer() {
        cout << "[Constructor] Customer object created.\n";
    }

    ~Customer() {
        cout << "[Destructor] Customer object destroyed.\n";
    }

    void registerUser() {
        cout << "\n--- Register New User ---\n";
        cout << "Enter Name: "; getline(cin >> ws, name);
        cout << "Set Password: "; getline(cin, password);
        cout << "Enter Age: "; cin >> age;
        cout << "Enter Weight (kg): "; cin >> weight;
        cout << "Enter Height (cm): "; cin >> height;
        cin.ignore(); // to fix skipping goal input
        cout << "Goal (cut/bulk): "; getline(cin, goal);

        id = generateID();
        saveToFile();
        cout << " Your ID is: " << id << " (remember it)\n";
    }

    void viewUserPanel() {
        cout << "\n--- Fitness Summary ---\n";
        double bmr = (10 * weight) + (6.25 * height) - (5 * age) + 5;
        if (goal == "cut")
            cout << "Suggested calories (cut): " << bmr - 500 << " kcal/day\n";
        else
            cout << "Suggested calories (bulk): " << bmr + 500 << " kcal/day\n";

        string activity;
        cout << "Track activity? (steps/running/none): ";
        cin >> activity;
        double burned = 0;

        if (activity == "steps") {
            int steps; cout << "Steps walked: "; cin >> steps;
            burned = 0.04 * steps;
        } else if (activity == "running") {
            int mins; cout << "Minutes run: "; cin >> mins;
            burned = 0.0175 * 8 * weight * mins;
        }

        if (burned > 0)
            cout << "Calories burned: " << burned << " kcal\n";

        int bpm = 70 + (age % 5) + ((int)weight / 10);
        cout << "Simulated Heartbeat: " << bpm << " bpm\n";

        askExerciseInfo(); // New Feature Call
    }

    void askExerciseInfo() {
        string answer;
        cout << "\nWant exercise suggestions? (yes/no): ";
        cin >> answer;
        if (answer == "yes") {
            string muscle;
            cout << "Enter muscle group (chest/back/abs): ";
            cin >> muscle;
            if (muscle == "chest") {
                cout << "- Push-ups: 3x15\n- Bench Press: 4x10\n- Dumbbell Fly: 3x12\n";
            } else if (muscle == "back") {
                cout << "- Pull-ups: 3x10\n- Deadlifts: 4x8\n- Lat Pulldown: 3x12\n";
            } else if (muscle == "abs") {
                cout << "- Crunches: 3x20\n- Planks: 3x1 min\n- Leg Raises: 3x15\n";
            } else {
                cout << "Invalid muscle group.\n";
            }
        }
    }

    void displayInfo() override {
        cout << "Customer Name: " << name << ", ID: " << id << "\n";
    }

    bool login(string inputID, string inputPass) {
        ifstream file("customers.txt");
        string line;
        while (getline(file, line)) {
            stringstream ss(line);
            string data[7];
            for (int i = 0; i < 7; ++i) getline(ss, data[i], '|');

            if (data[0] == inputID && data[2] == inputPass) {
                id = data[0]; name = data[1]; password = data[2];
                age = stoi(data[3]);
                weight = stod(data[4]);
                height = stod(data[5]);
                goal = data[6];
                return true;
            }
        }
        return false;
    }

private:
    string generateID() {
        ifstream file("customers.txt");
        int lastID = 1000;
        string line;
        while (getline(file, line)) {
            stringstream ss(line);
            string idStr;
            getline(ss, idStr, '|');
            if (!idStr.empty())
                lastID = stoi(idStr);
        }
        return to_string(lastID + 1);
    }

    void saveToFile() {
        ofstream outFile("customers.txt", ios::app);
        outFile << id << '|' << name << '|' << password << '|' << age << '|'
                << weight << '|' << height << '|' << goal << '\n';
    }
};

// ---------- Admin Class ----------
class Admin {
    string username = "admin";
    string password = "admin123";
public:
    bool login() {
        string user, pass;
        cout << "\n--- Admin Login ---\n";
        cout << "Username: "; cin >> ws; getline(cin, user);
        cout << "Password: "; getline(cin, pass);
        return (user == username && pass == password);
    }

    void menu() {
        int choice;
        do {
            cout << "\n--- Admin Panel ---\n";
            cout << "1. View All Users\n";
            cout << "2. Update User Info\n";
            cout << "3. Simulate Heartbeat\n";
            cout << "4. Back to Main Menu\n";
            cout << "Choice: "; cin >> choice;

            switch (choice) {
                case 1: viewAll(); break;
                case 2: searchAndUpdateUser(); break;
                case 3: simulateHeartbeat(); break;
                case 4: break;
                default: cout << "Invalid option.\n";
            }
        } while (choice != 4);
    }

private:
    void viewAll() {
        ifstream file("customers.txt");
        string line;
        cout << "\n--- All Users ---\n";
        while (getline(file, line)) {
            stringstream ss(line);
            string id, name, _, age, weight, height, goal;
            getline(ss, id, '|'); getline(ss, name, '|'); getline(ss, _, '|');
            getline(ss, age, '|'); getline(ss, weight, '|');
            getline(ss, height, '|'); getline(ss, goal, '|');

            cout << "ID: " << id << ", Name: " << name
                 << ", Age: " << age << ", Weight: " << weight
                 << "kg, Height: " << height << "cm, Goal: " << goal << "\n";
        }
    }

    void searchAndUpdateUser() {
        int method;
        cout << "\nSearch User by:\n1. ID\n2. Name\nChoose option: ";
        cin >> method;

        string target;
        if (method == 1) {
            cout << "Enter User ID: ";
            cin >> target;
        } else if (method == 2) {
            cout << "Enter User Name: ";
            cin >> ws; getline(cin, target);
        } else {
            cout << "Invalid option.\n";
            return;
        }

        ifstream inFile("customers.txt");
        ofstream tempFile("temp.txt");
        string line;
        bool found = false;

        while (getline(inFile, line)) {
            stringstream ss(line);
            string data[7];
            for (int i = 0; i < 7; ++i) getline(ss, data[i], '|');

            bool match = (method == 1) ? (data[0] == target) : (data[1] == target);

            if (match) {
                found = true;
                cout << "Editing user " << data[1] << "...\n";
                cout << "New Age: "; cin >> data[3];
                cout << "New Weight: "; cin >> data[4];
                cout << "New Height: "; cin >> data[5];
                cout << "New Goal: "; cin >> ws; getline(cin, data[6]);
            }

            tempFile << data[0] << '|' << data[1] << '|' << data[2] << '|'
                     << data[3] << '|' << data[4] << '|' << data[5] << '|' << data[6] << '\n';
        }

        inFile.close(); tempFile.close();
        remove("customers.txt");
        rename("temp.txt", "customers.txt");

        if (found) cout << "User updated successfully.\n";
        else cout << "User not found.\n";
    }

    void simulateHeartbeat() {
        int age; double weight;
        cout << "Enter Age: "; cin >> age;
        cout << "Enter Weight (kg): "; cin >> weight;
        int bpm = 70 + (age % 5) + ((int)weight / 10);
        cout << "Simulated BPM: " << bpm << " bpm\n";
    }
};

// ---------- Main Function ----------
int main() {
    Admin admin;
    int choice;

    while (true) {
        cout << "\n==== FITNESS TRACKER ====\n";
        cout << "1. Admin Login\n";
        cout << "2. User Login\n";
        cout << "3. Register New User\n";
        cout << "4. Exit\n";
        cout << "Enter Choice: ";
        cin >> choice;

        if (choice == 1) {
            if (admin.login()) admin.menu();
            else cout << "Login Failed.\n";
        }
        else if (choice == 2) {
            string id, pass;
            cout << "Enter ID: "; cin >> id;
            cout << "Enter Password: "; cin >> pass;

            Person* p = new Customer();
            if (((Customer*)p)->login(id, pass)) {
                p->displayInfo();
                ((Customer*)p)->viewUserPanel();
            } else {
                cout << "Invalid credentials.\n";
            }
            delete p;
        }
        else if (choice == 3) {
            Customer c;
            c.registerUser();
        }
        else if (choice == 4) {
            cout << "Exiting Program.\n";
            break;
        }
        else {
            cout << "Invalid choice.\n";
        }
    }
    return 0;
}
