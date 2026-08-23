// ProjectTwo.cpp
// CS 300 Project Two - ABCU Advising Assistance Program

#include <algorithm>
#include <cctype>
#include <fstream>
#include <iostream>
#include <map>
#include <sstream>
#include <string>
#include <vector>

using namespace std;

// Stores one course and the course numbers of its prerequisites.
struct Course {
    string courseNumber;
    string courseTitle;
    vector<string> prerequisites;
};

// Remove whitespace from the beginning and end of a string.
string trim(const string& text) {
    size_t first = text.find_first_not_of(" \t\r\n");
    if (first == string::npos) {
        return "";
    }

    size_t last = text.find_last_not_of(" \t\r\n");
    return text.substr(first, last - first + 1);
}

// Convert course numbers to uppercase so searches are not case-sensitive.
string toUpper(string text) {
    transform(text.begin(), text.end(), text.begin(),
              [](unsigned char character) { return static_cast<char>(toupper(character)); });
    return text;
}

// Split one comma-separated line into individual fields.
vector<string> splitLine(const string& line) {
    vector<string> fields;
    string field;
    stringstream lineStream(line);

    while (getline(lineStream, field, ',')) {
        fields.push_back(trim(field));
    }

    return fields;
}

// Load and validate all courses from a CSV file.
bool loadCourses(const string& fileName, map<string, Course>& courses) {
    ifstream inputFile(fileName);
    if (!inputFile.is_open()) {
        cout << "Error: Could not open " << fileName << "." << endl;
        return false;
    }

    map<string, Course> loadedCourses;
    string line;
    int lineNumber = 0;

    while (getline(inputFile, line)) {
        ++lineNumber;
        if (trim(line).empty()) {
            continue;
        }

        vector<string> fields = splitLine(line);
        if (fields.size() < 2 || fields[0].empty() || fields[1].empty()) {
            cout << "Error: Invalid course data on line " << lineNumber << "." << endl;
            return false;
        }

        Course course;
        course.courseNumber = toUpper(fields[0]);
        course.courseTitle = fields[1];

        for (size_t i = 2; i < fields.size(); ++i) {
            if (!fields[i].empty()) {
                course.prerequisites.push_back(toUpper(fields[i]));
            }
        }

        if (loadedCourses.count(course.courseNumber) > 0) {
            cout << "Error: Duplicate course " << course.courseNumber
                 << " on line " << lineNumber << "." << endl;
            return false;
        }

        loadedCourses[course.courseNumber] = course;
    }

    if (loadedCourses.empty()) {
        cout << "Error: The file does not contain any course data." << endl;
        return false;
    }

    // Every prerequisite should refer to another course in the file.
    for (const auto& entry : loadedCourses) {
        for (const string& prerequisite : entry.second.prerequisites) {
            if (loadedCourses.count(prerequisite) == 0) {
                cout << "Error: " << entry.first << " has unknown prerequisite "
                     << prerequisite << "." << endl;
                return false;
            }
        }
    }

    courses = loadedCourses;
    cout << courses.size() << " courses loaded successfully." << endl;
    return true;
}

// A map keeps its keys in alphanumeric order, so iteration prints a sorted list.
void printCourseList(const map<string, Course>& courses) {
    cout << endl << "Here is a sample schedule:" << endl << endl;

    for (const auto& entry : courses) {
        cout << entry.second.courseNumber << ", "
             << entry.second.courseTitle << endl;
    }
}

// Find one course and display its title and prerequisite titles.
void printCourseInformation(const map<string, Course>& courses) {
    string courseNumber;
    cout << "What course do you want to know about? ";
    getline(cin, courseNumber);
    courseNumber = toUpper(trim(courseNumber));

    auto courseIterator = courses.find(courseNumber);
    if (courseIterator == courses.end()) {
        cout << "Course " << courseNumber << " was not found." << endl;
        return;
    }

    const Course& course = courseIterator->second;
    cout << course.courseNumber << ", " << course.courseTitle << endl;
    cout << "Prerequisites: ";

    if (course.prerequisites.empty()) {
        cout << "None";
    } else {
        for (size_t i = 0; i < course.prerequisites.size(); ++i) {
            const string& prerequisiteNumber = course.prerequisites[i];
            const Course& prerequisite = courses.at(prerequisiteNumber);

            if (i > 0) {
                cout << "; ";
            }
            cout << prerequisite.courseNumber << ", " << prerequisite.courseTitle;
        }
    }

    cout << endl;
}

// Display the required menu choices.
void displayMenu() {
    cout << endl;
    cout << "1. Load Data Structure." << endl;
    cout << "2. Print Course List." << endl;
    cout << "3. Print Course." << endl;
    cout << "9. Exit" << endl << endl;
    cout << "What would you like to do? ";
}

int main() {
    map<string, Course> courses;
    bool dataLoaded = false;
    string menuInput;

    cout << "Welcome to the course planner." << endl;

    while (true) {
        displayMenu();
        getline(cin, menuInput);

        int menuChoice;
        try {
            size_t charactersUsed = 0;
            menuChoice = stoi(trim(menuInput), &charactersUsed);
            if (charactersUsed != trim(menuInput).length()) {
                throw invalid_argument("extra characters");
            }
        } catch (...) {
            cout << menuInput << " is not a valid option." << endl;
            continue;
        }

        if (menuChoice == 1) {
            string fileName;
            cout << "What is the file name you would like to load? ";
            getline(cin, fileName);
            dataLoaded = loadCourses(trim(fileName), courses);
        } else if (menuChoice == 2) {
            if (!dataLoaded) {
                cout << "Please load the course data first using option 1." << endl;
            } else {
                printCourseList(courses);
            }
        } else if (menuChoice == 3) {
            if (!dataLoaded) {
                cout << "Please load the course data first using option 1." << endl;
            } else {
                printCourseInformation(courses);
            }
        } else if (menuChoice == 9) {
            cout << "Thank you for using the course planner!" << endl;
            break;
        } else {
            cout << menuChoice << " is not a valid option." << endl;
        }
    }

    return 0;
}
