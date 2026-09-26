

#include"attendance.h"
double calculateAttendancePercentage(int attended, int total)
{
    return (attended * 100.0) / total;
}

constexpr double MIN_ATTENDANCE_PERCENTAGE = 75.0;

bool isAttendanceSufficient(double percentage)
{
    return percentage >= MIN_ATTENDANCE_PERCENTAGE;
}
