#include<iostream>
#include<fstream>
#include<vector>
#include<string>
#include<cstdlib>
#include<ctime>
#include<cmath>
#include<filesystem>

using namespace std;
namespace fs=std::filesystem;

struct Pokemon{
    string name;
    int level;
};

string getBasePath(){
    fs::path p=fs::current_path();

    while(p.has_parent_path()){
        if(fs::exists(p/"src")){
            return(p/"src").string()+"/";
        }
        p=p.parent_path();
    }
    return "src/";
}

vector<string> loadVersion(const string& filename){
    vector<string> list;
    ifstream file(filename);

    if(!file.is_open()){
        cout<<"Error opening file: "<<filename<<endl;
        return list;
    }

    string name;
    while(file>>name){
        list.push_back(name);
    }

    return list;
}

vector<Pokemon> loadCaptured(const string& filename){
    vector<Pokemon> list;
    ifstream file(filename);

    if(!file.is_open()) return list;

    string name;
    int level;

    while(file>>name>>level){
        list.push_back({name, level});
    }

    return list;
}

void saveCapture(const string& filename, const vector<Pokemon>& list){
    ofstream file(filename);

    for(const auto& p: list){
        file << p.name << " "<< p.level<<endl;
    }
}

void viewCaptured(const vector<Pokemon>& list){
    if(list.empty()){
        cout<<"\nYou have no Pokemon yet.\n";
        return;
    }

    cout<<"\nYour Pokemon:\n";
    for(const auto& p:list){
        cout<<p.name<<" - Level "<<p.level<<endl;
    }
}

void attemptCapture(vector<string>& versionList, vector<Pokemon>& capturedList){
    if(versionList.empty()){
        cout<<"No Pokemon loaded. \n";
        return;
    }

    string encountered= versionList[rand()% versionList.size()];
    cout<<"\nYou encountered: "<<encountered<<endl;

    int guss;
    cout<<"Guess a number (1-15): ";
    cin>>guss;

    int targer=rand()%15+1;

    cout<<"Targer was: "<<targer<<endl;

    if(abs(guss-targer<=4)){
        cout<<"Capture successful!\n";

        bool found=false;

        for(auto&p:capturedList){
            if(p.name==encountered){
                if(p.level<5) p.level++;
                cout<<p.name<<"Level up tp "<<p.level<<"!\n";
                found=true;
                break;
            }
        }

        if(!found){
            capturedList.push_back({encountered, 1});
            cout <<"New Pokemon added!\n";
        }
    }
    else{
        cout<<"The Pokemon escaped!\n";
    }
}

void tradePokemon(vector<Pokemon>& capturedList, const string& basePath){
    string tradePath=basePath+"trade";

    if(!fs::exists(tradePath)){
        cout<<"No Pokemon to trade with.\n";
        return;
    }

    vector<string> files;

    for(const auto& entry: fs::directory_iterator(tradePath)){
        files.push_back(entry.path().string());
    }

    if(files.empty()){
        cout<<"No Pokemon to trade with.\n";
        return;
    }

    cout<<"\nTrade Files:\n";
    for(int i=0;i<files.size();i++){
        cout<<i<<": "<<files[i]<<endl;
    }

    int choic;
    cout<<"Select file: ";
    cin>>choic;

    if(choic<0||choic>=files.size()) return;

    vector<Pokemon> friendList=loadCaptured(files[choic]);

    if(capturedList.empty()||friendList.empty()){
        cout<<"Battle cannot happen.\n";
        return;

    }

    cout<<"\nYour Pokemon\n";
    for(int i; i<capturedList.size();i++){
        cout<<i<<": "<<capturedList[i].name<<" (LV "<<capturedList[i].level<<")\n";

    }
    int myPick;
    cout<<"CHoose YOur Pokemon: ";
    cin>>myPick;

    cout<<"\nOpponment Pokemon: \n";
    for(int i; i<friendList.size();i++){
        cout<<i<<": "<<friendList[i].name<<" (LV "<<friendList[i].level<<")\n";

    }
    int theirPick;
    cout<<"Choose oppenent Pokemon: ";
    cin>>theirPick;

    int myPower=capturedList[myPick].level+(rand()%6);
    int theirPower=friendList[theirPick].level+(rand()%6);

    cout<<"\n Battle Result:\n";
    cout<<"You: "<<myPower<<" vs Them "<<theirPower<<endl;

    if(myPower>=theirPower){
        cout<<"You winand obtion "<<friendList[theirPick].name<<"!\n";

        bool found=false;

        for(auto& p: capturedList){
            if(p.name==friendList[theirPick].name){
                if(p.level<5) p.level++;
                found=true;
                break;
            }
        }
        if(!found){
            capturedList.push_back({friendList[theirPick].name,1});
        }
    }
    else{
        cout<<"You lose the battle.\n";
    }
}

int main(){
    srand(time(0));

    string base=getBasePath();

    cout<<"Choose version (red/blue): ";
    string version;
    cin>>version;

    string versionFile=
        (version=="red") ?base+"rred.txt":base+"blue.txt";

    vector<string> versionList=loadVersion(versionFile);
    vector<Pokemon>capturrdList=loadCaptured(base+"captured.txt");

    int choic;

    do{
        cout<<"\n\n1. Capture Pokemon";
        cout<<"\n2. View Pokwmon";
        cout<<"\n3. Trade Pokemon";
        cout<<"\n4. Exit";
        cin>>choic;
        if(choic==1){
            attemptCapture(versionList, capturrdList);
            saveCapture(base="captured.txt",capturrdList);

        }else if(choic==2){
        viewCaptured(capturrdList);
        }else if(choic==3){
            tradePokemon(capturrdList,base);
            saveCapture(base+"captured.txt", capturrdList);
        }
      }  while(choic!=4);
    
        return 0;
    

}