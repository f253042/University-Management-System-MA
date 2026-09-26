#include"attendance.h"
double calculateAttendancePercentage(int attended, int total)
{
    return (attended * 100.0) / total;
}
//attendance percentage calculation
bool isAttendanceSufficient(double percentage);
