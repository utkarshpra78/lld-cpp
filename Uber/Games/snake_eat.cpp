#include<bits/stdc++.h>
using namespace std;

class Board{
    private:
    static Board* instance;
    vector<vector<int>>board;

    Board(int n,int m){
        board.resize(n,vector<int>(m));
    }
    
    public:
    static Board* getInstance(int row,int col){
        if(instance==NULL){
            instance=new Board(row,col);
        }
        return instance;
    }
    vector<vector<int>> getBoard(){
        return board;
    }
};
Board* Board::instance=NULL;

class Snake{
    deque<pair<int,int>>dq;

};

class MovementStrategy{

    public:
    virtual pair<int,int> getNextDirection(pair<int,int>curHead,string directtion)=0;
};

class AIMovement: public MovementStrategy{
    public:
    pair<int,int> getNextDirection(pair<int,int>curhead,string direction) override{
        int row=curhead.first;
        int col=curhead.second;
        char ch=direction[0];
        switch(ch){
            case 'U':
                return {row-1,col};
            case 'D':
                return {row+1,col};
            case 'L':
                return {row,col-1};
            case 'R':
                return {row,col+1};
            default:
               return {row,col};
        }
    }
};

class HumanMovement: public MovementStrategy{
    public:
    pair<int,int> getNextDirection(pair<int,int>curhead,string direction) override{
        int row=curhead.first;
        int col=curhead.second;
        char ch=direction[0];
        vector<int> dr={-1,1,0,0};
        vector<int> dc={0,0,-1,1};
        int num= int((rand()*10))%4;
        return {row+dr[num],col+dc[num]};
    }
};

enum class FoodType{
    NORMAL,
    BONUS
};

class FoodItem{
    public:
    int row;
    int col;
    int point;

    FoodItem(int row,int col):row(row),col(col){}
};

class NormalFood:public FoodItem{
    public:
    NormalFood(int row,int col):FoodItem(row,col){
        this->point=1;
    }
};

class BonusFood:public FoodItem{
    public:
    BonusFood(int row,int col):FoodItem(row,col){
        this->point=3;
    }
};

class FoodFactory{
    public:
    FoodItem* getFoodItem(FoodType type,int row,int col){
        if(type==FoodType::BONUS){
            return new BonusFood(row,col);
        }else if(type==FoodType::NORMAL){
            return new NormalFood(row,col);
        }
    }
};

class SnakeGame{
    
};

int main(){
    
}