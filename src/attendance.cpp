

#include"attendance.h"
double calculateAttendancePercentage(int attended, int total)
{
    return (attended * 100.0) / total;
}

bool isAttendanceSufficient(double percentage)
{
    return percentage >= 75.0;
}
//attendance percentage calculation
