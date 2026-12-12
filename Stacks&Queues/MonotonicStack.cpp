#include<bits/stdc++.h>
using namespace std ;

// Next Greatest Element ->
vector<int> NextGreaterElement(vector<int>& nums1 , vector<int>& nums2){
    stack<int> st ;
    unordered_map<int , int> mpp ;
    vector<int> ans ;

    for(int i = 0 ; i < nums2.size() ; i++){
        while(!st.empty() && nums2[i] > st.top()){
            mpp[st.top()] = nums2[i] ;
            st.pop() ;
        }
        st.push(nums2[i]) ;
    }
    while(!st.empty()){
        mpp[st.top()] = -1 ;
        st.pop() ;
    }
    for(int i = 0 ; i < nums1.size() ; i++){
        ans.push_back(mpp[nums1[i]]) ;
    }
    return ans ;
}

// Next Greater Element II (Method 1) ->
vector<int> NextGreaterElement2(vector<int>& nums){
    int n = nums.size() ;
    vector<int> ans(n , -1) ;
    for(int i = 0 ; i < n ; i++){
        for(int j = i ; j < n ; j++){
            int index = (i+j) % n ;
            if(nums[index] > nums[i]){
                ans[i] = nums[index] ;
                break ; 
            }
        }
    }
    return ans ;
}

// Next Greater Element II (Method 2) ->
vector<int> nextGreaterElement2(vector<int>& nums){
    int n = nums.size() ;
    stack<int> st ;
    vector<int> ans(n , -1) ;
    
    for(int i = (2*n)-1 ; i >= 0 ; i--){
        while(!st.empty() && nums[i % n] >= st.top()){
            st.pop() ;
        }
        if(i < n){
            ans[i%n] = st.empty() ? -1 : st.top() ; 
        }
        st.push(nums[i % n]) ;
    }
    return ans ;
}

// Asteroid Collision ->
vector<int> asteroidCollision(vector<int>& nums){
    int n = nums.size() ;
    stack<int> st ;

    for(int i = 0 ; i < n ; i++){
        if(nums[i] > 0){
            st.push(nums[i]) ;
        }
        else{
            while(!st.empty() && st.top() > 0 && st.top() < abs(nums[i])){
                st.pop() ;
            }
            if(!st.empty() && st.top() == abs(nums[i])){
                st.pop() ;
            }
            else if(st.empty() || st.top() < 0){
                st.push(nums[i]) ;
            }
        }
    }
    vector<int> ans(st.size()) ;
    for(int i = ans.size()-1 ; i > 0 ; i--){
        ans[i] = st.top() ;
        st.pop() ;
    }
    return ans ;
}

// Sum of SubArray Minimum's (Method 1) ->
int sumOfSubArrayMinimum(vector<int>& nums){
    int n = nums.size() ;
    long long sum = 0 ;
    int mod = 1e9 + 7 ;
    for(int i = 0 ; i < n ; i++){
        int mini = INT_MAX ;
        for(int j = i ; j < n ; j++){
            mini = min(mini , nums[j]) ;
            sum = (sum + mini) % mod ;
        }
    }
    return sum ;
}

// Sum of SubArray Minimum's (Method 2) ->
int sumofSubArrayMin(vector<int>& nums){
    int n = nums.size() ;
    int mod = 1e9 + 7 ;
    vector<int> pse(n) ;
    vector<int> nse(n) ;
    stack<int> st ;

    // Previous Smallest element (PSE) ->
    for(int i = 0 ; i < n ; i++){
        while(!st.empty() && nums[st.top()] >= nums[i]){
            st.pop() ;
        }
        pse[i] = st.empty() ? -1 : st.top() ;
        st.push(i) ;
    }

    while(!st.empty()){ 
        st.pop() ;
    }

    // Next Greater Element (NSE) ->
    for(int i = n-1 ; i >= 0 ; i--){
        while(!st.empty() && nums[st.top()] > nums[i]){
            st.pop() ;
        }
        nse[i] = st.empty() ? n : st.top() ;
        st.push(i) ;
    }
    long long ans = 0 ;
    for(int i = 0 ; i < n ; i++){
        long long left = i - pse[i] ;
        long long right = nse[i] - i ;

        ans = (ans + nums[i] * left % mod * right % mod) % mod ;
    }
    return ans ;
}

// Sum of SubArray Ranges (Method 1) ->
long long SubArrayRanges(vector<int>& nums){
    int n = nums.size() ;
    int ranges = 0 ;
    int sum = 0 ;
    for(int i = 0 ; i < n ; i++){
        int mini = INT_MAX ;
        int maxi = INT_MIN ;
        for(int j = i ; j < n ; j++){
            mini = min(mini , nums[j]) ;
            maxi = max(maxi , nums[j]) ; 
            ranges = maxi - mini ;
            sum += ranges ;
        }
    }
    return sum ;
}

// Sum of SubArray Ranges (Method 2) ->
long long SubArrayRanges2(vector<int>& nums){
    int n = nums.size() ;
    vector<int> pse(n) ;
    vector<int> nse(n) ;
    vector<int> pge(n) ;
    vector<int> nge(n) ;
    stack<int> st ;

    // Previous Smaller Element (PSE) ->
    for(int i = 0 ; i < n ; i++){
        while(!st.empty() && nums[st.top()] >= nums[i]){
            st.pop() ;
        }
        pse[i] = st.empty() ? -1 : st.top() ;
        st.push(i) ;
    }

    while(!st.empty()){
        st.pop() ;
    }

    // Next Smaller Element (NSE) ->
    for(int i = n-1 ; i >= 0 ; i--){
        while(!st.empty() && nums[st.top()] > nums[i]){
            st.pop() ;
        } 
        nse[i] = st.empty() ? n : st.top() ;
        st.push(i) ;
    }

    while(!st.empty()){
        st.pop() ;
    }

    // Previous Greater Element (PGE) ->
    for(int i = 0 ; i < n ; i++){
        while(!st.empty() && nums[st.top()] <= nums[i]){
            st.pop() ;
        }
        pge[i] = st.empty() ? -1 : st.top() ;
        st.push(i) ;
    }

    while(!st.empty()){
        st.pop() ;
    }

    // Next Greater Element (NGE) ->
    for(int i = n-1 ; i >= 0 ; i--){
        while(!st.empty() && nums[st.top()] < nums[i]){
            st.pop() ;
        }
        nge[i] = st.empty() ? n : st.top() ;
        st.push(i) ;
    }

    long long sumMin = 0 ;
    long long sumMax = 0 ;

    for(int i = 0 ; i < n ; i++){
        long long leftMin = i - pse[i] ;
        long long rightMin = nse[i] - i ;

        long long leftMax = i - pge[i] ;
        long long rightMax = nge[i] - i ;

        sumMin += 1LL * nums[i] * leftMin * rightMin ;
        sumMax += 1LL * nums[i] * leftMax * rightMax ;
    }
    return sumMax - sumMin ;
}

// Remove K Digits ->
string KDigitsremove(string nums , int k){
    int n = nums.size() ;
    stack<char> st ;
    string res = "" ;

    for(int i = 0 ; i < n ; i++){
        while(!st.empty() && k > 0 && st.top() > nums[i]){
            st.pop() ;
            k -- ;
        }
        st.push(nums[i]) ;
    }

    while(!st.empty() && k > 0){
        st.pop() ;
        k -- ;
    }

    while(!st.empty()){
        res += st.top() ;
        st.pop() ;
    }
    reverse(res.begin() , res.end()) ;

    int i = 0 ;
    while(i < res.size() && res[i] == '0'){
        i++ ;
    }
    res = res.substr() ;

    return res ;
}

// Maximum Product of 3 elements after 1 replacement B/w -10^5 to 10^5 (Method 1) ->
long long maxProduct(vector<int>& nums){
    int n = nums.size() ;
    long long ans = 0 ;
    for(int i = 0 ; i < n ; i++){
        for(int j = i+1 ; j < n ; j++){
            long long product = abs(1LL * nums[i] * nums[j]) ;
            ans = max(ans , 100000LL * product) ; 
        }
    }
    return ans ;
}

// Maximum Product of 3 elements after 1 replacement B/w -10^5 to 10^5 (Method 2) ->
long long maxProduct2(vector<int>& nums){
    long long max1 = 0 ;
    long long max2 = 0 ;
    for(int i = 0 ; i < nums.size() ; i++){
        long long val = abs(1LL * nums[i]) ;

        if(val >= max1){
            max2 = max1 ;
            max1 = val ;
        }
        else if(val > max2){
            max2 = val ;
        }
    }
    return max1 * max2 * 100000LL ;
}

int main(){
    
    // Next Greater Element ->
    // int n1 ;
    // cout << "Enter the number of elements in the 1st Array : " ;
    // cin >> n1 ;
    // vector<int> nums1(n1) ;
    // cout << "Enter the elemnts in the 1st Array : " << endl ;
    // for(int i = 0 ; i < nums1.size() ; i++){
    //     cin >> nums1[i] ;
    // } 
    // int n2 ;
    // cout << "Enter the number of elemnets in the 2nd Array : " ;
    // cin >> n2 ;
    // vector<int> nums2(n2) ;
    // cout << "Enter the elements in the 2nd Array : " << endl ;
    // for(int i = 0 ; i < nums2.size() ; i++){
    //     cin >> nums2[i] ;
    // }
    // vector<int> ans = NextGreaterElement(nums1 , nums2) ;
    // cout << "Next Greater Elements Array : " ;
    // for(int x : ans){
    //     cout << x << " " ;
    // }
    // cout << endl ;

    // Next Greater Element II ->
    // int n ;
    // cout << "Enter the number of elements in the array : " ;
    // cin >> n ;
    // vector<int> nums(n) ;
    // cout << "Enter the elements in the array : " << endl ;
    // for(int i = 0 ; i < n ; i++){
    //     cin >> nums[i] ;
    // } 
    // vector<int> ans = NextGreaterElement2(nums) ;
    // vector<int> ans = nextGreaterElement2(nums) ;
    // cout << "Next Greater elements Array : ";
    // for(int x : ans){
    //     cout << x << " " ;
    // }
    // cout << endl ;

    // Asteroid Collision ->
    // int n ;
    // cout << "Enter the number of elements in the array : ";
    // cin >> n ;
    // vector<int> nums(n) ;
    // cout << "Enter the elements in the array : " << endl ;
    // for(int i = 0 ; i < n ; i++){
    //     cin >> nums[i] ;
    // }
    // vector<int> ans = asteroidCollision(nums) ;
    // cout << "Array after Asteroid Collision : " ;
    // for(int x : ans){
    //     cout << x << " " ;
    // }
    // cout << endl ;
    
    // Sum of SubArray Minimum's (M1 & M2) ->
    // int n ;
    // cout << "Enter the number of elements in the Array : " ;
    // cin >> n ;
    // vector<int> nums(n) ;
    // cout << "Enter the elements in the Array : " << endl ;
    // for(int i = 0 ; i < n ; i++){
    //     cin >> nums[i] ;
    // }
    // cout << "Sum of Minimum elemnts of each Sub Array is " << sumofSubArrayMin(nums) << endl ;

    // Sum of SubArray Ranges (M1 & M2) ->
    // int n ; 
    // cout << "Enter the number of elements : " ;
    // cin >> n ;
    // vector<int> nums(n) ;
    // cout << "Enter the elements in the array :" << endl ;
    // for(int i = 0 ; i < n ; i++){
    //     cin >> nums[i] ;
    // }
    // cout << "Sum of all SubArray ranges is " ;
    // cout << SubArrayRanges(nums) ;
    // cout << SubArrayRanges2(nums) ;

    // Remove K Digits ->
    // string s ;
    // cout << "Enter the string : " ;
    // getline(cin , s) ;
    // int k = 0 ;
    // cout << "Enter the number of elements to be removed : " ;
    // cin >> k ;
    // cout << "Smallest resultant string possible sfter removing " << k << " elements is -> " ;
    // cout << KDigitsremove(s , k) ;

    // Maximum Product of 3 elements after 1 replacement B/w -10^5 to 10^5 ->
    // int n ;
    // cout << "Enter the number of elements in the array : " ;
    // cin >> n ;
    // vector<int> nums(n) ;
    // cout << "Enter the elements in the array : " << endl ;
    // for(int i = 0 ; i < n ; i++){
    //     cin >> nums[i] ;
    // }
    // cout << "Maximum Product of 3 elements after 1 replacement is : " << maxProduct(nums) << endl ;
    // cout << "Maximum Product of 3 elements after 1 replacement is : " << maxProduct2(nums) << endl ;

    return 0 ;
}