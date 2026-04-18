

#ifndef ABSTRACTMARKETPLACE_H
#define ABSTRACTMARKETPLACE_H

#include <string>
#include "AbstractVehicle.h"
#include "AbstractUser.h"

class AbstractListing;

class AbstractMarketplace {
public:
    virtual void addListing(AbstractVehicle* vehicle, AbstractUser* seller) = 0;
    virtual void search(const std::string& criteria) = 0;
    virtual void showAll() const = 0;
    virtual AbstractListing* getListingById(int id) = 0;

    virtual ~AbstractMarketplace() = default;
};

#endif

#ifndef ABSTRACTMARKETPLACE_H
#define ABSTRACTMARKETPLACE_H

class AbstractMarketplace
{
	public:
	protected:
};

#endif
