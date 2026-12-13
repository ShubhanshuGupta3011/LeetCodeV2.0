class Solution {
public:
    using ll = long long;

    ll modpow(ll a, ll b, ll mod) {
        ll res = 1;
        while (b) {
            if (b & 1) res = (__int128)res * a % mod;
            a = (__int128)a * a % mod;
            b >>= 1;
        }
        return res;
    }

    bool isPrime(ll n) {
        if (n < 2) return false;

        for (ll p : {2, 7, 67})
            if (n % p == 0) return n == p;

        ll d = n - 1;
        int s = 0;
        while (!(d & 1)) d >>= 1, s++;

        for (ll a : {2, 7, 67}) {
            ll x = modpow(a, d, n);
            if (x == 1 || x == n - 1) continue;

            bool ok = false;
            for (int r = 1; r < s; r++) {
                x = (__int128)x * x % n;
                if (x == n - 1) {
                    ok = true;
                    break;
                }
            }
            if (!ok) return false;
        }
        return true;
    }
    int solve(int index,int prev,vector<int>& nums,vector<vector<int>>& dp){
        if(index == nums.size()){
            return 0;
        }
        if(dp[1+index][1+prev] != -1) return dp[1+index][1+prev];
        int notake = solve(1+index,prev,nums,dp);
        int take = 0;
        if((prev == -1) || isPrime(abs(nums[index] - nums[prev]))){
            take = 1 + solve(1+index,index,nums,dp);
        }
        return dp[1+index][1+prev] = max(take,notake);
    }
    int longestGoodSubsequence(vector<int>& nums) {
        vector<vector<int>> dp(1+nums.size(),vector<int>(1+nums.size(),-1));
        return solve(0,-1,nums,dp);
    }
};