class Solution {
public:
    struct FenwickTree {
        vector<long long> arr;
        vector<long long> ft;
        FenwickTree(vector<long long>& a) {
            arr = a;
            int n = arr.size();
            ft.resize(1 + n, 0);
            for (int i = 0; i < n; i++) {
                int j = 1 + i;
                ft[j] += arr[i];
                if (j + (j & -j) <= n) {
                    ft[j + (j & -j)] += ft[j];
                }
            }
        }
        void update(long long idx, long long value) {
            long long gap = value - arr[idx];
            arr[idx] = value;
            long long j = 1 + idx;

            while (j < ft.size()) {
                ft[j] += gap;
                j += (j & -j);
            }
        }
        long long getSum(long long i) {
            long long ans = 0;
            while (i) {
                ans += ft[i];
                i = i & (i - 1);
            }
            return ans;
        }
        long long get(long long l, long long r) {
            return getSum(1 + r) - getSum(l);
        }
    };
    vector<long long> rangeWeightedSum(vector<int>& nums,
                                       vector<vector<int>>& queries) {
        int n = nums.size();
        vector<long long> a;
        vector<long long> b;
        for (int i = 0; i < n; i++) {
            a.push_back(1ll * nums[i]);
            b.push_back(1ll * nums[i] * (1 + i));
        }
        FenwickTree tree1 = FenwickTree(a);
        FenwickTree tree2 = FenwickTree(b);
        vector<long long> res;
        for (auto it : queries) {
            if (it[0] == 1) {
                long long idx = it[1];
                long long value1 = it[2];
                long long value2 = (1 + idx) * it[2];
                tree1.update(idx, value1);
                tree2.update(idx, value2);
            } else {
                long long l = it[1];
                long long r = it[2];
                long long ans1 = tree1.get(l, r);
                long long ans2 = tree2.get(l, r);
                ans1 = ans1 * l;
                res.push_back(ans2 - ans1);
            }
        }
        return res;
    }
};