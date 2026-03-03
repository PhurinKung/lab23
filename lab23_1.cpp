#include<iostream>
#include<fstream>
#include<vector>
#include<string>
#include<cstdlib>

using namespace std;

char score2grade(int score){
    if(score >= 80) return 'A';
    if(score >= 70) return 'B';
    if(score >= 60) return 'C';
    if(score >= 50) return 'D';
    else return 'F';
}

string toUpperStr(string x){
    string y = x;
    for(unsigned i = 0; i < x.size();i++) y[i] = toupper(x[i]);
    return y;
}

void importDataFromFile(string &filename, vector<string> &names, vector<int> &scores, vector<char> &grades){
    ifstream source(filename);
    string textline;
    while(getline(source, textline)){
        char format[] ="%[^:]:%d %d %d";
        char name[100];
        int a,b,c;
        sscanf(textline.c_str(), format, name, &a, &b, &c);
        int totalscore = a+b+c;
        names.push_back(name);
        scores.push_back(totalscore);
        grades.push_back(score2grade(totalscore));
    }
}

void getCommand(string &command, string &key){
    cout << "Please input your command:\n";
    char format[] ="%s %[^\n]";
    string str;
    getline(cin, str);
    char t[100], k[100];
    sscanf(str.c_str(), format, t, k);
    command = toUpperStr(t);
    key = k;
}

void searchName(vector<string> &names, vector<int> &scores, vector<char> &grades, string key){
    int i = 0;
    bool found = 0;
    cout << "---------------------------------\n";
    for(string name : names){
        string temp = toUpperStr(name);
        if(temp==key){
            printf("%s's score = %d\n", name.c_str(), scores[i]);
            printf("%s's grade = %c\n", name.c_str(), grades[i]);
            found = true;
            break;
        }
        i++;
    }
    if(!found) cout << "Cannot found.\n";
    cout << "---------------------------------\n";
}

void searchGrade(vector<string> &names, vector<int> &scores, vector<char> &grades, string key){
    cout << "---------------------------------\n";
    bool found = 0;
    for(int i=0;i<(int)names.size();i++){
        if(grades[i]==key[0]){
            printf("%s (%d)\n", names[i].c_str(), scores[i]);
            found = true;
        }
    }
    if(!found) cout << "Cannot found.\n";
    cout << "---------------------------------\n";
}

int main(){
    string filename = "name_score.txt";
    vector<string> names;
    vector<int> scores;
    vector<char> grades; 
    importDataFromFile(filename, names, scores, grades);
    
    do{
        string command, key;
        getCommand(command,key);
        command = toUpperStr(command);
        key = toUpperStr(key);
        if(command == "EXIT") break;
        else if(command == "GRADE") searchGrade(names, scores, grades, key);
        else if(command == "NAME") searchName(names, scores, grades, key);
        else{
            cout << "---------------------------------\n";
            cout << "Invalid command.\n";
            cout << "---------------------------------\n";
        }
    }while(true);
    
    return 0;
}
