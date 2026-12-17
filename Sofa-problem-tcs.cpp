#include <iostream>
#include <vector>
#include <queue>
#include <array>
#define ll long long
using namespace std;

int diff[4][4] = {{1,0,1,0},{-1,0,-1,0},{0,1,0,1},{0,-1,0,-1}};

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n,m;cin>>n>>m;
    int flag = 0;
    vector<vector<char>> grid(n, vector<char>(m));
    for(int i=0;i<n;i++){
        for(int j=0;j<m;j++){
            cin>>grid[i][j];
        }
    }
    vector<vector<vector<vector<bool>>>> visited(n, vector<vector<vector<bool>>>(m, vector<vector<bool>>(n, vector<bool>(m, false))));
    queue<array<int,5>> q;
    array<int,5> s = {0,0,0,0,0};
    bool found = false;
    for(int i=0;i<n && !found;i++){
        for(int j=0;j<m;j++){
            if(grid[i][j] == 's'){
                if(i+1<n && grid[i+1][j] == 's'){
                    s = {i, j, i+1, j, 0};
                }else{
                    s = {i, j, i, j+1, 0};
                }
                found = true;
                break;
            }
        }
    }
    visited[s[0]][s[1]][s[2]][s[3]] = true;
    q.push(s);
    while(!q.empty()){
        auto [fr, fc, sr, sc, count] = q.front();
        q.pop();
        if(grid[fr][fc] == 'S' && grid[sr][sc] == 'S'){
            cout<<count<<endl;
            flag++;
            return 0;
        }
        for(int i=0;i<4;i++){
            int far = fr + diff[i][0];
            int fac = fc + diff[i][1];
            int sar = sr + diff[i][2];
            int sac = sc + diff[i][3];
            if(far<n && far>=0 && fac<m && fac>=0 && sar<n && sar>=0 && sac<m && sac>=0 && grid[far][fac]!='H' && grid[sar][sac]!='H'){
                if(!visited[far][fac][sar][sac]){
                    visited[far][fac][sar][sac] = true;
                    q.push({far, fac, sar, sac, count + 1});
                }
            }
        }
        for(int i=0;i<2;i++){
            int pr = i == 0 ? fr : sr;
            int pc = i == 0 ? fc : sc;
            int orr = i == 0 ? sr : fr;
            int occ = i == 0 ? sc : fc;
            int dr = orr - pr, dc = occ - pc;
            int perp[2][2] = {{-dc, dr}, {dc, -dr}};
            for(auto& p : perp){
                int nr = pr + p[0], nc = pc + p[1];
                int cr = orr + p[0], cc = occ + p[1];
                if(nr<n && nr>=0 && nc<m && nc>=0 && cr<n && cr>=0 && cc<m && cc>=0 && grid[nr][nc]!='H' && grid[cr][cc]!='H'){
                    int a = i == 0 ? pr : nr;
                    int b = i == 0 ? pc : nc;
                    int c = i == 0 ? nr : pr;
                    int e = i == 0 ? nc : pc;
                    if(!visited[a][b][c][e]){
                        visited[a][b][c][e] = true;
                        q.push({a, b, c, e, count + 1});
                    }
                }
            }
        }
    }
    if(flag == 0) cout<<"Impossible"<<endl;
}