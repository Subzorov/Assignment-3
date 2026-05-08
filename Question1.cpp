#include <iostream>
#include <cstring>
using namespace std;

class Date {
private:
    int day, month, year;
public:
    Date(int d = 1, int m = 1, int y = 2000) : day(d), month(m), year(y) {}
    void setDay (int d) { this->day = d; }
    void setMonth (int m) { this->month = m; }
    void setYear (int y) { this->year = y; }
    int getDay () { return this->day; }
    int getMonth () { return this->month; }
    int getYear () { return this->year; }
    bool operator < (const Date& d) const {
        if (this->year < d.year) { return true; }
        if (this->year == d.year && this->month < d.month) { return true; }
        if (this->year == d.year && this->month == d.month && this->day < d.day) { return true; }
        return false;
    }
    bool operator > (const Date& d) const {
        if (this->year > d.year) { return true; }
        if (this->year == d.year && this->month > d.month) { return true; }
        if (this->year == d.year && this->month == d.month && this->day > d.day) { return true; }
        return false;
    }
    bool operator == (const Date& d) const {
        if (this->year == d.year && this->month == d.month && this->day == d.day) { return true; }
        return false;
    }
    int operator - (const Date& d) const {
        int days1 = this->year * 365 + this->month * 30 + this->day;
        int days2 = d.year * 365 + d.month * 30 + d.day;
        return days1 - days2;
    }
    void display () const { cout << this->day << "/" << this->month << "/" << this->year << endl; }
};

Date currentDate() {
    time_t now = time(0);
    tm* ltm = localtime(&now);
    return Date(ltm->tm_mday, 1 + ltm->tm_mon, 1900 + ltm->tm_year);
}

class item {
private:
    char* name;
    float originalPrice;
public:
    item () { name = nullptr; }
    item (const char* c = "", float price = 0): originalPrice(price) {
        int length = strlen(c);
        name = new char [length + 1];
        name[length] = '\0';
        strcpy(name, c);
    }
    virtual ~item() { delete[] name; }
    char* getName() const { return name; }
    float getOriginalPrice() const { return originalPrice; }
    virtual float getPrice () const = 0;
    virtual void display () const = 0;
};

class Perishable : public item {
private:
    Date expiryDate;
    int quantity;
public:
    Perishable(const char* name, float price, int day, int month, int year, int qty): item(name, price), expiryDate(day, month, year), quantity(qty) {}
    float getPrice() const override {
        if (currentDate() > expiryDate) {
            cout << "The product has been expired!" << endl;
            return 0;
        }
        return getOriginalPrice();
    }
    void display() const override {
        cout << "Perishable: " << getName() << endl
        << "Price: " << getPrice() << endl << "Expiry: ";
        expiryDate.display();
        cout << endl;
        cout << "Quantity: " << quantity << endl;
    }
};

class Permanent : public item {
private:
    Date entryDate;
public:
    Permanent(const char* name, float price, int day, int month, int year): item(name, price), entryDate(day, month, year) {}
    float getPrice() const override {
        int daysOld = currentDate() - entryDate;
        if (daysOld < 0) { daysOld = 0; }
        float depreciation = daysOld * 0.0002;
        float newPrice = getOriginalPrice() * (1 - depreciation);
        if (newPrice < 0) { return 0; }
        return newPrice;
    }
    void display () const override {}
};

class Bulk_Item : public Permanent {
private:
    char* description;
    bool isSet;
public:
    Bulk_Item(const char* name, float price, int day, int month, int year, const char* desc, bool set): Permanent(name, price, day, month, year), isSet(set) {
        int length = strlen(desc);
        description = new char[length + 1];
        description[length] = '\0';
        strcpy(description, desc);
    }
    
    ~Bulk_Item() { delete[] description; }
    float getPrice() const override {
        if (isSet) { return getOriginalPrice(); }
        return Permanent::getPrice();
    }
    void display() const override {
        cout << "Bulk Item: " << getName() << ", Price: " << getPrice() 
         << ", Description: " << description << ", isSet: " << isSet << endl;
    }
};

class Pharmacy {
private:
    item** items;
    int capacity;
    int count;
public:
    Pharmacy(int size) : capacity(size), count(0) {
        items = new item*[capacity];
        for (int i = 0; i < capacity; i++) {
            items[i] = nullptr;
        }
    }
    ~Pharmacy() {
        for (int i = 0; i < count; i++) { delete items[i]; }
        delete[] items;
    }
    void AddItem(item* item) {
        if (count < capacity) {
            items[count] = item;
            count++;
        }
    }
    void DisplayItems() {
        cout << "Current Date: " << endl;
        currentDate().display();
        for (int i = 0; i < count; i++) { items[i]->display(); }
    }
};

int main() {
    int itemCount = 4;
    Pharmacy ph(itemCount);
    
    item* iptr = new Permanent("Glucometer", 5000, 15, 11, 2016);
    ph.AddItem(iptr);
    
    iptr = new Perishable("Panadol", 20, 16, 11, 2018, 500);
    ph.AddItem(iptr);
    
    iptr = new Bulk_Item("Gloves", 500, 12, 10, 2016, "Glove box for doctors", true);
    ph.AddItem(iptr);
    
    iptr = new Bulk_Item("5CC Syringe", 90, 15, 7, 2017, "For Injections only", false);
    ph.AddItem(iptr);
    
    ph.DisplayItems();
    
    return 0;
}