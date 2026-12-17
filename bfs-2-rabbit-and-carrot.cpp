#include <iostream>
#include <vector>
#include <queue>
#include <string>
#include <utility>
#define ll long long
using namespace std;

int diff[] = {0, 1, 0, -1, 0};

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int R,C;cin>>R>>C;
    string s;
    getline(cin, s);
    vector<vector<char>> grid(R, vector<char>(C));
    int rr = 0, rc = 0, cr = 0, cc = 0;
    for(int i=0;i<R;i++){
        getline(cin, s);
        int j = 0;
        for(char ch : s){
            if(ch == ' ') grid[i][j++] = ch;
            if(ch == 'R'){
                rr = i; rc = j;
            }
            if(ch == 'C'){
                cr = i; cc = j;
            }
        }
    }
    queue<pair<int,int>> q;
    q.push({rr, rc});
    grid[rr][rc] = 1;
    int steps = -1;
    while(!q.empty()){
        steps++;
        int size = q.size();
        for(int i=0;i<size;i++){
            auto [r, c] = q.front();
            q.pop();
            if(r == cr && c == cc){
                cout<<steps<<endl;
                return 0;
            }
            for(int k=0;k<4;k++){
                int ar = r + diff[k];
                int ac = c + diff[k+1];
                if(ar >= 0 && ar < R && ac >= 0 && ac < C && grid[ar][ac] != 1){
                    grid[ar][ac] = 1;
                    q.push({ar, ac});
                }
            }
        }
    }
    cout<<-1<<endl;
}