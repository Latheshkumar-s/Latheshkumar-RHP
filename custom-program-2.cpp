#include <iostream>
#include <cctype>
#include <unordered_map>
using namespace std;
bool isVowel(char ch){
    ch=tolower(ch);
    if(ch == 'a' || ch == 'e' || ch == 'i' || ch == 'o' || ch == 'u') return true;
    return false;
}
bool isConsonent(char ch){
    ch = tolower(ch);
    if(ch>='a' && ch<='z') return true;
    return false;
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    unordered_map<int,int> m;
    int ctr;
    string s; cin>>s;
    int maxLen = 0;
    m[0] = -1;
    for(int i=0;i<s.length();i++){
        if(isVowel(s[i])) ctr++;
        else if(isConsonent(s[i])) ctr--;
        if(m.find(ctr) != m.end()) maxLen=max(maxLen, i-m[ctr]);
        else m[ctr] = i;
    }
    cout<<maxLen<<endl;
}