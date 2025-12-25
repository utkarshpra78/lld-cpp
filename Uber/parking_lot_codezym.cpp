#include <bits/stdc++.h>
using namespace std;

enum class VehicleType{
    TWOWHEELER,
    FOURWHEELER,
    INACTIVE,
};

class Spot{
    public:
    string spotId;
    // florr-row-column
    VehicleType type;
    bool isOccupied;
    Spot(int floor,int row,int col,VehicleType type):type(type){
        this->spotId=to_string(floor)+"-"+to_string(row)+"+"+to_string(col);
        isOccupied=0;
    }

    void makeOccupied(){
        isOccupied=1;
    }

    bool checkOccupied(){
        return isOccupied;
    }
};

class TwoWheeler:public Spot{
    public:
    TwoWheeler(int floor,int row,int col):Spot(floor,row,col,VehicleType::TWOWHEELER){}
};
class FourWheeler:public Spot{
    public:
    FourWheeler(int floor,int row,int col):Spot(floor,row,col,VehicleType::FOURWHEELER){}
};
class InactiveSpot:public Spot{
    public:
    InactiveSpot(int floor,int row,int col):Spot(floor,row,col,VehicleType::INACTIVE){}
};

//factory design pattern
class VehicleSpotFactory{
    public:
    Spot* getSpot(int floor,int row,int col,VehicleType type){
        if(type==VehicleType::FOURWHEELER){
            return new FourWheeler(floor,row,col);
        }else if(type==VehicleType::TWOWHEELER){
            return new TwoWheeler(floor,row,col);
        }else{
            return new InactiveSpot(floor,row,col);
        }
    }
};

//startegy
//abstract
class ParkignStrategy{

    public:
    virtual Spot* park(vector<vector<vector<Spot*>>>spots,VehicleType type){};
};

class ZeroParkingStrategy:public ParkignStrategy{
    public:
    Spot* park(vector<vector<vector<Spot*>>>spots,VehicleType type){
        int floor=spots.size();
        int row=spots[0].size();
        int col=spots[0][0].size();

        for(int i=0;i<floor;i++){
            for(int j=0;j<row;j++){
                for(int k=0;k<col;k++){
                    Spot* temp=spots[i][j][k];
                    if(temp->isOccupied==0 && temp->type==type){
                        return temp;
                    }
                }
            }
        }
    }
};

class OneParkingStrategy:public ParkignStrategy{
    public:
    Spot* park(vector<vector<vector<Spot*>>>spots,VehicleType type){
        int floor=spots.size();
        int row=spots[0].size();
        int col=spots[0][0].size();
        
        int maxEmptySpotFloor=0;
        int bestFloor=-1;
        for(int i=0;i<floor;i++){
            int freeSpace=0;
            for(int j=0;j<row;j++){
                for(int k=0;k<col;k++){
                    Spot* temp=spots[i][j][k];
                    if(temp->isOccupied==0 && temp->type==type){
                        freeSpace++;
                    }
                }
            }
            if(freeSpace>maxEmptySpotFloor){
                maxEmptySpotFloor=freeSpace;
                bestFloor=i;
            }
        }

        for(int j=0;j<row;j++){
            for(int k=0;k<col;k++){
                Spot* temp=spots[bestFloor][j][k];
                if(temp->isOccupied==0 && temp->type==type){
                    return temp;
                }
            }
        }

        return nullptr;
    }
};






class Helper{

    vector<vector<vector<Spot*>>>parkingSpots;
    VehicleSpotFactory* factory=new VehicleSpotFactory();
    int floor,row,col;
    ParkignStrategy* strategy;
    /*
    i->floor
    j,k->grid
    */
    Helper(vector<vector<vector<int>>>spots){
        floor=spots.size();
        row=spots[0].size();
        col=spots[0][0].size();
        parkingSpots.resize(floor,vector<vector<Spot*>>(row,vector<Spot*>(col)));
        for(int i=0;i<floor;i++){
            for(int j=0;j<row;j++){
                for(int k=0;k<col;k++){
                    if(spots[i][j][k]==4){
                        parkingSpots[i][j][k]=factory->getSpot(i,j,k,VehicleType::FOURWHEELER);
                    }else if(spots[i][j][k]==2){
                        parkingSpots[i][j][k]=factory->getSpot(i,j,k,VehicleType::TWOWHEELER);
                    }else{
                        parkingSpots[i][j][k]=factory->getSpot(i,j,k,VehicleType::INACTIVE);
                    }
                }
            }
        }
    }

    VehicleType convertType(int type){
        if(type==2){
            return VehicleType::TWOWHEELER;
        }else if(type==4){
            return VehicleType::FOURWHEELER;
        }else{
            return VehicleType::INACTIVE;
        }
    }

    string park(int vehicleType, string vehicleNumber, string ticketId, int parkingStrategy){
        if(parkingStrategy==0){
            strategy=new ZeroParkingStrategy();
        }
        if(parkingStrategy==1){
            strategy=new OneParkingStrategy();
        }

        Spot* currentSpot = strategy->park(parkingSpots,convertType(vehicleType));
        if(currentSpot!=nullptr){
            currentSpot->makeOccupied();
        }
        return currentSpot->spotId;
    }


};

int main(){

}