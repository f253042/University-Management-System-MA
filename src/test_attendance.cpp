#include <cassert>
#include <iostream>
#include "attendance.h"

bool isAttendanceSufficient(double percentage);

int main()
{
    assert(isAttendanceSufficient(75.0) == true);
    assert(isAttendanceSufficient(60.0) == false);

    std::cout << "All tests passed!" << std::endl;

    return 0;
}