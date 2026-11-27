
#include <iostream>
using namespace std;

class Base
{
public:
    static int people_on_base;
    static int vehicles_on_base;
    static double petrol_on_base;
    static double goods_on_base;
};

int Base::people_on_base = 100;
int Base::vehicles_on_base = 0;
double Base::petrol_on_base = 1000;
double Base::goods_on_base = 500;

class Vehicle
{
protected:
    double petrol;
    double maxPetrol;

public:
    Vehicle(double petrol, double maxPetrol)
    {
        this->petrol = petrol;
        this->maxPetrol = maxPetrol;
    }

    double getTankVolume()
    {
        return maxPetrol;
    }

    double getPetrolAmount()
    {
        return petrol;
    }

    virtual void arrive()
    {
        Base::vehicles_on_base++;
        Base::people_on_base++;
        cout << "Транспорт прибыл" << endl;
    }

    virtual bool leave()
    {
        double needed = maxPetrol - petrol;

        if (Base::petrol_on_base < needed || Base::people_on_base < 1)
        {
            cout << "Транспорт не может покинуть" << endl;
            return false;
        }

        Base::petrol_on_base -= needed;
        petrol = maxPetrol;

        Base::vehicles_on_base--;
        Base::people_on_base--;

        cout << "Транспорт покинул" << endl;
        return true;
    }

    virtual ~Vehicle() {}
};

class Bus : public Vehicle
{
private:
    int people;
    int maxPeople;

public:
    Bus(int people, int maxPeople, double petrol, double maxPetrol)
        : Vehicle(petrol, maxPetrol)
    {
        this->people = people;
        this->maxPeople = maxPeople;
    }

    int getPeopleCount()
    {
        return people;
    }

    int getMaxPeople()
    {
        return maxPeople;
    }

    void arrive() override
    {
        Vehicle::arrive();

        Base::people_on_base += people;

        cout << "Автобус прибыл. Пассажиров вышло: "
            << people << endl;

        people = 0;
    }

    bool leave() override
    {
        if (!Vehicle::leave())
            return false;

        int freePlaces = maxPeople;
        int availablePeople = Base::people_on_base;

        people = freePlaces;

        if (people > availablePeople)
            people = availablePeople;

        Base::people_on_base -= people;

        cout << "Автобус уехал. Пассажиров: "
            << people << endl;

        return true;
    }
};

class Truck : public Vehicle
{
private:
    double load;
    double maxLoad;

public:
    Truck(double load, double maxLoad, double petrol, double maxPetrol)
        : Vehicle(petrol, maxPetrol)
    {
        this->load = load;
        this->maxLoad = maxLoad;
    }

    double getCurrentLoad()
    {
        return load;
    }

    double getMaxLoad()
    {
        return maxLoad;
    }

    void arrive() override
    {
        Vehicle::arrive();

        Base::goods_on_base += load;

        cout << "Грузовик прибыл. Выгружено товаров: "
            << load << endl;

        load = 0;
    }

    bool leave() override
    {
        if (!Vehicle::leave())
            return false;

        load = maxLoad;

        if (load > Base::goods_on_base)
            load = Base::goods_on_base;

        Base::goods_on_base -= load;

        cout << "Грузовик уехал. Загружено товаров: "
            << load << endl;

        return true;
    }
};

int main()
{
    Bus bus(10, 30, 20, 100);
    Truck truck(50, 200, 30, 150);

    Vehicle* vehicles[2];

    vehicles[0] = &bus;
    vehicles[1] = &truck;

    cout << "Начальное состояние базы:" << endl;
    cout << "Людей: " << Base::people_on_base << endl;
    cout << "Транспорта: " << Base::vehicles_on_base << endl;
    cout << "Топлива: " << Base::petrol_on_base << endl;
    cout << "Товаров: " << Base::goods_on_base << endl;

    cout << "\nПрибытие транспорта:" << endl;

    vehicles[0]->arrive();
    vehicles[1]->arrive();

    cout << "\nОтправление транспорта:" << endl;

    vehicles[0]->leave();
    vehicles[1]->leave();

    cout << "\nИтоговое состояние базы:" << endl;
    cout << "Людей: " << Base::people_on_base << endl;
    cout << "Транспорта: " << Base::vehicles_on_base << endl;
    cout << "Топлива: " << Base::petrol_on_base << endl;
    cout << "Товаров: " << Base::goods_on_base << endl;

    return 0;
}