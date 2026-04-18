#ifndef ENGINE_H
#define ENGINE_H

#include <string>

class Car;

class Engine {
private:
    std::string serialNumber;
    std::string fuelType;
    int horsepower;
    float capacity;

    friend class Car;

public:
    Engine(std::string sn = "ENG000",
           std::string ft = "Petrol",
           int hp = 100,
           float cap = 1.5f);

    bool operator==(const Engine& other) const;
    Engine operator+(const Engine& other) const;

    void displaySpecs() const;
};

#endif

#ifndef ENGINE_H
#define ENGINE_H

class Engine
{
	public:
	protected:
};

#endif
