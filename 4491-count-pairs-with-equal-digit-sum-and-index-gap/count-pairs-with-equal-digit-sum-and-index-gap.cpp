class Solution {
public:
    int digitSum(int n){
        int ans = 0;
        while(n){
            ans += (n % 10);
            n = n/10;
        }
        return ans;
    }
    long long helper(vector<int>& arr,int d){
        long long ans = 0;
        int n = arr.size();
        int i=0,j=0;

        while(j<n){
            while(i<=j && arr[j]-arr[i]>=d){
                i++;
            }
            j++;
            ans += i;
        }

        return ans;
    }
    long long countPairs(vector<int>& nums, int d) {
        unordered_map<int,vector<int>> umap;
        for(int i=0;i<nums.size();i++){
            umap[digitSum(nums[i])].push_back(i);
        }
        // for(auto it:umap){
        //     cout<<"key = "<<it.first<<endl;
        //     for(auto s:it.second){
        //         cout<<s<<",";
        //     }cout<<endl;
        // }
        long long ans = 0;
        for(auto it:umap){
            ans += helper(it.second,d);
        }
        return ans;
    }
};