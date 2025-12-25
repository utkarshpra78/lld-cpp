#include <bits/stdc++.h>
using namespace std;

/*
ready
item selected
payment pending
dispensing
maintenance
*/


/*
cash
credit
mobile payment
*/

class up{
    public:
    string name;
    int age;

    up(string name,int age):name(name),age(age){}
};

class upp:public up{
    public:
    upp(string name,int age):up(name,age){
        this->name=10;
    }
};

int main(){
    up* utk=new upp("utk",3);
    cout<<utk->age<<endl;
}