#include <bits/stdc++.h>
using namespace std;

/*
enum Cartype{
  -NormalCar
  -LuxuryCar
  -SUVCar
}
abstarct Car
  -NormalCar
  -LuxuryCar
  -SUVCar

abstract Store
   -List of Car
   -location

JamshedpurStore: public Store

abstract Payment
   pay(int amonunt)

   -UPI
   -CASH
   -CreditCard

Location{
  int long;
  int latit
}

class Booking{
  User user
  Car car
  start time;
  end time;
  paymentStrategy
}

class StoreManger -signleton
   vector<store>stores;
   map<user,set<Booking>>bookings;
   -bookCar(User user,carType type,location loc,PayemtStategy UPI){
    for(auto it:stores){
        if(it.location==location){
            new Booking(user,it,currentTime,paymentStrategy)
            booking.add({user})
            }
            }
            }

            */
enum CarType{
    ECONOMY,
    LUXURY
};

enum class VehicleStatus {
    AVAILABLE,
    RESERVED,
    RENTED,
    MAINTENANCE,
    OUT_OF_SERVICE
};

class Car{
    public:
    string name;
    CarType type;
    int numberPlate;
    VehicleStatus status;

    Car(string name,CarType type,int numberplate){
        this->name=name;
        this->type=type;
        this->numberPlate=numberPlate;
    }
};

class Economycar:public Car{

    public:
    static int cur;
    Economycar(string name):Car(name,CarType::ECONOMY,cur){cur++;}
};

int Economycar::cur=1;

class Luxurycar:public Car{

    public:
    static int cur;
    Luxurycar(string name):Car(name,CarType::LUXURY,cur){cur++;}
};

int Economycar::cur=1;

class VehicleFactory{
    public:
    Car* getCar(CarType type,string name){
        if(CarType::ECONOMY==type){
            return new Economycar(name);
        }else if(CarType::LUXURY==type){
            return new Luxurycar(name);
        }
    }
};


enum class ReservationStatus {
    PENDING,
    CONFIRMED,
    IN_PROGRESS,
    COMPLETED,
    CANCELED
};

class CarStore{
    public:
    map<int,Car*>cars;
    string loc;
    CarStore(string loc):loc(loc){};
    void AddCar(Car* car){
        cars[car->numberPlate]=car;
    }
};

class MumbaiStore:public CarStore{

};




int main(){

}