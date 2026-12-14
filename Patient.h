#pragma once
#include <string>

struct Patient
{
    int id = 0;
    std::string name;
    int age = 0;
    std::string phone;
    std::string department;
    int priority = 1; // 1 = Normal, 2 = Emergency, 3 = Critical
    std::string status = "Waiting";
};
