#include "AbstractListing.h"

AbstractListing::AbstractListing(int i)
    : id(i), status("Pending"), isApproved(false) {}

int AbstractListing::getId() const {
    return id;
}
#include "AbstractListing.h"
