#include <iostream>
using namespace std;

//<<abstract>>
class Ipizza{
    public:
    virtual int getPrice()=0;
    virtual ~Ipizza()=0;
};

class Pizza: public Ipizza{
    private:
    int price=0;
    public:
    int getPrice() override {
        return price;
    }
    int fakePrice(){
        return 10000;
    }
};

//<<Abstract>>
class PizzaDecorator{
    public: 
    Ipizza* pizza;
    virtual int getPrice()=0;
};

class ChessTopping:public PizzaDecorator{
    public:
    int getPrice() override{
        int curVal=pizza->getPrice();
        return (curVal)*0.3+curVal+100;
    }
};



int main() {
    Ipizza* current=new Pizza();
    cout << "Hello World";

    return 0;
}