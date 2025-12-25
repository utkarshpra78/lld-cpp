#include<bits/stdc++.h>
using namespace std;

enum class ProductType{ 
    ELECTRONICS,
    CLOTHES,
};

class Product{
    public:
    int id;
    int quantity;
    string name;
    int price;
    int threshold;


    Product(int id,string name,int quantity,int price,int threshold):id(id),name(name),quantity(quantity),price(price),threshold(threshold){}
};

class ElectronicProduct: public Product{
    public:
    ElectronicProduct(int id,string name,int quantity,int price,int threshold):Product(id,name,quantity,price,threshold){}
};

class ClothProduct: public Product{
    public:
    ClothProduct(int id,string name,int quantity,int price,int threshold):Product(id,name,quantity,price,threshold){}
};

class FactoryProduct{

    public:
    int static cur;
    Product* getProduct(ProductType type,string name,int price,int quantity,int threshold){
        if(type==ProductType::CLOTHES){
            cur++;
            return new ClothProduct(cur,name,quantity,price,threshold);
        }else if(type==ProductType::ELECTRONICS){
            cur++;
            return new ElectronicProduct(cur,name,quantity,price,threshold);
        }else{
            cout<<"Invalid product type"<<endl;
        }
    }
};

int FactoryProduct::cur=0;

class ProductFillStartegy{
    
}

class Warehouse{
    vector<Product*>products;


}

int main(){
    
}