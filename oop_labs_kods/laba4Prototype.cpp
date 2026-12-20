/*
Student Z-25-VT: Gonchar Eduard
Task: Create car, bike, and person records by cloning stored prototypes.
Source: Lab 4 handout, Appendix A, Figure A.3; modified with ChatGPT:
https://chatgpt.com/
C++ standard: C++20
*/

#include <iostream>
#include <memory>
#include <stdexcept>
#include <string>
#include <unordered_map>
#include <utility>

enum class RecordType {
    Car,
    Bike,
    Person
};

class Record {
public:
    virtual ~Record() = default;
    virtual void print() const = 0;
    // Each concrete record returns a copy of its own type.
    virtual std::unique_ptr<Record> clone() const = 0;
};

class CarRecord : public Record {
private:
    std::string name_;
    int id_;

public:
    CarRecord(std::string name, int id)
        : name_(std::move(name)), id_(id) {}

    void print() const override {
        std::cout << "Car Record\n"
                  << "Name: " << name_ << '\n'
                  << "Number: " << id_ << "\n\n";
    }

    std::unique_ptr<Record> clone() const override {
        return std::make_unique<CarRecord>(*this);
    }
};

class BikeRecord : public Record {
private:
    std::string name_;
    int id_;

public:
    BikeRecord(std::string name, int id)
        : name_(std::move(name)), id_(id) {}

    void print() const override {
        std::cout << "Bike Record\n"
                  << "Name: " << name_ << '\n'
                  << "Number: " << id_ << "\n\n";
    }

    std::unique_ptr<Record> clone() const override {
        return std::make_unique<BikeRecord>(*this);
    }
};

class PersonRecord : public Record {
private:
    std::string name_;
    int age_;

public:
    PersonRecord(std::string name, int age)
        : name_(std::move(name)), age_(age) {}

    void print() const override {
        std::cout << "Person Record\n"
                  << "Name: " << name_ << '\n'
                  << "Age: " << age_ << "\n\n";
    }

    std::unique_ptr<Record> clone() const override {
        return std::make_unique<PersonRecord>(*this);
    }
};

class RecordFactory {
private:
    // The factory keeps one prototype object for each available record type.
    std::unordered_map<RecordType, std::unique_ptr<Record>> prototypes_;

public:
    RecordFactory() {
        prototypes_.emplace(
            RecordType::Car,
            std::make_unique<CarRecord>("Ferrari", 5050));
        prototypes_.emplace(
            RecordType::Bike,
            std::make_unique<BikeRecord>("Yamaha", 2525));
        prototypes_.emplace(
            RecordType::Person,
            std::make_unique<PersonRecord>("Tom", 25));
    }

    std::unique_ptr<Record> createRecord(RecordType type) const {
        const auto prototype = prototypes_.find(type);
        if (prototype == prototypes_.end()) {
            throw std::invalid_argument("Unknown record type.");
        }

        return prototype->second->clone();
    }
};

int main() {
    const RecordFactory factory;

    const auto car = factory.createRecord(RecordType::Car);
    car->print();

    const auto bike = factory.createRecord(RecordType::Bike);
    bike->print();

    const auto person = factory.createRecord(RecordType::Person);
    person->print();

    return 0;
}

/*
Program output:
Car Record
Name: Ferrari
Number: 5050

Bike Record
Name: Yamaha
Number: 2525

Person Record
Name: Tom
Age: 25
*/