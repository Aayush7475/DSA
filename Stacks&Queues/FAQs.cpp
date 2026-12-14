#include<bits/stdc++.h>
using namespace std ;

// Sliding Window Maximum ->
vector<int> maxSlidingWindow(vector<int>& nums , int k){
    int n = nums.size() ;
    vector<int> ans ;
    deque<int> dq ;

    for(int i = 0 ; i < n ; i++){
        if(!dq.empty() && dq.front() <= i-k){
            dq.pop_front() ;
        }
        while(!dq.empty() && nums[dq.back()] < nums[i]){
            dq.pop_back() ;
        }
        dq.push_back(i) ;

        if(i >= k-1){
            ans.push_back(nums[dq.front()]) ;
        }
    }
    return ans ;
} 

int main(){

    // Sliding Window Maximum ->
    // int n ;
    // cout << "Enter the number of elements in the array : " ;
    // cin >> n ;
    // vector<int> nums(n) ;
    // cout << "Enter the elements in the array : " << endl ;
    // for(int i = 0 ; i < n ; i++){
    //     cin >> nums[i] ;
    // }
    // int k ;
    // cout << "Enter the window size k : " ;
    // cin >> k ;
    // vector<int> ans = maxSlidingWindow(nums , k) ;
    // cout << "Sliding Window Maximums : " ;
    // for(int x : ans){
    //     cout << x << " " ;
    // }
    // cout << endl ;

    return 0 ;
}