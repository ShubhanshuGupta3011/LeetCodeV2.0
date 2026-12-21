class Solution {
public:
    int mod = 1e9 + 7;
    int add(int a,int b){
        if(a+b >= mod) return a+b-mod;
        return a+b;
    }
    int solve(int idx,int prev,vector<int>& nums,vector<vector<int>>& dp){
        if(idx>=nums.size()) return 1;
        if(dp[idx][prev] != -1) return dp[idx][prev];
        int ans = 0;
        for(int i=-1;i<2;i++){
            if(prev + i <= nums[idx] && (prev+i)> 0){
                ans = add(ans,solve(1+idx,prev+i,nums,dp));
            }
        }
        return dp[idx][prev] = ans;
    }
    int countGoodArrays(vector<int>& nums) {
        int ans = 0;
        vector<vector<int>> dp(nums.size(),vector<int>(101,-1));
        for(int i=1;i<=nums[0];i++){
            ans = add(ans,solve(1,i,nums,dp));
        }

        return ans;
    }
};