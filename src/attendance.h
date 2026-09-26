#ifndef ATTENDANCE_H
#define ATTENDANCE_H

struct AttendanceRecord
{
    int studentId;
    int courseId;
    bool present;
};

double calculateAttendancePercentage(int attended, int total);

bool isAttendanceSufficient(double percentage);

#endif
