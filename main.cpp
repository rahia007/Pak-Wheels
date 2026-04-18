
#include <iostream>
#include <string>
#include <iomanip>
#include "AbstractUser.h"
#include "AbstractVehicle.h"
#include "AbstractListing.h"
#include "AbstractMarketplace.h"
#include "Engine.h"

using namespace std;

class Marketplace;
class Listing;
class Vehicle;

ostream& operator<<(ostream& os, const Vehicle& v);

class Location {
private:
    string city, area;
    friend ostream& operator<<(ostream& os, const Location& loc);

public:
    Location(string c="Lahore", string a="Gulberg") : city(c), area(a) {}

    bool operator==(const Location& other) const {
        return city == other.city && area == other.area;
    }

    bool operator!=(const Location& other) const {
        return !(*this == other);
    }
};

ostream& operator<<(ostream& COUT, const Location& loc) {
    COUT<<loc.area<< ", " <<loc.city;
    return COUT;
}

class User : public AbstractUser {
protected:
    static int totalUsers;

public:
    User(string n="User", string c="000") : AbstractUser(n, c) { totalUsers++; }

    void displayProfile() const override {
        cout<<name<<" | "<<contact<<endl;
    }

    bool operator==(const User& other) const {
        return name == other.name;
    }

    static int getTotalUsers() { return totalUsers; }
    ~User() override {}

    void sendMessage(const string& msg) const override {
        cout<<name <<" sends message: "<<msg<<endl;
    }

    double getDiscount() const override { return 0.0; }
};
int User::totalUsers = 0;

class Buyer : public User {
private:
    int favoritesCount;

public:
    Buyer(string n="Buyer") : User(n, "0321-xxx"), favoritesCount(0) {}

    void addFavorite() { favoritesCount++; }

    void displayProfile() const override {
        User::displayProfile();
        cout<<"Buyer | Favorites: "<<favoritesCount<<endl;
    }
};

class Seller : public User {
protected:
    int rating;

public:
    Seller(string n="Seller") : User(n, "0300-xxx"), rating(5) {}

    string operator[](int level) const {
        string ratings[] = {"Poor","Fair","Good","Very Good","Excellent"};
        return (level >= 0 && level < 5) ? ratings[level] : "Invalid";
    }

    void displayProfile() const override {
        User::displayProfile();
        cout<<"Seller | Rating: "<<rating<<"/5 ("<<(*this)[rating - 1]<<")"<<endl;
    }
};

class Dealer : public Seller {
public:
    explicit Dealer(string n) : Seller(n) {}
};

class PrivateSeller : public Seller {
public:
    explicit PrivateSeller(string n) : Seller(n) {}
};

class Admin : public User {
public:
    Admin() : User("Admin", "ADMIN") {}

    void displayProfile() const override {
        User::displayProfile();
        cout<<"Admin granted Full Access"<<endl;
    }

    void removeListing(Marketplace& m, int id);
};

class Vehicle : public AbstractVehicle {
protected:
    static int totalVehicles;
    friend ostream& operator<<(ostream&, const Vehicle&);

public:
    Vehicle(string mfg, string mdl, int yr, double pr, int mil)
        : AbstractVehicle(mfg, mdl, yr, pr, mil) {
        totalVehicles++;
    }

    bool operator<(const Vehicle& other) const {
        return getPrice() < other.getPrice();
    }

    bool operator>(const Vehicle& other) const {
        return getPrice() > other.getPrice();
    }

    virtual Vehicle* operator+(double discount) const = 0;

    static int getTotalVehicles() { return totalVehicles; }
    ~Vehicle() override {}
};
int Vehicle::totalVehicles = 0;

ostream& operator<<(ostream& COUT, const Vehicle& v) {
    COUT<<v.getBrand()<<" "<<v.model<<" ($"<<v.getPrice()<<")";
    return COUT;
}

class Car : public Vehicle {
private:
    Engine engine;

public:
    Car(string mfg="Toyota", string mdl="Corolla", int yr=2020,
        double pr=25000, int mil=15000, Engine e=Engine())
        : Vehicle(mfg,mdl,yr,pr,mil), engine(e) {}

    void displayDetails() const override {
        cout<<"CAR: "<<manufacturer<<" "<<model
             <<" | $"<<price<<endl;
        engine.displaySpecs();
    }

    double getMarketValue() const override { return price*0.9; }

    void start() const override { cout<<"Car started\n"; }

    int getSeatingCapacity() const override { return 5; }

    Engine getEngine() const { return engine; }

    AbstractVehicle* applyDiscount(double amount) const override {
        return new Car(manufacturer, model, year, price - amount, mileage, engine);
    }

    Vehicle* operator+(double discount) const override {
        return new Car(manufacturer, model, year, price - discount, mileage, engine);
    }

    string operator()(const string& action) const {
        if (action == "start") return "VROOM!";
        if (action == "tune") return "Engine tuned +50HP!";
        return "Unknown action";
    }
};

class Bike : public Vehicle {
private:
    string type;

public:
    Bike(string mfg="Honda", string mdl="CD70", int yr=2023, double pr=8500,
         int mil=500, string t="Standard")
        : Vehicle(mfg, mdl, yr, pr, mil), type(t) {}

    void displayDetails() const override {
        cout<<"BIKE: "<<manufacturer<<" "<<model<<" | $"<<fixed<<setprecision(0)
            <<price<<" | Type: "<<type<<endl;
    }

    Vehicle* operator+(double discount) const override {
        return new Bike(manufacturer, model, year, price - discount, mileage, type);
    }

    AbstractVehicle* applyDiscount(double amount) const override {
        return new Bike(manufacturer, model, year, price - amount, mileage, type);
    }

    double getMarketValue() const override { return price * 0.85; }

    void start() const override { cout<<"Bike started: Brrrr!\n"; }

    int getSeatingCapacity() const override { return 2; }
};

class Listing : public AbstractListing {
private:
    Vehicle* vehicle;
    Seller* seller;
    Location location;

public:
	friend class Marketplace;
    Listing(int i = 0) : AbstractListing(i), vehicle(nullptr), seller(nullptr) {}

    void setVehicle(Vehicle* v) { vehicle = v; }
    void setSeller(Seller* s) { seller = s; }
    void setLocation(const Location& loc) { location = loc; }

    void displayListing() const override {
        cout<<"\nLISTING #"<<id<<" ["<<status<<"]\n";
        if (vehicle) vehicle->displayDetails();
        if (seller) seller->displayProfile();
        cout << location << endl;
    }

    void approve() override {
        isApproved = true;
        status = "Available";
    }

    bool isAvailable() const override { return status == "Available"; }

    AbstractVehicle* getVehicle() const override { return vehicle; }

    Vehicle* rawVehicle() const { return vehicle; }

    Vehicle* operator->() const { return vehicle; }
};

class Marketplace : public AbstractMarketplace {
private:
    Listing allListings[100];
    int listingCount;
    static float platformFee;

public:
    Marketplace() : listingCount(0) {}

    void addListing(Vehicle* v, Seller* s, Location loc) {
        if (listingCount < 100) {
            allListings[listingCount].setVehicle(v);
            allListings[listingCount].setSeller(s);
            allListings[listingCount].setLocation(loc);
            allListings[listingCount].setId(listingCount + 101);
            cout<<"Listing created #"<<allListings[listingCount].getId()<<endl;
            listingCount++;
        }
    }

    Listing& operator[](int index) {
        if (index >= 0 && index < listingCount) return allListings[index];
        static Listing invalid;
        return invalid;
    }

    void addListing(AbstractVehicle* v, AbstractUser* s) override {
        if (listingCount >= 100) return;

        Vehicle* veh = dynamic_cast<Vehicle*>(v);
        Seller* sel = dynamic_cast<Seller*>(s);
        if (!veh || !sel) {
            cout<<"Abstract addListing: vehicle must be Vehicle*, seller must be Seller*\n";
            return;
        }

        allListings[listingCount].setVehicle(veh);
        allListings[listingCount].setSeller(sel);
        allListings[listingCount].setLocation(Location());
        allListings[listingCount].setId(listingCount + 101);
        cout<<"Listing (abstract API) created #"<<allListings[listingCount].getId()<<endl;
        listingCount++;
    }

    void search(const string& brand) override {
        for (int i = 0; i < listingCount; i++) {
            AbstractVehicle* av = allListings[i].getVehicle();
            if (av && av->getBrand() == brand)
                allListings[i].displayListing();
        }
    }

    void showAll() const override {
        for (int i = 0; i < listingCount; i++) {
            allListings[i].displayListing();
        }
    }

    AbstractListing* getListingById(int id) override {
        for (int i = 0; i < listingCount; i++) {
            if (allListings[i].getId() == id) return &allListings[i];
        }
        return nullptr;
    }
};
float Marketplace::platformFee = 50.0f;

void Admin::removeListing(Marketplace& m, int id) {
    (void)m;
    cout<<"Listing "<<id<<" removed by Admin\n";
}

static void demoAbstractInterfaces(AbstractMarketplace& market, AbstractUser* demoSeller) {
    cout<<"\n--- ABSTRACT MARKETPLACE / LISTING / VEHICLE / USER / ENGINE FUNCTIONALITY ---\n";

    AbstractVehicle* v1 = new Car("Toyota", "Corolla", 2022, 25000, 15000, Engine());
    AbstractVehicle* v2 = new Bike("Honda", "CD70", 2023, 8500, 500, "Standard");

    v1->displayDetails();
    v2->displayDetails();
    v1->start();
    v2->start();

    AbstractVehicle* d1 = v1->applyDiscount(1000);
    if (d1) {
        cout<<"After abstract applyDiscount on car: $"<<d1->getPrice()<<endl;
        delete d1;
    }

    market.addListing(v1, demoSeller);
    market.addListing(v2, demoSeller);

    cout<<"\nSearch (abstract) for Toyota:\n";
    market.search("Toyota");

    AbstractListing* any = market.getListingById(101);
    if (any) {
        cout<<"\nAbstractListing #101:\n";
        any->displayListing();
        if (!any->isAvailable()) {
            any->approve();
            cout<<"Approved via abstract approve(). Available? "<<any->isAvailable()<<"\n";
        }
    }
}




int main() {
    cout<<"\t\t\t\t\t\t\PAKWHEELS COMPLETE SYSTEM \n"<<endl<<endl;
    cout<<"=========== ABSTRACT CLASS FUNCTIONALITY DISPLAY (DEMO) ===========\n"<<endl<<endl;
    Marketplace pakWheels;
    AbstractMarketplace* store = &pakWheels;

    Seller* seller = new Dealer("AutoHub");
    Buyer buyer("Ali");
    Admin admin;

    AbstractUser* uDemo = new Buyer("DemoBuyer");
    uDemo->displayProfile();
    uDemo->sendMessage("Hello via AbstractUser*");
    cout<<"AbstractUser discount: "<<uDemo->getDiscount()<<endl;
    delete uDemo;

    AbstractVehicle* vPoly1 = new Car("Toyota", "Yaris", 2021, 18000, 12000, Engine());
    AbstractVehicle* vPoly2 = new Bike("Suzuki", "GS150", 2022, 3000, 800, "Sport");
    cout<<"\nABSTRACT VEHICLE POLYMORPHISM \n";
    vPoly1->displayDetails();
    cout<<endl;
    vPoly2->displayDetails();
    delete vPoly1;
    delete vPoly2;

    demoAbstractInterfaces(*store, seller);

    int choice;

    do {
        cout<<endl<<endl<<endl<<"\n=========== MAIN MENU ===========\n";
        cout<<"1. Add Car\n";
        cout<<"2. Add Bike\n";
        cout<<"3. Show All Listings (AbstractMarketplace::showAll)\n";
        cout<<"4. Compare Two Vehicles (<, >)\n";
        cout<<"5. Compare Engines (==)\n";
        cout<<"6. Compare Locations (!=)\n";
        cout<<"7. Apply Discount (+)\n";
        cout<<"8. Seller Rating ([])\n";
        cout<<"9. Start Car (() operator)\n";
        cout<<"10. Access Vehicle via Listing (->)\n";
        cout<<"11. Print Vehicle (<< friend)\n";
        cout<<"12. Search by brand (AbstractMarketplace::search)\n";
        cout<<"0. Exit\n";
        cout<<"Enter choice: ";
        cin>>choice;

        switch (choice) {

        case 1: {
            string brand, model, fuel, city, area;
            int year, mileage, hp;
            double price;
            float capacity;

            cout<<"Brand: ";
            cin>>brand;
            cout<<"Model: ";
            cin>>model;
            cout<<"Year: ";
            cin>>year;
            cout<<"Price: ";
            cin>>price;
            cout<<"Mileage: ";
            cin>>mileage;
            cout<<"Fuel: ";
            cin>>fuel;
            cout<<"HP: ";
            cin>>hp;
            cout<<"Capacity: ";
            cin>>capacity;
            cout<<"City: ";
            cin>>city;
            cout<<"Area: ";
            cin>>area;

            Engine eng("AUTO", fuel, hp, capacity);
            Vehicle* car = new Car(brand, model, year, price, mileage, eng);
            Location loc(city, area);

            pakWheels.addListing(car, seller, loc);
            break;
        }

        case 2: {
            string brand, model, type, city, area;
            int year, mileage;
            double price;

            cout<<"Brand: ";
            cin>>brand;
            cout<<"Model: ";
            cin>>model;
            cout<<"Year: ";
            cin>>year;
            cout<<"Price: ";
            cin>>price;
            cout<<"Mileage: ";
            cin>>mileage;
            cout<<"Type: ";
            cin>>type;
            cout<<"City: ";
            cin>>city;
            cout<<"Area: ";
            cin>>area;

            Vehicle* bike = new Bike(brand, model, year, price, mileage, type);
            Location loc(city, area);

            pakWheels.addListing(bike, seller, loc);
            break;
        }

        case 3:
            store->showAll();
            break;

        case 4: {
            int id1, id2;
            cout<<"Enter two Listing IDs: ";
            cin>>id1>>id2;

            AbstractListing* a1 = store->getListingById(id1);
            AbstractListing* a2 = store->getListingById(id2);
            Listing* l1 = dynamic_cast<Listing*>(a1);
            Listing* l2 = dynamic_cast<Listing*>(a2);

            if (l1 && l2 && l1->rawVehicle() && l2->rawVehicle()) {
                Vehicle& v1 = *l1->rawVehicle();
                Vehicle& v2 = *l2->rawVehicle();
                cout<<"V1 < V2 ? " <<(v1 < v2)<<endl;
                cout<<"V1 > V2 ? " <<(v1 > v2)<<endl;
            } else
                cout<<"Invalid IDs or vehicles\n";
            break;
        }

        case 5: {
            Engine e1("E1", "Petrol", 150, 1.8f);
            Engine e2("E2", "Petrol", 150, 1.8f);
            cout<<"Engines Equal? " <<(e1 == e2)<<endl;
            break;
        }

        case 6: {
            Location l1("Karachi", "DHA");
            Location l2("Lahore", "DHA");
            cout<<"Locations Different? " <<(l1 != l2)<<endl;
            break;
        }

        case 7: {
            int id;
            cout<<"Enter Listing ID: ";
            cin>>id;

            AbstractListing* a = store->getListingById(id);
            Listing* l = dynamic_cast<Listing*>(a);
            if (l && l->rawVehicle()) {
                Vehicle* v = *l->rawVehicle() + 1000;
                cout<<"Discounted: "<< *v<<endl;
                delete v;
            }
            break;
        }

        case 8:
            cout<<"Seller Rating[3]: "<<(*seller)[3]<<endl;
            break;

        case 9: {
            int id;
            cout<<"Enter Car Listing ID: ";
            cin>>id;

            AbstractListing* a = store->getListingById(id);
            Listing* l = dynamic_cast<Listing*>(a);
            if (l && l->rawVehicle()) {
                Car* c = dynamic_cast<Car*>(l->rawVehicle());
                if (c)
                    cout<<(*c)("start")<<endl;
                else
                    cout<<"Not a car\n";
            }
            break;
        }

        case 10: {
            int id;
            cout<<"Enter Listing ID: ";
            cin>>id;

            AbstractListing* a = store->getListingById(id);
            Listing* l = dynamic_cast<Listing*>(a);
            if (l) l->displayListing();
            break;
        }

        case 11: {
            int id;
            cout<<"Enter Listing ID: ";
            cin>>id;

            AbstractListing* a = store->getListingById(id);
            Listing* l = dynamic_cast<Listing*>(a);
            if (l && l->rawVehicle()) cout << *l->rawVehicle() << endl;
            break;
        }

        case 12: {
            string brand;
            cout<<"Brand to search: ";
            cin>>brand;
            store->search(brand);
            break;
        }

        default:
            break;
        }

    } while (choice != 0);

    delete seller;
    return 0;
}

