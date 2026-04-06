//
// Created by Anmol Dayal Dhiman on 30/03/26.
//

// Creating a class for Strategy pattern with all the comments
// Create the class diagram for the same.
// Write the tests as well for the same.
// Upload every thing to the git and

// Forward Declare all the classes

#include <iostream>
#include <string>
#include <__ostream/basic_ostream.h>

using namespace std;

// Duck Classes
class Duck;
class ModelDuck;
class MallardDuck;
class RedHeadDuck;

// Create separate behaviours for the duck as there are changing for each and every duck.
// Duck Behaviour Classes
// Each of these behaviours can have their own sub classes
class FlyBehaviour;
class QuackBehaviour;

// Behaviours
class FlyBehaviour {
    public:
    virtual void fly() =0;
    virtual ~FlyBehaviour() = default;
};

// Concrete Fly Behaviours

class FlyWithWings final: public FlyBehaviour {
    public:
    void fly() override {
        std::cout << "FlyWithWings" << std::endl;
    }
};

class FlyNoWay final : public FlyBehaviour {
public:
    void fly() override {
        std::cout << "FlyNoWay" << std::endl;
    }
};

class QuackBehaviour {
    public:
    virtual void quack() = 0;
    virtual ~QuackBehaviour() = default;
};

// Concrete Quack Behaviors
class Quack final : public QuackBehaviour {
public:
    void quack() override {
        std::cout << "Quack!" << std::endl;
    }
};

class MuteQuack final: public QuackBehaviour {
public:
    void quack() override {
        std::cout << "<< Silence >>" << std::endl;
    }
};

//==============================

class Duck {

    protected:
        std::unique_ptr<FlyBehaviour> flyBehaviour;
        std::unique_ptr<QuackBehaviour> quackBehaviour;

    public:
    virtual ~Duck() = default;

    void performQuack() const {
        quackBehaviour->quack();
    }

    void performFly() const {
        flyBehaviour->fly();
    }

    void setFlyBehaviour(std::unique_ptr<FlyBehaviour> flyBehaviour) {
        this->flyBehaviour = std::move(flyBehaviour);
    }

    void setQuackBehaviour(std::unique_ptr<QuackBehaviour> quackBehaviour) {
        this->quackBehaviour = std::move(quackBehaviour);
    }

    void swim(){
        std::cout << "This duck can Swim" << std::endl;
    }

    virtual void display() = 0;
};


// Concrete Ducks implementations
class MallardDuck final: public Duck {
public:
    MallardDuck() {
        flyBehaviour = make_unique<FlyWithWings>();
        quackBehaviour = make_unique<Quack>();
    }

    void display() override {
        std::cout << "I'm a real Mallard duck" << std::endl;
    }
};

class ModelDuck final: public Duck {
public:
    ModelDuck() {
        flyBehaviour = make_unique<FlyNoWay>();
        quackBehaviour = make_unique<Quack>();
    }

    void display() override {
        cout << "I'm a model duck" << endl;
    }
};


// Use this in main function when writing the code
// int main() {
//     Duck* mallard = new MallardDuck();
//     mallard->display();
//     mallard->performFly();
//     mallard->performQuack();
//
//     cout << "----" << endl;
//
//     Duck* model = new ModelDuck();
//     model->display();
//     model->performFly();
//
//     // Change behavior at runtime
//     model->setFlyBehaviour(make_unique<FlyWithWings>());
//     model->performFly();
//
//     delete mallard;
//     delete model;
//
//     return 0;
// }
