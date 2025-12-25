#include<bits/stdc++.h>
using namespace std;
class Restaurant;

enum class DeviceType{
    APPLE,
    BANANA,
    MANGO
};

class Icheck{
    public:
    virtual ~Icheck(){}
    virtual void PlaySong(string name)=0;
};

class Conc:public Icheck{
    void PlaySong (string name) override{
        cout<<name<<" "<<endl;
    }
};

class FoodItem{
    private:
    string id; 
    Restaurant rest;
    int Totrating;
    int numOrder;
    Restaurant rest;

    public:
    FoodItem(){}
    FoodItem(string id):id(id){}

};

class Order{
    private:
    string id;
    string restaurantId;
    string foodItemId;
    int rating;

    public:
    Order(string id,string restaurantId,string foodItemId):id(id),restaurantId(restaurantId),foodItemId(foodItemId){}

    void rateOrder(int rating){
        this->rating=rating;
    }

    string getrestId(){
        return restaurantId;
    }

    string getFoodId(){
        return foodItemId;
    }
};

class Restaurant{
    private:
    string id; 
    int totalRating=0;
    int totalOrder=0;
    map<string,FoodItem*>foods;

    public:
    
    Restaurant(string id):id(id){}
    void increaseOrder(){
        totalOrder++;
    }

    void addFoodItem(string id){
        foods[id]=new FoodItem(id);
    }

    string getId(){
        return id;
    }

    void addRating(int rating){
        totalRating+=rating;
    }

    double ratingOfRest(){
        double value=double(totalRating/totalOrder);
        return ceil(value*100)/100;
    }

};
// int Restaurant::totalRating=0;
// int Restaurant::totalOrder=0;

class zomato{
    map<string,Restaurant*>restaurants;
    map<string,Order*>orders;
    map<string,set<string>>RestaurantMenu;
    map<pair<Restaurant*,string>,pair<int,int>>foodRating;

    
    struct cmp1{
        bool operator()(Restaurant* r1,Restaurant* r2){
            return r1->ratingOfRest() > r2->ratingOfRest();
        }
    };

    struct cmp2{
        bool operator()(Restaurant* r1,Restaurant* r2){

        }
    };

    //food order, restaurant order
    set<Restaurant*,cmp1>bestRest;  
    map<string,set<Restaurant,cmp2>>bestRestFood;
    void orderFood(string orderId,string resturantId,string foodItemId){
        if(restaurants.count(resturantId)==0){
            restaurants[resturantId]=new Restaurant(resturantId);
        }
        RestaurantMenu[resturantId].insert(foodItemId);
        Order* curOrder=new Order(orderId,resturantId,foodItemId);
        orders[orderId]=curOrder;
    }

    void rateOrder(string orderId,int rating){
        Order* curOrder=orders[orderId];
        curOrder->rateOrder(rating);
        Restaurant* rest=restaurants[curOrder->getrestId()];
        bestRest.erase(bestRest.find(rest));
        rest->addRating(rating);
        rest->increaseOrder();
        bestRest.insert(rest);
        pair<int,int>p=foodRating[{rest,orders[orderId]->getFoodId()}];
        foodRating[{rest,orders[orderId]->getFoodId()}]={p.first+1,p.second+rating};
    }

    vector<string> getTopRestByFood(string foodId){
        
        for(auto it:RestaurantMenu){

        }
    }
    
    vector<string> getTopRest(){
        vector<string>rest;
        int k=5;
        auto it=bestRest.begin();
        for(;it!=bestRest.end() && k>0;k--,it++){
            rest.push_back((*it)->getId());
        }
    
        for(auto it:rest){
            cout<<it<<" "<<endl;
        }
        return rest;
    }
};

int main(){
    Zomato sol=new Zomato();

    sol.orderFood("order-0", "restaurant-0", "food-1");
    sol.rateOrder("order-0", 3);

    sol.orderFood("order-1", "restaurant-2", "food-0");
    sol.rateOrder("order-1", 1);

    sol.orderFood("order-2", "restaurant-1", "food-0");
    sol.rateOrder("order-2", 3);

    sol.orderFood("order-3", "restaurant-2", "food-0");
    sol.rateOrder("order-3", 5);

    sol.orderFood("order-4", "restaurant-0", "food-0");
    sol.rateOrder("order-4", 3);

    sol.orderFood("order-5", "restaurant-1", "food-0");
    sol.rateOrder("order-5", 4);

    sol.orderFood("order-6", "restaurant-0", "food-1");
    sol.rateOrder("order-6", 2);

    sol.orderFood("order-7", "restaurant-0", "food-1");
    sol.rateOrder("order-7", 2);

    sol.orderFood("order-8", "restaurant-1", "food-0");
    sol.rateOrder("order-8", 2);

    sol.orderFood("order-9", "restaurant-1", "food-0");
    sol.rateOrder("order-9", 4);

    auto topFood0 = sol.getTopRestaurantsByFood("food-0");
    helper.log("Top restaurants for food-0:");
    for (auto &r : topFood0) helper.log("  " + r);

    auto topFood1 = sol.getTopRestaurantsByFood("food-1");
    helper.log("Top restaurants for food-1:");
    for (auto &r : topFood1) helper.log("  " + r);

    auto topRest = sol.getTopRatedRestaurants();
    helper.log("Top rated restaurants overall:");
    for (auto &r : topRest) helper.log("  " + r);

    return 0;
}