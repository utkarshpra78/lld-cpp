#include<bits/stdc++.h>
using namespace std;

enum class VehicleType{
    CAR,
    BIKE,
    TRUCK,
};

class Vehicle{
    public:
    int wheels;
    VehicleType name;
    string start_time;

    Vehicle(int wheel,VehicleType name,string start_time):wheels(wheel),name(name),start_time(start_time){}

};

class Car:public Vehicle{
    public:
    Car(string name,string start_time):Vehicle(4,VehicleType::CAR,start_time){}
};

class Bike:public Vehicle{
    public:
    Bike(string name,string start_time):Vehicle(2,VehicleType::BIKE,start_time){}
};
class Truck:public Vehicle{
    public:
    Truck(string name,string start_time):Vehicle(4,VehicleType::TRUCK,start_time){}
};

class VehicleFactory{
    public:
    VehicleFactory(){}

    Vehicle* getVehicle(VehicleType type,string name,string time){
        if(type==VehicleType::BIKE){
            return new Bike(name,time);
        }else if(type==VehicleType::CAR){
            return new Car(name,time);
        }else{
            return new Truck(name,time);
        }
    }
};

class ParkingSlot{
    public:
    VehicleType type;
    bool isOccupied;

    ParkingSlot(VehicleType type,bool isOccupied):type(type),isOccupied(isOccupied){}

    bool isParkable(VehicleType currentType){
        bool isParkable= currentType==type && !isOccupied;
        return isParkable;
    }
};

class CarParking: public ParkingSlot{
    
    CarParking():ParkingSlot(VehicleType::CAR,0){}
};

class BikeParking: public ParkingSlot{
    
    BikeParking():ParkingSlot(VehicleType::BIKE,0){}
};

class TruckParking: public ParkingSlot{
    
    TruckParking():ParkingSlot(VehicleType::TRUCK,0){}
};




class PaymentStrategy{
    public:
    virtual void pay(int amount)=0;
};

class UPI:public PaymentStrategy{
    public:
    void pay(int amount) override{
        cout<<"paid by the UPI"<<endl;
    }
};

class Cash:public PaymentStrategy{
    public:
    void pay(int amount) override{
        cout<<"paid by the Cash"<<endl;
    }
};

class ParkingLot{
    public:
    vector<ParkingSlot*>slots;

    ParkingLot(vector<ParkingSlot*> slots){
        this->slots=slots;
    }

    vector<int> availableSpots(VehicleType type){
        vector<int>availableSlots;
        int i=0;
        for(auto slot:slots){
            if(slot->isParkable(type)){
                availableSlots.push_back(i);
            }
            i++;
        }
        return availableSlots;
    }

    void parkVehicle(Vehicle* parkVehicle){
        for(auto slot:slots){
            if(slot->isParkable(parkVehicle->name)){
                slot->isOccupied=true;
            }
        }
    }

    void unPark(ParkingSlot slot){
        slot.isOccupied=false;
    }


};

int main(){
    vector<ParkingSlot*>slots;
    slots.push_back(new ParkingSlot(VehicleType::CAR,0));
    slots.push_back(new ParkingSlot(VehicleType::CAR,0));
    slots.push_back(new ParkingSlot(VehicleType::CAR,0));
    slots.push_back(new ParkingSlot(VehicleType::CAR,0));
    slots.push_back(new ParkingSlot(VehicleType::CAR,0));
    slots.push_back(new ParkingSlot(VehicleType::BIKE,0));
    slots.push_back(new ParkingSlot(VehicleType::BIKE,0));
    slots.push_back(new ParkingSlot(VehicleType::BIKE,0));
    slots.push_back(new ParkingSlot(VehicleType::BIKE,0));
    slots.push_back(new ParkingSlot(VehicleType::TRUCK,0));
    slots.push_back(new ParkingSlot(VehicleType::TRUCK,0));
    slots.push_back(new ParkingSlot(VehicleType::TRUCK,0));
    slots.push_back(new ParkingSlot(VehicleType::TRUCK,0));
    slots.push_back(new ParkingSlot(VehicleType::TRUCK,0));

    ParkingLot* parkingLot=new ParkingLot(slots);

    PaymentStrategy* upi=new UPI();
    PaymentStrategy* cash=new Cash();

    VehicleFactory* factory= new VehicleFactory();

    Vehicle* bike=factory->getVehicle(VehicleType::BIKE,"honda","12:34");
    Vehicle* car=factory->getVehicle(VehicleType::CAR,"suzuki","11:22");

    parkingLot->parkVehicle(car);
    parkingLot->parkVehicle(bike);
    vector<int>available=parkingLot->availableSpots(VehicleType::CAR);

    for(auto it:available){
        cout<<it<<" ";
    }cout<<endl;
    cout<<"program ends"<<endl;

}