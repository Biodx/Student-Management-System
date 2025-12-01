#include <iostream>
#include <string>
#include <vector>

using namespace std;

// Student management system class
class Student {
    public:
        string name;
        int age;
        string gender;
        int rollNumber;

		// Create student info
        void create(vector<Student>& students) {
            Student s;

            cout << endl << "Enter the student name: " << endl;
            cin >> s.name;

            cout << "Enter the student age: " << endl;
            cin >> s.age;

            cout << "Enter the student gender: " << endl;
            cin >> s.gender;

            cout << "Enter the student roll number: " << endl;
            cin >> s.rollNumber;

            students.push_back(s);
            cout << "Student Created" << endl;
        }

		// View all student info
        void view(const vector<Student>& students) {

            for (const auto& s: students) {
                s.displayStudentInfo();
            }
        }

		// Displays student info
        void displayStudentInfo() const {
            cout << endl << "Name: " << name << endl << "Age: " << age << endl << "Gender: " << gender << endl << "Roll Number: "
            << rollNumber << endl << endl;
        }

		// Searches through student index for correct roll number
        int indexRoll(const vector<Student>& students, const int& roll) {
            for (size_t i = 0; i < students.size(); ++i) {
                if (students[i].rollNumber == roll) {
                    return static_cast<int>(i);
                }
            }
            return -1;
        }

		// Updates student info
        void update(vector<Student>& students) {
            int roll;
            cout << endl << "Enter the roll number of the student to update: ";
            cin >> roll;

            int index = indexRoll(students, roll);
            if (index == -1) {
                cout << "Student not found" << endl;
                return;
            }

            cout << "Enter new name: ";
            cin >> students[index].name;
            cout << "Enter new age: ";
            cin >> students[index].age;
            cout << "Enter new gender: ";
            cin >> students[index].gender;

            cout << "Student information updated successfully!" << endl;
        }

		// Deletes student info
        void deleteStudent(vector<Student>& students) {
            int roll;
            cout << endl << "Enter the roll number of the student to delete: ";
            cin >> roll;

            int index = indexRoll(students, roll);
            if (index == -1) {
                cout << "Student not found" << endl;
                return;
            }

            students.erase(students.begin() + index);
            cout << "Student deleted successfully" << endl;
        }

		// Searches for a specific student via either roll or name
        void searchStudent(vector<Student>& students) {
            int option;
            bool found = false;

            cout << endl << "1: Search by roll number" << endl << "2: Search by name" << endl << endl;
            cin >> option;

            if (option == 1) {
                int roll;
                cout << "Enter roll number: ";
                cin >> roll;

                for (const auto& s : students) {
                    if (s.rollNumber == roll) {
                        s.displayStudentInfo();
                        found = true;
                        break;
                    }
                }
            }

            else if (option == 2) {
                string searchName;
                cout << "Enter name: ";
                cin >> searchName;

                for (const auto& s : students) {
                    if (s.name == searchName) {
                        s.displayStudentInfo();
                        found = true;
                    }
               }
            }
            else {
                cout << endl << "Invalid option it is either 1 or 2" << endl;
                return;
            }

            if (!found) {
                cout << "No student found with that name or roll number" << endl;
            }
        }
};

// Tests all functions
void runTests() {
    vector<Student> students;
    Student s;

    cout << "Running Test Cases" << endl;

    // Test 1: Create students
    cout << "Test 1: Creating students" << endl;
    Student test1 = {"Alice", 20, "Female", 1};
    Student test2 = {"Bob", 21, "Male", 2};
    Student test3 = {"Charlie", 22, "Male", 3};
    students.push_back(test1);
    students.push_back(test2);
    students.push_back(test3);
    cout << "Added 3 students" << endl;

    // Test 2: View students
    cout << "Test 2: Viewing all students" << endl;
    s.view(students);

    // Test 3: Search by roll number
    cout << "Test 3: Searching for roll number 2" << endl;
    int index = s.indexRoll(students, 2);
    if (index != -1) {
        students[index].displayStudentInfo();
    }

    else {
        cout << "Student not found" << endl;
    }

    // Test 4: Update a student
    cout << "Test 4: Updating student with roll number 1" << endl;
    index = s.indexRoll(students, 1);
    if (index != -1) {
        students[index].name = "Alice Updated";
        students[index].age = 25;
        students[index].gender = "Female";
        cout << "Update successful" << endl;
    }

    else {
        cout << "Student not found" << endl;
    }

    // Test 5: Delete a student
    cout << "Test 5: Deleting student with roll number 3" << endl;
    index = s.indexRoll(students, 3);

    if (index != -1) {
        students.erase(students.begin() + index);
        cout << "Deletion successful" << endl;
    }

    else {
        cout << "Student not found " << endl;
    }

    // Final view
    cout << "Final list of students after tests: " << endl;
    s.view(students);

    cout << "End of tests" << endl;
}

// Main driver for the program
int main() {
    int x = 0;
    int option;
    vector<Student> students;

    Student s;

    while (x != 1) {

        cout << endl << "1: Create a new student" << endl << "2: View student information" << endl << "3: Update student information" << endl
        << "4: Delete student information" << endl << "5: Search for a student" << endl << "6: Exit the program" << endl << endl;

        cin >> option;

		// Options for user to use specific function
        switch (option) {
            case 1:
                s.create(students);
            break;

            case 2:
                s.view(students);
            break;

            case 3:
                s.update(students);
            break;

            case 4:
                s.deleteStudent(students);
            break;

            case 5:
                s.searchStudent(students);
            break;

            case 6:
                x = 1;
            break;

			// Case 888 verifies that program works by testing all functions
            case 888:
                runTests();
            break;

            default:
                cout << "That is not an option. Type an option 1-6 to do an action." << endl;
            break;
        }
    }

    return 0;
}