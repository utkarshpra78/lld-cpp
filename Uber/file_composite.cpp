#include <bits/stdc++.h>
using namespace std;

//<<abstract>>
class FileSystemNode{
    public:
    string name;
    map<string,FileSystemNode*>childs;
    // int createdAt;
    // int modifiedAt;


    FileSystemNode(string name):name(name){}

    
    void addChild(string name,FileSystemNode* node){
        childs[name]=node;
    }
    
    bool hasChild(string name){
        return childs.count(name);
    }
    
    FileSystemNode* getChild(string name){
        return childs[name];
    }
    
    bool removeChild(string name){
        if(childs.count(name)==0){
            return 0;
        }
        childs.erase(name);
        return 1;
    }
    
    virtual bool isFile()=0;
    virtual void printPath(int depth){}
};

class File: public FileSystemNode{
    public:
    string content;
    string extension;

    File(string name):FileSystemNode(name){
        extension=getExtension(name);
    }

    string getExtension(string name){
        int sz=name.size();
        string cur="";
        for(int i=sz-1;i>=0;i--){
            if(name[i]=='.'){
                break;
            }
            cur+=name[i];
        }
        reverse(cur.begin(),cur.end());
    }

    bool isFile() override{
        return true;
    }

    void setContent(string content){
        this->content=content;
    }

    void printPath(int depth){
        string cur="";
        for(int i=0;i<depth;i++){
            cur+="  ";
        }
        cout<<cur<<" "<<name<<endl;
    }
};

class Folder: public FileSystemNode{
    public:
    Folder(string name):FileSystemNode(name){}

    bool isFile() override{
        return false;
    }

    void printPath(int depth) override{
        string cur="";
        for(int i=0;i<depth;i++){
            cur+=" ";
        }
        cout<<name<<" "<<endl;
        if(isFile()){
            return;
        }
        for(auto child:childs){
            child.second->printPath(depth+1);
        }
    }
};

class FileSystem{
    public:
    FileSystemNode* root;
    
    FileSystem(){
        this->root=new Folder("/");
    }

    vector<string> spreadPath(string path){
        vector<string>name;
        string cur="";
        int n=path.size();
        for(int i=0;i<n;i++){
            if(path[i]=='/'){
                name.push_back(cur);
                cout<<cur<<endl;
                cur="";
            }else{
                cur+=path[i];
            }
        }
        name.push_back(cur);
        return name;
    }

    bool createPath(string path){
        vector<string>names=spreadPath(path);
        int sz=names.size();
        FileSystemNode* cur=root;

        for(int i=1;i<sz-1;i++){
            if(!cur->hasChild(names[i])){
                FileSystemNode* newFileSystem=new Folder(names[i]);
                cur->addChild(names[i],newFileSystem); 
            }
            FileSystemNode* child=cur->getChild(names[i]);
            cur=child;
        }

        string last=names.back();
        bool isDot=0;
        for(auto it:last){
            if(it=='.'){
                isDot=1;
                break;
            }
        }

        FileSystemNode* newNode;
        if(isDot){
            newNode= new File(last);
        }else{
            newNode=new Folder(last);
        }
        cur->addChild(last,newNode);
        cout<<"path added ->"<<path<<endl;
        return true;
    }

    void display(){
        root->printPath(0);
    }

    FileSystemNode* getNode(string path){
        vector<string>names=spreadPath(path);
        FileSystemNode* cur=root;

        for(int i=1;i<names.size();i++){
            cur=cur->getChild(names[i]);
        }

        return cur;
    }
};

int main() { 
    FileSystem* fs=new FileSystem;
    fs->createPath("/coinbase/crypto/a.cpp");
    fs->createPath("/coinbase/crypto/b.cpp");
    fs->display();
    return 0;
}