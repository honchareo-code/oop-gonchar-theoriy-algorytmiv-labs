/*
Student Z-25-VT: Gonchar Eduard
Task: Control a light with the Command pattern by encapsulating the on and off
operations as command objects invoked through a switch.
Source: Lab 4 handout, Appendix A, Figure A.5; modified with ChatGPT:
https://chatgpt.com/
C++ standard: C++20
*/

#include <iostream>

class Command {
public:
    virtual ~Command() = default;
    virtual void execute() = 0;
};

// Receiver: performs the actual operations on the light.
class Light {
public:
    void turnOn() {
        std::cout << "The light is on." << std::endl;
    }

    void turnOff() {
        std::cout << "The light is off." << std::endl;
    }
};

class FlipUpCommand : public Command {
private:
    Light& light_;

public:
    explicit FlipUpCommand(Light& light) : light_(light) {}

    void execute() override {
        light_.turnOn();
    }
};

class FlipDownCommand : public Command {
private:
    Light& light_;

public:
    explicit FlipDownCommand(Light& light) : light_(light) {}

    void execute() override {
        light_.turnOff();
    }
};

// Invoker: requests command execution without knowing how each command works.
class Switch {
private:
    Command& flipUpCommand_;
    Command& flipDownCommand_;

public:
    Switch(Command& upCommand, Command& downCommand)
        : flipUpCommand_(upCommand), flipDownCommand_(downCommand) {}

    void flipUp() {
        flipUpCommand_.execute();
    }

    void flipDown() {
        flipDownCommand_.execute();
    }
};

int main() {
    Light lamp;
    FlipUpCommand turnOn(lamp);
    FlipDownCommand turnOff(lamp);
    Switch lightSwitch(turnOn, turnOff);

    lightSwitch.flipUp();
    lightSwitch.flipDown();

    return 0;
}

/*
Program output:
The light is on.
The light is off.
*/