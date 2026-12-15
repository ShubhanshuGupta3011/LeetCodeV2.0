class Solution {
public:
    vector<int> balancedSplits(string s, vector<string>& queries) {
        int n = s.size();
        vector<int> prefix(26,0);
        vector<int> suffix(26,0);

        vector<vector<int>> dp(26,vector<int>(26,-1));
        for(auto it:s){
            suffix[it-'a']++;
        }
        for(int i=0;i<n-1;i++){
            prefix[s[i]-'a']++;
            suffix[s[i]-'a']--;

            for(int j=0;j<26;j++){
                int s1 = 0;
                int s2 = 0;
                for(int k=j;k<26;k++){
                    s1 += prefix[k] ? 1 : 0;
                    s2 += suffix[k] ? 1 : 0;
                    if(s1 == s2 && dp[j][k] == -1){
                        dp[j][k] = i;
                    }
                }
            }

        }

        vector<int> res;
        for(auto it:queries){
            int i = it[0]-'a';
            int j = it[1]-'a';
            res.push_back(dp[i][j]);
        }

        return res;
    }
};