class Solution {
public:
    unordered_set<string> hashSet;
    int solve(int idx,string s,vector<int>& dp){
        if(idx>=s.size()) return 0;
        if(dp[idx] != -1) return dp[idx];
        int ans = 1 + solve(1+idx,s,dp);
        string subString = "";
        for(int i=idx;i<s.size();i++){
            subString += s[i];
            if(hashSet.count(subString)){
                ans = min(ans,solve(1+i,s,dp));
            }
        }
        return dp[idx] = ans;
    }
    int minExtraChar(string s, vector<string>& dictionary) {
        for(auto it:dictionary){
            hashSet.insert(it);
        }
        vector<int> dp(s.size(),-1);
        return solve(0,s,dp);
    }
};