#include <iostream>
#include <string>
#include <unordered_map>
#define ll long long
using namespace std;
int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    string str;cin>>str;
    unordered_map<char,ll> hp;
    for(char ch : str) hp[ch]++;
    ll sum = 0;
    for(auto [k,v] : hp){
        if(v>=2) sum+=(v*(v-1))/2;
    }
    cout<<sum;
}