#include<iostream>
#include<string>
using namespace std;

string XORoperation(string a,string b){

    string result="";
    for(int i=1;i<b.length();i++){

        if(a[i]==b[i]){
            result+='0';
        }
        else{
            result+='1';
        }
    }
    return result;
}

string mod2div(string data,string divisor){

    int n=divisor.length();
    string temp=data.substr(0,n);

    for(int i=n;i<data.length();i++){
        if(temp[0]=='1'){
            temp=XORoperation(divisor,temp);
        }
        else{
            temp=XORoperation(string(n,'0'),temp);
        }
        temp+=data[i];
    }

    if(temp[0]=='1'){
        temp=XORoperation(divisor,temp);
    }
    else{
        temp=XORoperation(string(n,'0'),temp);
    }
    return temp;
}

int main(){
    string data,divisor,received;

    cout<<"Enter data bits:";
    cin>>data;

    cout<<"Enter generated bits:";
    cin>>divisor;

    string appended=data+string(divisor.length()-1,'0');

    string remainder=mod2div(appended,divisor);

    string transmitted=data+remainder;

    cout<<"CRC remainder:"<<remainder<<endl;
    cout<<"Tansmitteed data:"<<transmitted<<endl;

    cout<<"Enetr received data:";
    cin>>received;

    string check=mod2div(received,divisor);

    if(check.find('1')!=string::npos){
        cout<<"Errro detected"<<endl;
    }
    else{
        cout<<"No Error"<<endl;
    }
    return 0;
}


