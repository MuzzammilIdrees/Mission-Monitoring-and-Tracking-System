#include <iostream>
#include <map>
#include <string>
#include <vector>
#include <algorithm> 
#include <fstream>   
#include <stdlib.h>
#include <conio.h> 
#include <ctime>    
using namespace std;

struct Date
{
    int day;
    int month;
    int year;
};

class Interface
{
protected:
    string password;
    string username;
    map<string, string> credentials; 
    string choice;
    string name;
    string newpassword;
    string confirmpassword;

public:
    
    void readCredentialsFromFile(const string &filename)
    {
        ifstream file(filename);
        if (file.is_open())
        {
            string line;
            while (getline(file, line))
            {
                size_t pos = line.find(":");
                if (pos != string::npos)
                {
                    string user = line.substr(0, pos);
                    string pass = line.substr(pos + 1);
                    credentials[user] = pass;
                }
            }
            file.close();
        }
    }

    
    void writeCredentialsToFile(const string &filename)
    {
        ofstream file(filename);
        if (file.is_open())
        {
            for (const auto &cred : credentials)
            {
                file << cred.first << ":" << cred.second << "\n";
            }
            file.close();
        }
    }

    void inputsr()
    {
        cout << "\n\t\t\t\t\t\t      MAQSAD" << endl;
        cout << "\t\t\t\t\tLogin\t\tor\t\tRegister" << endl;
        getline(cin, choice);
        system("cls");
        if (choice == "login" || choice == "Login")
        {
            inputsl();
        }
        else if (choice == "register" || choice == "Register")
        {
            regis();
        }
        else
        {
            cout << "Invalid choice. Please try again." << endl;
            inputsr();
        }
    }

    void regis()
    {
        system("cls");
        cout << "\t\t\t\t\t\tMAQSAD REGISTRATION PAGE" << endl;
        cout << endl
             << endl
             << endl;
        cout << "\t\t\t\t\t\tName" << endl;
        cout << "\t\t\t\t\t\t";
        getline(cin, username);
        cout << endl
             << endl
             << endl;
        cout << "\t\t\t\t\t\t New Password" << endl;
        cout << "\t\t\t\t\t\t";
        getline(cin, newpassword);
        cout << endl
             << endl
             << endl;
        cout << "\t\t\t\t\t\t Confirm Password" << endl;
        cout << "\t\t\t\t\t\t";
        getline(cin, confirmpassword);

        if (newpassword == confirmpassword)
        {
            cout << endl
                 << "Passwords match. Registration successful!" << endl;
            credentials[username] = newpassword;
            inputsl(); 
        }
        else
        {
            cout << endl
                 << "Passwords do not match. Please try again." << endl;
            regis(); 
        }

        cout << endl;
    }

    void inputsl()
    {
        system("cls");
        cout << "\t\t\t\t\t\tMAQSAD LOGIN PAGE" << endl;
        cout << endl
             << endl
             << endl
             << endl;
        cout << "\t\t\t\t\t\tUsername" << endl;
        cout << "\t\t\t\t\t\t";
        getline(cin, username);
        cout << endl
             << endl
             << endl;
        cout << "\t\t\t\t\t\tPassword" << endl;
        cout << "\t\t\t\t\t\t";
        maskPasswordInput();
        cout << endl;

        
        if (credentials.find(username) != credentials.end() && credentials[username] == password)
        {
            cout << "Login successful!" << endl;
        }
        else
        {
            system("cls");
            cout << "Invalid username or password Reenter!" << endl;
            cout << "Press '1' to go back to Registration or any other key to continue: ";
            char backOption;
            cin >> backOption;
            cin.ignore(); 
            if (backOption == '1')
            {
                regis(); 
            }
            else
            {
                inputsl();
            }
        }
        system("cls");
    }

    Interface(const string &filename)
    {

        readCredentialsFromFile(filename);
        inputsr();
    }


    Interface() {}

    ~Interface()
    {

        writeCredentialsToFile("credentials.txt");
    }

    
    void maskPasswordInput()
    {
        char ch;
        password.clear(); 
        while ((ch = _getch()) != '\r') 
        {
            if (ch == '\b') 
            {
                if (!password.empty())
                {
                    cout << "\b \b";                                                               
                    password = password.substr(0, password.length() - 1); 
                }
            }
            else
            {
                cout << '*';       
                password += ch; 
            }
        }
    }
};

class Goal
{
private:
    string name;
    double targetAmount;
    double currentAmount;
    Date startDate;
    Date endDate;
    string reason;
    vector<pair<string, double>> miniGoals;
    vector<double> dailyProgress; 
    double dailyGoal;             

public:
    Goal() {}

    Goal(string n, double target, double start, Date sDate, Date eDate, double daily)
        : name(n), targetAmount(target), currentAmount(start),
          startDate(sDate), endDate(eDate), dailyGoal(daily) {}

    
    string getName() const { return name; }
    double getTargetAmount() const { return targetAmount; }
    double getCurrentAmount() const { return currentAmount; }
    Date getStartDate() const { return startDate; }
    Date getEndDate() const { return endDate; }
    string getReason() const { return reason; }
    bool hasReasonSet() const { return !reason.empty(); }

    
    void updateProgress(double amount)
    {
        currentAmount += amount;
        dailyProgress.push_back(amount); 
    }

    
    void setReason(const string &r)
    {
        reason = r;
    }

    
    void addMiniGoal(const string &description, double targetAmount)
    {
        miniGoals.push_back(make_pair(description, targetAmount));
    }

    
    void displayMiniGoals() const
    {
        if (miniGoals.empty())
        {
            cout << "No mini goals set for this goal.\n";
            return;
        }
        cout << "Mini Goals:\n";
        for (const auto &goal : miniGoals)
        {
            cout << "Description: " << goal.first << ", Target: $" << goal.second << endl;
        }
    }

    
    void displayDailyProgress() const
    {
        cout << "Daily Progress:\n";
        if (dailyProgress.empty())
        {
            cout << "No progress recorded yet.\n";
            return;
        }
        int day = 1;
        for (const auto &progress : dailyProgress)
        {
            cout << "Day " << day++ << ": $" << progress << endl;
        }
    }


    double percentageCompletion() const
    {
        return (currentAmount / targetAmount) * 100;
    }


    bool isDailyGoalMet() const
    {
        if (dailyProgress.empty())
            return false;

        double totalDailyProgress = 0.0;
        for (const auto &progress : dailyProgress)
        {
            totalDailyProgress += progress;
        }

        return totalDailyProgress >= dailyGoal;
    }


    void writeToStream(ofstream &file) const
    {
        file << name << "\n";
        file << targetAmount << "\n";
        file << currentAmount << "\n";
        file << startDate.day << " " << startDate.month << " " << startDate.year << "\n";
        file << endDate.day << " " << endDate.month << " " << endDate.year << "\n";
        file << reason << "\n";
        file << miniGoals.size() << "\n";
        for (const auto &goal : miniGoals)
        {
            file << goal.first << " " << goal.second << "\n";
        }
        file << dailyProgress.size() << "\n";
        for (const auto &progress : dailyProgress)
        {
            file << progress << "\n";
        }
        file << dailyGoal << "\n";
    }

    
    void readFromStream(ifstream &file)
    {
        getline(file, name);
        file >> targetAmount;
        file >> currentAmount;
        file >> startDate.day >> startDate.month >> startDate.year;
        file >> endDate.day >> endDate.month >> endDate.year;
        file.ignore(); 
        getline(file, reason);
        int numMiniGoals;
        file >> numMiniGoals;
        file.ignore();
        for (int i = 0; i < numMiniGoals; ++i)
        {
            string description;
            double target;
            file >> description >> target;
            miniGoals.push_back(make_pair(description, target));
        }
        int numDailyProgress;
        file >> numDailyProgress;
        file.ignore(); 
        for (int i = 0; i < numDailyProgress; ++i)
        {
            double progress;
            file >> progress;
            dailyProgress.push_back(progress);
        }
        file >> dailyGoal;
    }
};

class GoalTracker
{
private:
    vector<Goal> goals;
    vector<Goal> completedGoals; 
    vector<vector<int>> pointsMatrix; 

public:
    
    void addGoal(const string &name, double targetAmount, double startingAmount, Date startDate, Date endDate, double dailyGoal)
    {
        goals.emplace_back(name, targetAmount, startingAmount, startDate, endDate, dailyGoal);
        
        pointsMatrix.push_back(vector<int>());
        cout << "Goal added successfully!\n";
    }

    
    void displayGoals() const
    {
        if (goals.empty())
        {
            cout << "No goals added yet.\n";
            return;
        }
        cout << "Goals:\n";
        for (const auto &goal : goals)
        {
            cout << "Name: " << goal.getName() << ", Target: $" << goal.getTargetAmount()
                 << ", Current: $" << goal.getCurrentAmount()<< ", Time Remaining: " << daysRemaining(goal.getEndDate()) << ", Percentage Completion: " << goal.percentageCompletion() << "%" << endl;
            if (goal.hasReasonSet())
            {
                cout << "Reason: " << goal.getReason() << endl;
            }
            goal.displayMiniGoals();
            goal.displayDailyProgress(); 
        }
    }

    
    void updateGoalProgress(const string &goalName, double amount)
    {
        for (auto &goal : goals)
        {
            if (goal.getName() == goalName)
            {
                goal.updateProgress(amount);
                cout << "Progress updated for goal '" << goal.getName() << "'.\n";
                if (goal.getCurrentAmount() >= goal.getTargetAmount())
                {
                    completedGoals.push_back(goal); 
                    
                    goals.erase(std::remove_if(goals.begin(), goals.end(), [&](const Goal &g) { return g.getName() == goalName; }), goals.end());
                    
                    pointsMatrix.erase(pointsMatrix.begin() + (&goal - &goals[0]));
                    cout << "Goal '" << goal.getName() << "' completed!\n";
                }
                else
                {
                    if (goal.isDailyGoalMet())
                    {

                        pointsMatrix[&goal - &goals[0]].push_back(1);
                        cout << "Daily goal for goal '" << goal.getName() << "' met!\n";
                    }
                }
                return;
            }
        }
        cout << "Goal not found.\n";
        system("cls");
    }


    void displayCompletedGoals() const
    {
        if (completedGoals.empty())
        {
            cout << "No goals completed yet.\n";
            return;
        }
        cout << "Completed Goals:\n";
        for (const auto &goal : completedGoals)
        {
            cout << "Name: " << goal.getName() << ", Target: $" << goal.getTargetAmount()
                 << ", Current: $" << goal.getCurrentAmount() << endl;
        }
    }


    void addMiniGoal(const string &goalName, const string &description, double targetAmount)
    {
        for (auto &goal : goals)
        {
            if (goal.getName() == goalName)
            {
                goal.addMiniGoal(description, targetAmount);

                pointsMatrix[&goal - &goals[0]].push_back(1);
                cout << "Mini goal added for goal '" << goalName << "'.\n";
                return;
            }
        }
        cout << "Goal not found.\n";
    }


    void addReason(const string &goalName, const string &reason)
    {
        for (auto &goal : goals)
        {
            if (goal.getName() == goalName)
            {
                goal.setReason(reason);
                cout << "Reason added for goal '" << goalName << "'.\n";
                return;
            }
        }
        cout << "Goal not found.\n";
    }


    int daysRemaining(const Date &endDate) const
    {
        time_t now = time(nullptr);
        tm *timeinfo = localtime(&now);
        int currentYear = timeinfo->tm_year + 1900;
        int currentMonth = timeinfo->tm_mon + 1;
        int currentDay = timeinfo->tm_mday;

        int remainingDays = 0;

        if (endDate.year > currentYear || (endDate.year == currentYear && endDate.month > currentMonth) ||
            (endDate.year == currentYear && endDate.month == currentMonth && endDate.day > currentDay))
        {
            remainingDays = (endDate.year - currentYear) * 365;
            remainingDays += (endDate.month - currentMonth) * 30;
            remainingDays += endDate.day - currentDay;
        }

        return remainingDays;
    }

    void displayPointsMatrix() const
    {
        cout << "Points Matrix:\n";
        for (size_t i = 0; i < pointsMatrix.size(); ++i)
        {
            cout << "Goal " << i + 1 << ": ";
            for (size_t j = 0; j < pointsMatrix[i].size(); ++j)
            {
                cout << pointsMatrix[i][j] << " ";
            }
            cout << endl;
        }
    }


    int totalGoals() const
    {
        return goals.size();
    }

    
    int totalCompletedGoals() const
    {
        return completedGoals.size();
    }

    
    void writeGoalsToFile(const string &filename) const
    {
        ofstream file(filename);
        if (file.is_open())
        {
            for (const auto &goal : goals)
            {
                goal.writeToStream(file);
                file << "\n"; 
            }
            file.close();
        }
        else
        {
            cerr << "Unable to open file: " << filename << endl;
        }
    }


    void readGoalsFromFile(const string &filename)
    {
        ifstream file(filename);
        if (file.is_open())
        {
            while (!file.eof())
            {
                Goal goal;
                goal.readFromStream(file);
                if (!file.eof())
                {
                    goals.push_back(goal);
                    pointsMatrix.push_back(vector<int>());
                }
            }
            file.close();
        }
        else
        {
            cerr << "Unable to open file: " << filename << endl;
        }
    }
};

class Interface2 : public Interface
{
public:
    GoalTracker goalTracker;

    Interface2(const string &filename) : Interface(filename)
    {
        string goalFilename = "goals_" + username + ".txt";
        goalTracker.readGoalsFromFile(goalFilename);
    }


    void displayGoalOptions()
    {
        cout << "\t\t\t\t\t\t    MAQSAD\n";
        cout << "\t\t\t\t\tPlease choose from the following goals: \n";
        cout << "\t\t\t\t\t\t1. Create a Goal\n\t\t\t\t\t\t2. Current Goals\n\t\t\t\t\t\t3. Goal History\n\t\t\t\t\t\t4. Points Matrix\n\t\t\t\t\t\t5. About Section" << endl;
    }


    void handleGoalOptions()
    {
        int option;
        do
        {
            displayGoalOptions();
            cout << "Enter your choice: ";
            cin >> option;
            cin.ignore(); 
            switch (option)
            {
            case 1:
                system("cls");
                createGoal();
                system("cls");
                break;
            case 2:
                system("cls");
                displayCurrentGoals();
                break;
            case 3:
                system("cls");
                displayGoalHistory();
                break;
            case 4:
                system("cls");
                goalTracker.displayPointsMatrix();
                break;
            case 5:
                system("cls");
                cout << "\t\t\t\t\tABOUT SECTION" << endl;
                cout << endl
                     << endl;
                cout << "\t\t\t\t\tABOUT THE APPLICATION" << endl;
                cout << "\t\t\t\t\tThis is a goal tracker application developed by MAQSAD. The application enables users to set financial goals and track their progress towards achieving them." << endl;
                cout << "\t\t\t\t\tUSING THE APPLICATION" << endl;
                cout << "\t\t\t\t\t1. To create a goal, select the 'Create a Goal' option from the main menu and follow the prompts." << endl;
                cout << "\t\t\t\t\t2. To view current goals, select the 'Current Goals' option from the main menu." << endl;
                cout << "\t\t\t\t\t3. To view goal history, select the 'Goal History' option from the main menu." << endl;
                cout << "\t\t\t\t\t4. To view the points matrix, select the 'Points Matrix' option from the main menu." << endl;
                cout << "\t\t\t\t\t5. To exit the application, select the 'Exit' option from the main menu." << endl;
                cout << "\t\t\t\t\tABOUT MAQSAD" << endl;
                cout << "\t\t\t\t\tMAQSAD is a software development company specializing in creating innovative solutions for personal and professional use." << endl;
                cout << "\t\t\t\t\tFor more information, visit our website: www.maqsad.com" << endl;
                break;
            default:
                cout << "Invalid choice. Please try again." << endl;
            }
        } while (option != 5);
    }

    
    void createGoal()
    {
        string name;
        double targetAmount, startingAmount, dailyGoal;
        Date startDate, endDate;
        string reason;

        cout << "\t\t\t\t\t\t    CREATE A GOAL" << endl;
        cout << "\t\t\t\t\tEnter the name of your goal: ";
        getline(cin, name);
        cout << "\t\t\t\t\tEnter the target amount: $";
        cin >> targetAmount;
        cout << "\t\t\t\t\tEnter the starting amount: $";
        cin >> startingAmount;
        cout << "\t\t\t\t\tEnter the daily goal: $";
        cin >> dailyGoal;
        cout << "\t\t\t\t\tEnter the start date (DD MM YYYY): ";
        cin >> startDate.day >> startDate.month >> startDate.year;
        cout << "\t\t\t\t\tEnter the end date (DD MM YYYY): ";
        cin >> endDate.day >> endDate.month >> endDate.year;
        cin.ignore(); 

        Goal newGoal(name, targetAmount, startingAmount, startDate, endDate, dailyGoal);
        cout << "\t\t\t\t\tDo you have any specific reason for this goal? (yes/no): ";
        string choice;
        getline(cin, choice);
        if (choice == "yes" || choice == "Yes")
        {
            cout << "\t\t\t\t\tEnter your reason: ";
            getline(cin, reason);
            newGoal.setReason(reason);
        }

        goalTracker.addGoal(name, targetAmount, startingAmount, startDate, endDate, dailyGoal);
        string goalFilename = "goals_" + username + ".txt";
        goalTracker.writeGoalsToFile(goalFilename);
    }


    void displayCurrentGoals()
    {
        goalTracker.displayGoals();
        trackDailyProgress();
    }

    
    void displayGoalHistory()
    {
        goalTracker.displayCompletedGoals();
    }

    
    void displayAboutSection()
    {
        cout << "This program allows users to create and track financial goals.\n";
        cout << "It provides options to create new goals, view current goals, view goal history,\n";
        cout << "view points matrix, and learn more about the program.\n";
    }

    
    void trackDailyProgress()
    {
        char choice;
        do
        {
            string goalName;
            double progress;
            cout << "\nDo you want to update progress for any goal? (y/n): ";
            cin >> choice;
            if (choice == 'y' || choice == 'Y')
            {
                cin.ignore(); 
                cout << "Enter goal name: ";
                getline(cin, goalName);
                cout << "Enter progress for today: $";
                cin >> progress;
                goalTracker.updateGoalProgress(goalName, progress);
            }
        } while (choice == 'y' || choice == 'Y');
    }
};

class Interface3
{
protected:
    string name;
    int age;
    char gender;
    GoalTracker financialGoals[10]; 

public:
    Interface3()
    {
        name = "unknown";
        age = 0;
        gender = '\0';
    }
    Interface3(string n, int a, char g) : name(n), age(a), gender(g) {}

    
    void addFinancialGoal(int index, const string &goalName, double targetAmount, double startingAmount, Date startDate, Date endDate, double dailyGoal)
    {
        financialGoals[index].addGoal(goalName, targetAmount, startingAmount, startDate, endDate, dailyGoal);
    }


    void displayFinancialGoals() const
    {
        cout << "Financial Goals:\n";
        for (int i = 0; i < 10; ++i)
        {
            if (financialGoals[i].totalGoals() > 0)
            {
                cout << "Goals for " << name << ":\n";
                financialGoals[i].displayGoals();
            }
        }
    }


    void displayTotalCompletedGoals() const
    {
        int totalCompletedGoals = 0;
        for (int i = 0; i < 10; ++i)
        {
            totalCompletedGoals += financialGoals[i].totalCompletedGoals();
        }
        cout << "Total completed goals for " << name << ": " << totalCompletedGoals << endl;
    }


    void displayAboutSection() const
    {
        cout << "This program allows users to set and track their financial goals.\n";
        cout << "It provides a user-friendly interface to add, monitor, and complete financial objectives.\n";
    }
};

int main()
{
    Interface2 interface("credentials.txt");
    interface.handleGoalOptions();
    return 0;
}
