/*
Student Z-25-VT: [Gonchar Eduard]
Task: Use the Facade pattern to control a house alarm, air conditioner, and TV
with simple leave-home and come-home operations.
Source: Lab 4 handout, Appendix A, Figure A.1; modified with ChatGPT:
https://chatgpt.com/
C++ standard: C++20
*/

#include <iostream>
using namespace std;

class Alarm {
public:
    void alarmOn() {
        cout << "Alarm is on and the house is secured." << endl;
    }

    void alarmOff() {
        cout << "Alarm is off. You can enter the house." << endl;
    }
};

class Ac {
public:
    void acOn() {
        cout << "AC is on." << endl;
    }

    void acOff() {
        cout << "AC is off." << endl;
    }
};

class Tv {
public:
    void tvOn() {
        cout << "TV is on." << endl;
    }

    void tvOff() {
        cout << "TV is off." << endl;
    }
};

// Facade provides simple operations for coordinating the house subsystems.
class HouseFacade {
private:
    Alarm alarm;
    Ac ac;
    Tv tv;

public:
    void leaveHome() {
        ac.acOff();
        tv.tvOff();
        alarm.alarmOn();
    }

    void comeHome() {
        alarm.alarmOff();
        ac.acOn();
        tv.tvOn();
    }
};

int main() {
    HouseFacade house;

    house.leaveHome();
    house.comeHome();

    return 0;
}

/*
Program output:
AC is off.
TV is off.
Alarm is on and the house is secured.
Alarm is off. You can enter the house.
AC is on.
TV is on.
*/