#ifndef ABSTRACTVEHICLE_H
#define ABSTRACTVEHICLE_H

#include <string>

class AbstractVehicle {
protected:
    std::string manufacturer;
    std::string model;
    int year;
    double price;
    int mileage;

public:
    AbstractVehicle(std::string mfg = "Generic",
                    std::string mdl = "Model",
                    int yr = 2020,
                    double pr = 0,
                    int mil = 0);

    virtual void displayDetails() const = 0;
    virtual void start() const = 0;
    virtual double getMarketValue() const = 0;
    virtual int getSeatingCapacity() const = 0;

    virtual AbstractVehicle* applyDiscount(double amount) const = 0;

    virtual ~AbstractVehicle() = default;

    std::string getBrand() const;
    double getPrice() const;
};

#endif
#ifndef ABSTRACTVEHICLE_H
#define ABSTRACTVEHICLE_H

class AbstractVehicle
{
	public:
	protected:
};

#endif
