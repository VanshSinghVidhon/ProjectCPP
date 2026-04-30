#include <iostream>
#include <limits>
using namespace std;

struct Task {
    string title;
    string deadline;
    int priority; // 1 = High, 2 = Medium, 3 = Low
    bool completed;
};

Task tasks[100];
int taskCount = 0;

// Function to add task
void addTask() {
    if (taskCount >= 100) {
        cout << "Task limit reached!\n";
        return;
    }

    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    cout << "\nEnter Task Title: ";
    getline(cin, tasks[taskCount].title);

    cout << "Enter Deadline (DD/MM/YYYY): ";
    getline(cin, tasks[taskCount].deadline);

    cout << "Enter Priority (1-High, 2-Medium, 3-Low): ";
    cin >> tasks[taskCount].priority;

    // Validate priority
    if (cin.fail() || tasks[taskCount].priority < 1 || tasks[taskCount].priority > 3) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid priority! Task not added.\n";
        return;
    }

    tasks[taskCount].completed = false;
    taskCount++;

    cout << "Task added successfully!\n";
}

// Function to display tasks
void viewTasks() {
    if (taskCount == 0) {
        cout << "\nNo tasks available.\n";
        return;
    }

    cout << "\n--- Task List ---\n";
    for (int i = 0; i < taskCount; i++) {
        cout << "\nTask ID: " << i;
        cout << "\nTitle: " << tasks[i].title;
        cout << "\nDeadline: " << tasks[i].deadline;

        cout << "\nPriority: ";
        if (tasks[i].priority == 1) cout << "High";
        else if (tasks[i].priority == 2) cout << "Medium";
        else cout << "Low";

        cout << "\nStatus: " << (tasks[i].completed ? "Completed" : "Pending");
        cout << "\n-------------------\n";
    }
}

// Function to mark task complete
void completeTask() {
    int id;
    cout << "\nEnter Task ID to mark complete: ";
    cin >> id;

    if (cin.fail()) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid input!\n";
        return;
    }

    if (id >= 0 && id < taskCount) {
        tasks[id].completed = true;
        cout << "Task marked as completed!\n";
    } else {
        cout << "Invalid Task ID!\n";
    }
}

// Function to delete task
void deleteTask() {
    int id;
    cout << "\nEnter Task ID to delete: ";
    cin >> id;

    if (cin.fail()) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid input!\n";
        return;
    }

    if (id >= 0 && id < taskCount) {
        for (int i = id; i < taskCount - 1; i++) {
            tasks[i] = tasks[i + 1];
        }
        taskCount--;
        cout << "Task deleted successfully!\n";
    } else {
        cout << "Invalid Task ID!\n";
    }
}

// Main menu
int main() {
    int choice = 0;

    do {
        cout << "\n===== TASK SCHEDULER =====\n";
        cout << "1. Add Task\n";
        cout << "2. View Tasks\n";
        cout << "3. Mark Task Completed\n";
        cout << "4. Delete Task\n";
        cout << "5. Exit\n";
        cout << "Enter your choice: ";

        cin >> choice;

        // Handle invalid input (MAIN FIX)
        if (cin.fail()) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid input! Please enter a number.\n";
            continue;
        }

        switch (choice) {
            case 1: addTask(); break;
            case 2: viewTasks(); break;
            case 3: completeTask(); break;
            case 4: deleteTask(); break;
            case 5: cout << "Exiting...\n"; break;
            default: cout << "Invalid choice!\n";
        }

    } while (choice != 5);

    return 0;
}