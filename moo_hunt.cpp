#include <bits/stdc++.h>
using namespace std; 
 
int main(){
    int n, k;
    cin >> n >> k;
 
    vector<vector<vector<int>>> isAt(n, vector<vector<int>>(n, vector<int>(n, 0)));
 
    for (int i = 0; i < k; i++) {
        int x, y, z;
        cin >> x >> y >> z;
        x--; y--; z--;
        isAt[x][min(y, z)][max(y, z)]++;
    }
 
    vector<int> score((1 << n), 0);
 
    for (int msk = 1; msk < (1 << n); msk++) {
        vector<int> mpos, opos;
 
        for (int i = 0; i < n; i++) {
            if ((1 << i) & msk)
                mpos.push_back(i);
            else
                opos.push_back(i);
        }
        for (int m : mpos)
            for (int i = 0; i < opos.size(); i++)
                for (int j = i + 1; j < opos.size(); j++)
                    score[msk] += isAt[m][opos[i]][opos[j]];
    }
    int bestVal = *max_element(score.begin(), score.end());
    int bestCount = count(score.begin(), score.end(), bestVal);
 
    cout << bestVal << " " << bestCount << "\n";
}
