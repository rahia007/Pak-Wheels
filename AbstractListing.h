
#ifndef ABSTRACTLISTING_H
#define ABSTRACTLISTING_H

#include "AbstractVehicle.h"
#include "AbstractUser.h"

class AbstractListing {
protected:
    int id;
    std::string status;
    bool isApproved;

public:
    AbstractListing(int i = 0);

    virtual void displayListing() const = 0;
    virtual void approve() = 0;
    virtual bool isAvailable() const = 0;
    virtual AbstractVehicle* getVehicle() const = 0;

    virtual ~AbstractListing() = default;

    int getId() const;
    void setId(int i) { id = i; }
};

#endif

#ifndef ABSTRACTLISTING_H
#define ABSTRACTLISTING_H

class AbstractListing
{
	public:
	protected:
};

#endif
