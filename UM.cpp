#include <iostream>
#include <vector>
#include <string>
#include <iomanip>
#include <limits>
using namespace std;

// ============================================================
// UNIVERSITY MANAGEMENT SYSTEM
// Attendance + Timetable + Result/Grade Management
// ============================================================

const double MIN_ATTENDANCE_PERCENTAGE = 75.0;

// ====================== ATTENDANCE ===========================

struct AttendanceRecord
{
    int studentId;
    int courseId;
    int attendedClasses;
    int totalClasses;
};

vector<AttendanceRecord> attendanceRecords;

double calculateAttendancePercentage(int attended, int total)
{
    if (total <= 0)
        return 0.0;

    return (attended * 100.0) / total;
}

bool isAttendanceSufficient(double percentage)
{
    return percentage >= MIN_ATTENDANCE_PERCENTAGE;
}

int findAttendanceRecord(int studentId, int courseId)
{
    for (int i = 0; i < attendanceRecords.size(); i++)
    {
        if (attendanceRecords[i].studentId == studentId &&
            attendanceRecords[i].courseId == courseId)
        {
            return i;
        }
    }

    return -1;
}

void recordAttendance()
{
    AttendanceRecord record;

    cout << "\n--- Record Attendance ---\n";

    cout << "Student ID: ";
    cin >> record.studentId;

    cout << "Course ID: ";
    cin >> record.courseId;

    cout << "Attended Classes: ";
    cin >> record.attendedClasses;

    cout << "Total Classes: ";
    cin >> record.totalClasses;

    if (record.attendedClasses < 0 ||
        record.totalClasses <= 0 ||
        record.attendedClasses > record.totalClasses)
    {
        cout << "Invalid attendance values.\n";
        return;
    }

    if (findAttendanceRecord(record.studentId, record.courseId) != -1)
    {
        cout << "Attendance record already exists.\n";
        return;
    }

    attendanceRecords.push_back(record);

    cout << "Attendance recorded successfully.\n";
}

void updateAttendance()
{
    int studentId, courseId;

    cout << "\n--- Update Attendance ---\n";

    cout << "Student ID: ";
    cin >> studentId;

    cout << "Course ID: ";
    cin >> courseId;

    int index = findAttendanceRecord(studentId, courseId);

    if (index == -1)
    {
        cout << "Attendance record not found.\n";
        return;
    }

    cout << "New Attended Classes: ";
    cin >> attendanceRecords[index].attendedClasses;

    cout << "New Total Classes: ";
    cin >> attendanceRecords[index].totalClasses;

    if (attendanceRecords[index].attendedClasses < 0 ||
        attendanceRecords[index].totalClasses <= 0 ||
        attendanceRecords[index].attendedClasses >
        attendanceRecords[index].totalClasses)
    {
        cout << "Invalid values.\n";
        return;
    }

    cout << "Attendance updated successfully.\n";
}

void viewAttendance()
{
    int studentId;

    cout << "\n--- View Attendance ---\n";
    cout << "Student ID: ";
    cin >> studentId;

    bool found = false;

    for (const AttendanceRecord& record : attendanceRecords)
    {
        if (record.studentId == studentId)
        {
            double percentage =
                calculateAttendancePercentage(
                    record.attendedClasses,
                    record.totalClasses
                );

            cout << "\nCourse ID: " << record.courseId;
            cout << "\nAttended: " << record.attendedClasses;
            cout << "\nTotal: " << record.totalClasses;

            cout << "\nAttendance: "
                 << fixed << setprecision(2)
                 << percentage << "%";

            cout << "\nStatus: "
                 << (isAttendanceSufficient(percentage)
                     ? "Sufficient"
                     : "Below 75%")
                 << "\n";

            found = true;
        }
    }

    if (!found)
        cout << "No attendance records found.\n";
}

// ====================== TIMETABLE =============================

struct TimetableEntry
{
    int courseId;
    string courseName;
    string day;
    string startTime;
    string endTime;
    string room;
};

vector<TimetableEntry> timetable;

bool isConflict(const TimetableEntry& a,
                const TimetableEntry& b)
{
    if (a.day != b.day)
        return false;

    return (a.startTime < b.endTime &&
            b.startTime < a.endTime);
}

void createTimetableEntry()
{
    TimetableEntry entry;

    cout << "\n--- Create Timetable Entry ---\n";

    cout << "Course ID: ";
    cin >> entry.courseId;

    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    cout << "Course Name: ";
    getline(cin, entry.courseName);

    cout << "Day: ";
    getline(cin, entry.day);

    cout << "Start Time (HH:MM): ";
    getline(cin, entry.startTime);

    cout << "End Time (HH:MM): ";
    getline(cin, entry.endTime);

    cout << "Room: ";
    getline(cin, entry.room);

    for (const TimetableEntry& existing : timetable)
    {
        if (isConflict(entry, existing))
        {
            cout << "Timetable conflict detected.\n";
            return;
        }
    }

    timetable.push_back(entry);

    cout << "Timetable entry created successfully.\n";
}

void updateTimetable()
{
    int courseId;

    cout << "\n--- Update Timetable ---\n";
    cout << "Course ID: ";
    cin >> courseId;

    int index = -1;

    for (int i = 0; i < timetable.size(); i++)
    {
        if (timetable[i].courseId == courseId)
        {
            index = i;
            break;
        }
    }

    if (index == -1)
    {
        cout << "Timetable entry not found.\n";
        return;
    }

    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    cout << "New Day: ";
    getline(cin, timetable[index].day);

    cout << "New Start Time (HH:MM): ";
    getline(cin, timetable[index].startTime);

    cout << "New End Time (HH:MM): ";
    getline(cin, timetable[index].endTime);

    cout << "New Room: ";
    getline(cin, timetable[index].room);

    cout << "Timetable updated successfully.\n";
}

void viewTimetable()
{
    cout << "\n--- Timetable ---\n";

    if (timetable.empty())
    {
        cout << "No timetable entries available.\n";
        return;
    }

    for (const TimetableEntry& entry : timetable)
    {
        cout << "\nCourse ID: " << entry.courseId;
        cout << "\nCourse Name: " << entry.courseName;
        cout << "\nDay: " << entry.day;
        cout << "\nTime: " << entry.startTime
             << " - " << entry.endTime;
        cout << "\nRoom: " << entry.room << "\n";
    }
}

// ====================== RESULTS ===============================

struct ResultRecord
{
    int studentId;
    int courseId;
    double marks;
    char grade;
};

vector<ResultRecord> results;

char calculateGrade(double marks)
{
    if (marks >= 80)
        return 'A';
    else if (marks >= 70)
        return 'B';
    else if (marks >= 60)
        return 'C';
    else if (marks >= 50)
        return 'D';
    else
        return 'F';
}

int findResult(int studentId, int courseId)
{
    for (int i = 0; i < results.size(); i++)
    {
        if (results[i].studentId == studentId &&
            results[i].courseId == courseId)
        {
            return i;
        }
    }

    return -1;
}

void enterGrade()
{
    ResultRecord record;

    cout << "\n--- Enter Grade ---\n";

    cout << "Student ID: ";
    cin >> record.studentId;

    cout << "Course ID: ";
    cin >> record.courseId;

    cout << "Marks (0-100): ";
    cin >> record.marks;

    if (record.marks < 0 || record.marks > 100)
    {
        cout << "Invalid marks.\n";
        return;
    }

    if (findResult(record.studentId, record.courseId) != -1)
    {
        cout << "Result already exists.\n";
        return;
    }

    record.grade = calculateGrade(record.marks);

    results.push_back(record);

    cout << "Grade entered successfully.\n";
    cout << "Grade: " << record.grade << "\n";
}

void updateGrade()
{
    int studentId, courseId;

    cout << "\n--- Update Grade ---\n";

    cout << "Student ID: ";
    cin >> studentId;

    cout << "Course ID: ";
    cin >> courseId;

    int index = findResult(studentId, courseId);

    if (index == -1)
    {
        cout << "Result not found.\n";
        return;
    }

    cout << "New Marks (0-100): ";
    cin >> results[index].marks;

    if (results[index].marks < 0 ||
        results[index].marks > 100)
    {
        cout << "Invalid marks.\n";
        return;
    }

    results[index].grade =
        calculateGrade(results[index].marks);

    cout << "Grade updated successfully.\n";
}

void viewResults()
{
    int studentId;

    cout << "\n--- View Results ---\n";
    cout << "Student ID: ";
    cin >> studentId;

    bool found = false;

    for (const ResultRecord& result : results)
    {
        if (result.studentId == studentId)
        {
            cout << "\nCourse ID: " << result.courseId;
            cout << " | Marks: " << result.marks;
            cout << " | Grade: " << result.grade << "\n";

            found = true;
        }
    }

    if (!found)
        cout << "No results found.\n";
}

void calculateResultInformation()
{
    int studentId;

    cout << "\n--- Calculate Result Information ---\n";
    cout << "Student ID: ";
    cin >> studentId;

    double totalMarks = 0;
    int courseCount = 0;

    for (const ResultRecord& result : results)
    {
        if (result.studentId == studentId)
        {
            totalMarks += result.marks;
            courseCount++;
        }
    }

    if (courseCount == 0)
    {
        cout << "No results found.\n";
        return;
    }

    double average = totalMarks / courseCount;

    cout << "\nNumber of Courses: " << courseCount;
    cout << "\nAverage Marks: "
         << fixed << setprecision(2)
         << average;

    cout << "\nOverall Grade: "
         << calculateGrade(average) << "\n";
}

// ====================== MENUS ================================

void attendanceMenu()
{
    int choice;

    do
    {
        cout << "\n========== ATTENDANCE MANAGEMENT ==========\n";
        cout << "1. Record Attendance\n";
        cout << "2. Update Attendance\n";
        cout << "3. View Attendance\n";
        cout << "4. Back\n";
        cout << "Choice: ";
        cin >> choice;

        switch (choice)
        {
        case 1:
            recordAttendance();
            break;

        case 2:
            updateAttendance();
            break;

        case 3:
            viewAttendance();
            break;

        case 4:
            break;

        default:
            cout << "Invalid choice.\n";
        }

    } while (choice != 4);
}

void timetableMenu()
{
    int choice;

    do
    {
        cout << "\n========== TIMETABLE MANAGEMENT ==========\n";
        cout << "1. Create Timetable Entry\n";
        cout << "2. Update Timetable\n";
        cout << "3. View Timetable\n";
        cout << "4. Back\n";
        cout << "Choice: ";
        cin >> choice;

        switch (choice)
        {
        case 1:
            createTimetableEntry();
            break;

        case 2:
            updateTimetable();
            break;

        case 3:
            viewTimetable();
            break;

        case 4:
            break;

        default:
            cout << "Invalid choice.\n";
        }

    } while (choice != 4);
}

void resultMenu()
{
    int choice;

    do
    {
        cout << "\n========== RESULT / GRADE MANAGEMENT ==========\n";
        cout << "1. Enter Grade\n";
        cout << "2. Update Grade\n";
        cout << "3. View Results\n";
        cout << "4. Calculate Result Information\n";
        cout << "5. Back\n";
        cout << "Choice: ";
        cin >> choice;

        switch (choice)
        {
        case 1:
            enterGrade();
            break;

        case 2:
            updateGrade();
            break;

        case 3:
            viewResults();
            break;

        case 4:
            calculateResultInformation();
            break;

        case 5:
            break;

        default:
            cout << "Invalid choice.\n";
        }

    } while (choice != 5);
}

// ====================== MAIN ================================

int main()
{
    int choice;

    do
    {
        cout << "\n============================================\n";
        cout << "       UNIVERSITY MANAGEMENT SYSTEM\n";
        cout << "============================================\n";
        cout << "1. Attendance Management\n";
        cout << "2. Timetable Management\n";
        cout << "3. Result / Grade Management\n";
        cout << "4. Exit\n";
        cout << "Choice: ";
        cin >> choice;

        switch (choice)
        {
        case 1:
            attendanceMenu();
            break;

        case 2:
            timetableMenu();
            break;

        case 3:
            resultMenu();
            break;

        case 4:
            cout << "\nThank you for using UMS.\n";
            break;

        default:
            cout << "Invalid choice.\n";
        }

    } while (choice != 4);

    return 0;
}
