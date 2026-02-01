#include <iostream>
#include <string>
#include <vector>
#include <fstream>
using namespace std;

vector<string> tasks;

void addTask(const string& task) {
    if (task == "0") {
        cout << "Addition cancelled.\n";
        return;
    }
    tasks.push_back(task);
}
void removeTask(int index) {
    if (index > 0 && index <= tasks.size()) {
        tasks.erase(tasks.begin() + index - 1);
    } else if (index == 0) {
        cout << "Removal cancelled.\n";
    } else {
        cout << "Invalid task number!" << endl;
    }
}
void editTask(vector<string>& task) {
    if (task.empty()) {
        cout << "No tasks to edit!" << endl;
        return;
    }
    int index;
    cout << "Press 0 to Cancel|Enter the task number to edit: ";
    cin >> index;
    cin.ignore();
    if(index > task.size()) {
        cout << "Invalid task number!" << endl;
        return;
    } else if (index == 0) {
        cout << "Edit cancelled.\n";
        return;
    } else {
        string newTask;
        cout << "Enter the new task: ";
        getline(cin, newTask);
        task[index - 1] = newTask;
    }
}
void saveTasks(const vector<string>& tasks) {
    ofstream outFile("/Users/aayush/Desktop/todolist/todo_list.txt");
    if (outFile.is_open()) {
        for (const string& item : tasks) {
            outFile << item << '\n';
        }
        outFile.close();
    }
}
void loadTasks(vector<string>& tasks) {
    ifstream inFile("/Users/aayush/Desktop/todolist/todo_list.txt");
    string line;
    tasks.clear();
    while (getline(inFile, line)) {
        tasks.push_back(line);
    }
    inFile.close();
}
void clearTasks(vector<string>& tasks) {
    cout << "Are you sure you want to clear all tasks? (y/n): ";
    char confirm;
    cin >> confirm;
    if (confirm != 'y' && confirm != 'Y') {
        saveTasks(tasks);
        cout << "Clear operation cancelled." << endl;
        return;
    }
    tasks.clear();
}
void displayTasks() {
    loadTasks(tasks);
    cout << "To Do:" << endl;
    if (tasks.empty()) {
        cout << "Nothing :)" << endl;
    } else {
        for (size_t i = 0; i < tasks.size(); ++i) {
        cout << i + 1 << ". " << tasks[i] << endl; 
        }
    }
}
int main() {
    int choice;
    string task;
    do {
        cout << "---------------------------------------------" << endl;
        displayTasks();
        cout << "\nAdd task? Type 1" << endl;
        cout << "Remove task? Type 2" << endl;
        cout << "Edit task? Type 3" << endl;
        cout << "Clear tasks? Type 4" << endl;
        cout << "Exit? Type 5" << endl;
        cout << "---------------------------------------------" << endl;
        cin >> choice;
        if (cin.fail()) {
            cin.clear(); // Clear error flag
            cin.ignore(numeric_limits<streamsize>::max(), '\n'); // Discard bad input
            cout << "Invalid input. Please try again." << endl;
            continue;
        }
        cin.ignore(); // Ignore the newline character left in the input buffer
        switch (choice) {
            case 1:
                cout << "Type 0 to Cancel|Enter task: ";
                getline(cin, task);
                addTask(task);
                saveTasks(tasks);
                break;
            case 2:
                cout << "Press 0 to Cancel|Enter task number to remove: ";
                int index;
                cin >> index;
                removeTask(index);
                saveTasks(tasks);
                break;
            case 3:
                editTask(tasks);
                saveTasks(tasks);
                break;
            case 4:
                clearTasks(tasks);
                saveTasks(tasks);
                cout << "All tasks cleared." << endl;
                break;
            case 5:
                cout << "Bye Bye!" << endl;
                break;
            default:
                cout << "Invalid input. Please try again." << endl;
        }
    } while (choice != 5);
    
    return 0;
}