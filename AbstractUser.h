#ifndef ABSTRACTUSER_H
#define ABSTRACTUSER_H

#include <string>
#include <iostream>

class AbstractUser {
protected:
    std::string name;
    std::string contact;

public:
    AbstractUser(std::string n = "User", std::string c = "000")
        : name(n), contact(c) {}

    virtual void displayProfile() const = 0;
    virtual void sendMessage(const std::string& msg) const = 0;
    virtual double getDiscount() const = 0;

    virtual ~AbstractUser() = default;

    std::string getName() const { return name; }
};

#endif

