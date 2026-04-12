//
// Created by Anmol Dayal Dhiman on 12/04/26.
//

/* Details about decorator pattern
 *
 *
 */
/* Problem Statement:
 *  StarBuzz coffee shop has expanded with new options
 *  Earlier they had few coffee types. Now they are also allowing few condiments extra such as milk soy whip.
 *
 *  Extension 1: Now the company opens 3 categories of drink.
 */

#include <iostream>
#include <string>

using namespace std;

class Beverage;

// Types of coffee available
class Expresso;
class HouseBlend;
class Decaf;
class DarkRoast;

// Types of decorators
class CondimentDecorator;
class Mocha;
class Milk;
class Soy;

enum drinkSize {SMALL, MEDIUM, LARGE};

class Beverage {
public:
    drinkSize ds ;
    virtual ~Beverage() = default;
    virtual double cost() = 0;

    void setDrinkSize(const drinkSize sz){
        this->ds = sz;
    }
    [[nodiscard]] drinkSize getDrinkSize() const{
        return this->ds;
    }
    virtual std::string getDescription() = 0;
};

class Expresso final : public Beverage {
    private:
    vector<double> costPrice = {10.0,20.0 ,30.0};
    public:
    double cost() override {
        return costPrice[this->getDrinkSize()];
    }
    std::string getDescription() override {
        return " Expresso ";
    }
};

class HouseBlend final : public Beverage {
private:
    vector<double> costPrice = {20.0,40.0 ,60.0};
public:
    double cost() override {
        return costPrice[this->getDrinkSize()];
    }
    std::string getDescription() override {
        return " Houseblend ";
    }
};

class Decaf final : public Beverage {
private:
    vector<double> costPrice = {5.0,10.0 ,15.0};
public:
    double cost() override {
        return costPrice[this->getDrinkSize()];
    }
    std::string getDescription() override {
        return " Decaf ";
    }
};

class DarkRoast final : public Beverage {
private:
    vector<double> costPrice = {30.0,60.0 ,90.0};
public:
    double cost() override {
        return costPrice[this->getDrinkSize()];
    }
    std::string getDescription() override {
        return " DarkRoast ";
    }
};

// Definitions for all the condiments

class CondimentDecorator : public Beverage {
    protected:
    Beverage *beverage;
    vector<double> costPrice;
    public:
         CondimentDecorator(Beverage *beverage) {
            this->beverage = beverage;
        }
};

class Soy final : public CondimentDecorator {
    vector<double> costPrice = {1.0,2.0 ,3.0};
    public:
    explicit Soy(Beverage *beverage): CondimentDecorator(beverage){
        this->beverage = beverage;
    }


    double cost() override {
        return beverage->cost() + costPrice[this->getDrinkSize()];
    }

    string getDescription() override {
        return beverage->getDescription()+ ", Soy ";
    }
};

class Milk final : public CondimentDecorator {
    vector<double> costPrice = {5.0,10.0 ,15.0};
public:
    explicit Milk(Beverage *beverage): CondimentDecorator(beverage){
        this->beverage = beverage;
    }

    double cost() override {
        return beverage->cost() + costPrice[this->getDrinkSize()];
    }

    string getDescription() override {
        return beverage->getDescription()+ ", Milk ";
    }
};

class Mocha final : public CondimentDecorator {
    vector<double> costPrice = {10.0,20.0 ,30.0};
public:
    explicit Mocha(Beverage *beverage): CondimentDecorator(beverage){
        this->beverage = beverage;
    }

    double cost() override {
        return beverage->cost() + costPrice[this->getDrinkSize()];
    }
    string getDescription() override {
        return beverage->getDescription()+ ", Mocha ";
    }
};

int main() {
    Beverage* beverage = new Expresso();
    beverage->setDrinkSize(drinkSize::LARGE);
    cout << beverage->getDescription() << " $" << beverage->cost() << endl;

    Beverage* beverage2 = new HouseBlend();
    beverage2->setDrinkSize(drinkSize::LARGE);
    beverage2 = new Mocha(beverage2);
    beverage2 = new Mocha(beverage2);

    cout << beverage2->getDescription() << " $" << beverage2->cost() << endl;

    return 0;
}
