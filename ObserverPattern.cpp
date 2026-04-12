//
// Created by Anmol Dayal Dhiman on 06/04/26.
//

/*
 * For Observer Pattern :
 * Creating a weather Monitoring Application
 * Where there would be 1 weather station and n number of receivers which will be taking the report
 * We will create both push and pull notification systems
 */

#include <algorithm>
#include <iostream>
#include <vector>
#include <memory>
#include <__ostream/basic_ostream.h>
using namespace std;

class Subject;
class Observer;
class DisplayElement;

class WeatherData;

class CurrentConditionDisplay;
class StatisticsDisplay;

// Class subject helps in maintenance of observers
class Subject {
    public:
    virtual ~Subject() = default;
    virtual void registerObserver(Observer* ob)=0;
    virtual void unregisterObserver(Observer* ob)=0;
    virtual void notifyObserver()=0;
};


class Observer {
public:
    virtual ~Observer() = default;
    virtual void update(float temp, float humidity, float pressure) = 0;
};

// All the displays will inherit from the display class and have the display behaviour
class DisplayElement {
public:
    virtual ~DisplayElement()= default;
    virtual void display()=0;
};

class WeatherData: public Subject {
private:
    vector< Observer *> observers;
    float temperature = 0;
    float humidity =0 ;
    float pressure = 0;
    public:
    void registerObserver(Observer* ob) override{
        observers.push_back(ob);
    }
    void unregisterObserver(Observer* ob) override{
        observers.erase(ranges::find(observers, ob));
    }
    void notifyObserver() override{
        for (Observer* ob : observers) {
            //Push Model
            // Calls the update method for all the observer
            ob->update(temperature, humidity, pressure);
        }
    }

    void setMeasurements(float temp, float hum, float p) {
        this->temperature = temp;
        this->humidity = hum;
        this->pressure = p;
    }
};
// All the observer will inherit from the observer class and have the update method
// Syntax of update method is same as here




// Concrete Observers
class CurrentConditionDisplay: public DisplayElement, public Observer {
    private:
    float temperature = 0;
    float humidity = 0;
    float pressure = 0;
    public:
    void update(float temp, float humidity, float pressure) override{
        this->temperature = temp;
        this->humidity = humidity;
        this->pressure = pressure;
    }
    void display() override {
        cout << " currentConditionDisplay:" <<temperature << " " << humidity << " " << pressure << endl;
    }
};

class StatisticsDisplay: public DisplayElement, public Observer {
private:
    float maxTemp = 0;
    float maxHumidity = 0;
    float maxPressure = 0;
public:
    void update(float temp, float humidity, float pressure) override{
        this->maxTemp= max(this->maxTemp,temp);
        this->maxHumidity = max(this->maxHumidity,humidity);
        this->maxPressure = max(this->maxPressure,pressure);
    }
    void display() override {
        cout << " StatisticsDisplay: maxTemp is " <<maxTemp <<
            "  maxHumidity is " << maxHumidity << "  maxPressure is "  << maxPressure << endl;
    }
};

int main() {
    WeatherData weatherData;

    CurrentConditionDisplay currentDisplay;
    StatisticsDisplay statsDisplay;

    weatherData.registerObserver(&currentDisplay);
    weatherData.registerObserver(&statsDisplay);

    weatherData.setMeasurements(30.5, 65, 1013);
    weatherData.notifyObserver();
    currentDisplay.display();
    statsDisplay.display();

    weatherData.setMeasurements(32.0, 70, 1012);
    weatherData.notifyObserver();
    currentDisplay.display();
    statsDisplay.display();
    weatherData.setMeasurements(28.0, 90, 1011);
    weatherData.notifyObserver();

    currentDisplay.display();
    statsDisplay.display();

    return 0;
}