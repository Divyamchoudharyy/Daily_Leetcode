class Solution {
public:
    long long subArrayRanges(vector<int>& nums) {
        int n = nums.size();
        stack<int> st;
        vector<int> nse(n) , nge(n) , pse(n) , pge(n);
        // pse
        for(int i = 0;i<n;i++){

            while(!st.empty() && nums[st.top()] >= nums[i])
                st.pop();
            pse[i] = st.empty() ? -1 : st.top();
            st.push(i);
        }
        while(!st.empty()) st.pop();

        // pge
        for(int i = 0;i<n;i++){

            while(!st.empty() && nums[st.top()] <= nums[i])
                st.pop();
            pge[i] = st.empty() ? -1 : st.top();
            st.push(i);
        }
        while(!st.empty()) st.pop();

        //nge
        for(int i = n-1;i>=0;i--){

            while(!st.empty() && nums[st.top()] < nums[i])
                st.pop();
            nge[i] = st.empty() ? n : st.top();
            st.push(i);
        }
        while(!st.empty()) st.pop();

        //nse
        for(int i = n-1;i>=0;i--){

            while(!st.empty() && nums[st.top()] > nums[i])
                st.pop();
            nse[i] = st.empty() ? n : st.top();
            st.push(i);
        }
        while(!st.empty()) st.pop();

        long long maxsum = 0 , minsum = 0;

        for(int i = 0;i<n;i++){

            long long lmax = i - pge[i]; 
            long long rmax = nge[i] - i;

            long long lmin = i - pse[i];
            long long rmin = nse[i] - i;

            maxsum += nums[i] * lmax * rmax;
            minsum += nums[i] * lmin * rmin;
        }
        return maxsum - minsum;
    }
};