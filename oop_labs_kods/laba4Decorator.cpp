/*
Student Z-25-VT: Gonchar Eduard
Task: Build a car configuration by adding optional features with the Decorator
pattern. Each option extends the car description and adds its cost.
Source: Lab 4 handout, Appendix A, Figure A.4; modified with ChatGPT:
https://chatgpt.com/
C++ standard: C++20
*/

#include <iomanip>
#include <iostream>
#include <memory>
#include <string>
#include <utility>

class Car {
public:
    virtual ~Car() = default;
    virtual std::string getDescription() const = 0;
    virtual double getCost() const = 0;
};

class CarModel1 : public Car {
public:
    std::string getDescription() const override {
        return "CarModel1";
    }

    double getCost() const override {
        return 31000.23;
    }
};

// Decorators implement the same interface as a car and wrap another Car.
class OptionsDecorator : public Car {
public:
    explicit OptionsDecorator(std::unique_ptr<Car> car)
        : car_(std::move(car)) {}

protected:
    std::unique_ptr<Car> car_;
};

class Navigation : public OptionsDecorator {
public:
    using OptionsDecorator::OptionsDecorator;

    std::string getDescription() const override {
        return car_->getDescription() + ", Navigation";
    }

    double getCost() const override {
        return car_->getCost() + 300.56;
    }
};

class PremiumSoundSystem : public OptionsDecorator {
public:
    using OptionsDecorator::OptionsDecorator;

    std::string getDescription() const override {
        return car_->getDescription() + ", PremiumSoundSystem";
    }

    double getCost() const override {
        return car_->getCost() + 0.30;
    }
};

class ManualTransmission : public OptionsDecorator {
public:
    using OptionsDecorator::OptionsDecorator;

    std::string getDescription() const override {
        return car_->getDescription() + ", ManualTransmission";
    }

    double getCost() const override {
        return car_->getCost() + 0.30;
    }
};

int main() {
    std::cout << std::fixed << std::setprecision(2);

    std::unique_ptr<Car> car = std::make_unique<CarModel1>();
    std::cout << "Base model: " << car->getDescription()
              << " costs $" << car->getCost() << '\n';

    car = std::make_unique<Navigation>(std::move(car));
    std::cout << car->getDescription()
              << " costs $" << car->getCost() << '\n';

    car = std::make_unique<PremiumSoundSystem>(std::move(car));
    car = std::make_unique<ManualTransmission>(std::move(car));
    std::cout << car->getDescription()
              << " costs $" << car->getCost() << '\n';

    return 0;
}

/*
Program output:
Base model: CarModel1 costs $31000.23
CarModel1, Navigation costs $31300.79
CarModel1, Navigation, PremiumSoundSystem, ManualTransmission costs $31301.39
*/