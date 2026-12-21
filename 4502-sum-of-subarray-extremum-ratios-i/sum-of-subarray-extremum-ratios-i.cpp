class Solution {
public:
    double extremumRatioSum(vector<int>& nums) {
        vector<double> arr;
        for(auto it:nums){
            arr.push_back(it);
        }
        double res = 0;
        int n = nums.size();

        for(int i=0;i<n;i++){
            double mx = arr[i];
            double mn = arr[i];
            for(int j=i;j<n;j++){
                mx = max(mx,arr[j]);
                mn = min(mn,arr[j]);

                res += mx/mn;
            }
        }

        return res;
    }
};