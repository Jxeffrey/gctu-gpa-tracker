#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <iomanip>

using namespace std;

struct Course
{
    string code;
    string title;
    int credits;
    double score;
    string letterGrade;
    double gradePoint;
};

//Map numeric score to GCTU grade & grade point
void evaluateGrade(Course &c)
{
    if(c.score >=80)
    {c.letterGrade="A"; c.gradePoint=4.0;}
    else if(c.score >=75)
    {c.letterGrade="B+"; c.gradePoint=3.5;}
    else if(c.score >=70)
    {c.letterGrade="B"; c.gradePoint=3.0;}
    else if(c.score >=65)
    {c.letterGrade="C+"; c.gradePoint=2.5;}
    else if(c.score >=60)
    {c.letterGrade="C"; c.gradePoint=2.0;}
    else if(c.score >=55)
    {c.letterGrade="D+"; c.gradePoint=1.5;}
    else if(c.score >=50)
    {c.letterGrade="D"; c.gradePoint=1.0;}
    else
    {c.letterGrade="F"; c.gradePoint=0.0;}
}

//Export formatted transcript and append record to CSV
void saveTranscriptFiles(const string &studentName, const string &studentID, const string &semester, const vector<Course> &courses, int totalCredits, double gpa)
{
    //Write formatted readable transcript
    ofstream txtFile("transcript.txt");
    if(txtFile.is_open())
    {
        txtFile <<"========================================\n";
        txtFile <<"GCTU OFFICIAL SEMESTER TRANSCRIPT -"<<semester<<"\n";
    }

txtFile <<"Student: "<<studentName <<"("<<studentID<<")\n";
txtFile <<"----------------------------------------\n";
txtFile <<left<<setw(10)<<"CODE"<<setw(22)<<"Title"
        <<setw(8)<<"Credits"<<setw(8)<<"Score"<<"Grade\n";

for (const auto &c : courses)
{
    txtFile <<left<<setw(10)<<c.code
            <<setw(22)<<c.title.substr(0,20)
            <<setw(8)<<c.credits
            <<setw(8)<<fixed<<setprecision(1)<<c.score
            <<c.letterGrade<<"\n";
}

    txtFile << "----------------------------------------------------\n";
    txtFile << "Total Credits: " << totalCredits
            << " | Semester GPA: " << fixed << setprecision(2) << gpa << "\n";
    txtFile << "====================================================\n";
    txtFile.close();

    cout << "\n[Saved] Formatted transcript exported to transcript.txt\n";


// 2. Append course records to grades_history.csv
    ifstream checkFile("grades_history.csv");
    bool isEmpty = (checkFile.peek() == ifstream::traits_type::eof());
    checkFile.close();

    ofstream csvFile("grades_history.csv", ios::app);
    if (csvFile.is_open()) {
        if (isEmpty) {
            csvFile << "StudentID,StudentName,Semester,CourseCode,CourseTitle,Credits,Score,Grade,GradePoint\n";
        }
        for (const auto &c : courses) {
            csvFile << studentID << ","
                    << studentName << ","
                    << semester << ","
                    << c.code << ","
                    << c.title << ","
                    << c.credits << ","
                    << fixed << setprecision(1) << c.score << ","
                    << c.letterGrade << ","
                    << fixed << setprecision(2) << c.gradePoint << "\n";
        }
        csvFile.close();
        cout << "[Saved] Records appended to grades_history.csv\n";
    }
}

int main() {
    string studentName, studentID, semester;
    int numCourses;

    cout << "=== GCTU GPA & Transcript Tracker (v2.0) ===\n";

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
    cout << left
         << setw(10) << "Code"
         << setw(8) << "Credits"
         << setw(8) << "Score"
         << setw(8) << "Grade"
         << "Points\n";

    for (const auto &c : courses) {
        cout << left
             << setw(10) << c.code
             << setw(8) << c.credits
             << setw(8) << fixed << setprecision(1) << c.score
             << setw(8) << c.letterGrade
             << fixed << setprecision(2) << c.gradePoint << "\n";
    }

    cout << "--------------------------------------------\n";
    cout << "Total Credits: " << totalCredits
         << " | Semester GPA: " << fixed << setprecision(2) << gpa << "\n";
    cout << "============================================\n";

    // Export results to local files
    saveTranscriptFiles(studentName, studentID, semester, courses, totalCredits, gpa);

    return 0;
}
