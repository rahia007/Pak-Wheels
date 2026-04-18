#include "AbstractVehicle.h"

AbstractVehicle::AbstractVehicle(std::string mfg, std::string mdl,
                                 int yr, double pr, int mil)
    : manufacturer(mfg), model(mdl), year(yr), price(pr), mileage(mil) {}

std::string AbstractVehicle::getBrand() const {
    return manufacturer;
}

double AbstractVehicle::getPrice() const {
    return price;
}
#include "AbstractVehicle.h"
