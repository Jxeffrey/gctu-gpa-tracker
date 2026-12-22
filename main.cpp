#include <iostream>
#include <string>
#include <vector>
#include <iomanip>

using namespace std;

struct Course {
string code;
string title;
int credits;
double score;
string letterGrade;
double gradePoint;
};

// Map numeric score to GCTU grade & grade point
void evaluateGrade(Course &c) {
if (c.score >= 80) {
c.letterGrade = "A";  c.gradePoint = 4.00;
} else if (c.score >= 75) {
c.letterGrade = "B+"; c.gradePoint = 3.50;
} else if (c.score >= 70) {
c.letterGrade = "B";  c.gradePoint = 3.00;
} else if (c.score >= 65) {
c.letterGrade = "C+"; c.gradePoint = 2.50;
} else if (c.score >= 60) {
c.letterGrade = "C";  c.gradePoint = 2.00;
} else if (c.score >= 55) {
c.letterGrade = "D+"; c.gradePoint = 1.50;
} else if (c.score >= 50) {
c.letterGrade = "D";  c.gradePoint = 1.00;
} else {
c.letterGrade = "F";  c.gradePoint = 0.00;
}
}

int main()
 {
string studentName, studentID, semester;
int numCourses;

cout << "=== GCTU GPA & Transcript Tracker (v1.0) ===\n";
cout << "Student Name: ";
getline(cin, studentName);
cout << "Student ID: ";
getline(cin, studentID);
cout << "Semester (e.g., Level 100 - Sem 1): ";
getline(cin, semester);

cout << "Number of courses: ";
cin >> numCourses;

vector<Course> courses(numCourses);
int totalCredits = 0;
double totalWeightedPoints = 0.0;

for (int i = 0; i < numCourses; i++) {
    cin.ignore();
    cout << "\nCourse " << (i + 1) << " Code (e.g., CS101): ";
    getline(cin, courses[i].code);
    cout << "Course Title: ";
    getline(cin, courses[i].title);
    cout << "Credit Hours: ";
    cin >> courses[i].credits;

    do {
        cout << "Score (0 - 100): ";
        cin >> courses[i].score;
        if (courses[i].score < 0 || courses[i].score > 100) {
            cout << "Invalid score. Enter a value between 0 and 100.\n";
        }
    } while (courses[i].score < 0 || courses[i].score > 100);

    evaluateGrade(courses[i]);
    totalCredits += courses[i].credits;
    totalWeightedPoints += (courses[i].gradePoint * courses[i].credits);
}

double gpa = (totalCredits > 0) ? (totalWeightedPoints / totalCredits) : 0.0;

cout << "\n============================================\n";
cout << "OFFICIAL SEMESTER SUMMARY - " << semester << "\n";
cout << "Student: " << studentName << " (" << studentID << ")\n";
cout << "--------------------------------------------\n";
cout << left << setw(10) << "Code" << setw(8) << "Credits"
     << setw(8) << "Score" << setw(8) << "Grade" << "Points\n";

for (const auto &c : courses) {
    cout << left << setw(10) << c.code
         << setw(8) << c.credits
         << setw(8) << fixed << setprecision(1) << c.score
         << setw(8) << c.letterGrade
         << fixed << setprecision(2) << c.gradePoint << "\n";
}

cout << "--------------------------------------------\n";
cout << "Total Credits: " << totalCredits
     << " | Semester GPA: " << fixed << setprecision(2) << gpa << "\n";
cout << "============================================\n";

return 0;
}