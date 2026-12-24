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

// Trapping Rain water (Method 1) ->
int trap(vector<int>& nums){
    int n = nums.size() ;
    int total = 0 ;
    vector<int> prefix(n) ;
    vector<int> suffix(n) ;

    // Prefix Max 
    prefix[0] = nums[0] ;
    for(int i = 1 ; i < n ; i++){
        prefix[i] = max(prefix[i-1] , nums[i]) ;
    }

    // Suffix Max 
    suffix[n-1] = nums[n-1] ;
    for(int i = n-2 ; i > 0 ; i--){
        suffix[i] = max(suffix[i+1] , nums[i]) ;
    }

    for(int i = 0 ; i < n ; i++){
        int leftMax = prefix[i] ;
        int rightMax = suffix[i] ;
        if(nums[i] < leftMax && nums[i] < rightMax){
            total += min(leftMax , rightMax) - nums[i] ;
        }
    }
    return total ;
}

// Trapping Rain water (Method 2) ->
int trap2(vector<int>& nums){
    int n = nums.size() ;
    int left = 0 ;
    int right = n-1 ;
    int leftMax = 0 ;
    int rightMax = 0 ;
    int ans = 0 ;
    while(left <= right){
        if(nums[left] <= nums[right]){
            if(nums[left] >= leftMax){
                leftMax = nums[left] ;
            }
            else{
                ans += leftMax - nums[left] ;
            }
            left ++ ;
        }
        else{
            if(nums[right] >= nums[right]){
                rightMax = nums[right] ;
            }
            else{
                ans += rightMax - nums[right] ;
            }
            right -- ;
        }
    }
    return ans ;
}

// Largest Rectangle In Histogram (Method 1) ->
int largestRectangleArea(vector<int>& nums){
    int n = nums.size() ;
    vector<int> pse(n) ;
    vector<int> nse(n) ;
    stack<int> st ;
    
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

    for(int i = n-1 ; i >= 0 ; i--){
        while(!st.empty() && nums[st.top()] >= nums[i]){
            st.pop() ;
        }
        nse[i] = st.empty() ? n : st.top() ;
        st.push(i) ;
    }

    int maxi = 0 ;
    for(int i = 0 ; i < n ; i++){
        maxi = max(maxi , (nums[i] * (nse[i] - pse[i] - 1))) ;
    }
    return maxi ;
}

// Largest Rectangle In Histogram (Method 2) ->
int largestRectangleArea2(vector<int>& nums){
    int n = nums.size() ;
    int pse = 0 ;
    int nse = 0 ;
    int element = 0 ;
    int maxArea = 0 ;
    stack<int> st ;

    for(int i = 0 ; i < n ; i++){
        while(!st.empty() && nums[st.top()] > nums[i]){
            int element = st.top() ;
            st.pop() ;
            nse = i ;
            pse = st.empty() ? -1 : st.top() ;
            maxArea = max(maxArea , nums[element] * (nse - pse - 1)) ;
        }
        st.push(i) ;
    }
    while(!st.empty()){
        int element = st.top() ;
        st.pop() ;
        nse = n ;
        pse = st.empty() ? -1 : st.top() ;
        maxArea = max(maxArea , nums[element] * (nse - pse - 1)) ;
    }
    return maxArea ;
}

// Maximal Rectangle ->
int maximalRectangle(vector<vector<char>>& matrix){
    int n = matrix.size() ;
    int m = matrix[0].size() ;
    if(matrix.empty() || matrix[0].empty()) return 0 ;
    int maxArea = 0 ;
    vector<int> nums(m , 0) ;
    for(int i = 0 ; i < n ; i++){
        for(int j = 0 ; j < m ; j++){
            if(matrix[i][j] == '1') nums[j] ++ ;
            else nums[j] = 0 ; 
            int area = largestRectangleArea2(nums) ;
            maxArea = max(maxArea , area) ;
        }
    }
    return maxArea ;
}

// Online Stock Span (Method 1) ->
class stockSpanner{
    vector<int> nums ;
public:
    stockSpanner(){} 
    int next (int price){
        nums.push_back(price) ;
        int cnt = 1 ;
        for(int i = nums.size() - 2 ; i >= 0 ; i--){
            if(nums[i] <= price) cnt ++ ;
            else break ;
        }
        return cnt ;
    }
};

// Online Stock Span (Method 2) ->
class StockSpanner{
    stack<pair<int , int>> st ;
    int index = -1 ;
public:
    StockSpanner(){} 
    int next(int price){
        index = index ++ ;
        while(!st.empty() && st.top().first <= price){
            st.pop() ;
        }
        int ans = index - (st.empty() ? -1 : st.top().second) ;
        st.push({price , index}) ;
        return ans ;
    }
};

// Least Recently Used Cache ->
class LRUCache{
private: 
    int capacity ;
    list<pair<int , int>> dll ;
    unordered_map<int , list<pair<int , int>> :: iterator> mpp ;
public:
    LRUCache(int capacity){
        this -> capacity = capacity ;
    }

    int get(int key){
        if(mpp.find(key) == mpp.end()){
            return -1 ;
        }
        auto it = mpp[key] ;

        int value = it->second ;

        dll.erase(it) ;
        dll.push_front({key , value}) ;
        mpp[key] = dll.begin() ;
        return value ;
    }

    void put(int key , int value){
        if(mpp.find(key) != mpp.end()){
            dll.erase(mpp[key]) ;
            mpp.erase(key) ;
        }

        dll.push_front({key , value}) ;
        mpp[key] = dll.begin() ;

        if(mpp.size() > capacity){
            int LURKEY = dll.back().first ;
            mpp.erase(LURKEY) ;
            dll.pop_back() ;
        }
    }
};

// Least Frequently Used Cache ->
struct Node{
    int key , value , cnt ;
    Node* next ;
    Node* prev ;
    Node(int _key , int _value){
        key = _key ;
        value = _value ;
        cnt = 1 ;
        next = nullptr ;
        prev = nullptr ;
    }
};
struct List{
    int size ;
    Node* head ;
    Node* tail ;
    List(){
        head = new Node(0 , 0) ;
        tail = new Node(0 , 0) ;
        head -> next = tail ;
        tail -> prev = head ;
        size = 0 ;
    }

    void addFront(Node* node){
        Node* temp = head -> next ;
        node -> next = temp ;
        node -> prev = head ;
        head -> next = node ;
        temp -> prev = node ;
        size ++ ;
    }
    void removeNode(Node* delNode){
        Node* delPrev = delNode -> prev ;
        Node* delNext = delNode -> next ;
        delPrev -> next = delNext ;
        delNext -> prev = delPrev ;
        size-- ;
    }
};
class LFUCache{
private:
    map<int , Node*> KeyNode ;
    map<int , List*> freqListMap ;
    int maxSizeCache ;
    int minFreq ;
    int CurrSize ;
public:
    LFUCache(int capacity){
        maxSizeCache = capacity ;
        minFreq = 0 ;
        CurrSize = 0 ;
    }

    void updateFreqList(Node* node){
        KeyNode.erase(node->key) ;
        freqListMap[node->cnt] -> removeNode(node) ;

        if(node->cnt == minFreq && freqListMap[node->cnt] -> size == 0){
            minFreq ++ ;
        }

        List* nextHigherfreqList= new List() ;
        if(freqListMap.find(node->cnt + 1) != freqListMap.end()){
            nextHigherfreqList = freqListMap[node->cnt + 1] ;
        }

        node->cnt += 1 ;
        nextHigherfreqList -> addFront(node) ;
        freqListMap[node->cnt] = nextHigherfreqList ;
        KeyNode[node -> key] = node ;
    }

    int get(int key){
        if(KeyNode.find(key) != KeyNode.end()){
            Node* node = KeyNode[key] ;
            int val = node -> value ;
            updateFreqList(node) ;
            return val ;
        }
        return -1 ;
    }

    void put(int key , int value){
        if(maxSizeCache == 0){
            return ;
        }
        if(KeyNode.find(key) != KeyNode.end()){
            Node* node = KeyNode[key] ;
            node -> value = value ;
            updateFreqList(node) ;
        }
        else{
            if(CurrSize == maxSizeCache){
                List* list = freqListMap[minFreq] ;
                KeyNode.erase(list->tail->prev->key) ;
                freqListMap[minFreq] -> removeNode(list->tail->prev) ;
                CurrSize -- ;
            }
            CurrSize ++ ;

            minFreq = 1 ;
            List* listFreq = new List() ;
            if(freqListMap.find(minFreq) != freqListMap.end()){
                listFreq= freqListMap[minFreq] ;
            }

            Node* node = new Node(key , value) ;
            listFreq -> addFront(node) ;
            KeyNode[key] = node ;
            freqListMap[minFreq] = listFreq ;
        }
    }
};

// 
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

    // Trapping Rain Water (M1 & M2) ->
    // int n ; 
    // cout << "Enter the number of elements : " ;
    // cin >> n ;
    // vector<int> nums(n) ;
    // cout << "Enter the elements in the Array : " << endl ;
    // for(int i = 0 ; i < n ; i++){
    //     cin >> nums[i] ;
    // }
    // cout << "Total water stored in b/w the bars : " ;
    // cout << trap(nums) ;
    // cout << trap2(nums) ;

    // Largest Rectangle In Histogram ->
    // int n ;
    // cout << "Enter the number of elements in the Histogram : " ;
    // cin >> n ;
    // vector<int> nums(n) ;
    // cout << "Enter the elements in the Histogram : " << endl ;
    // for(int i = 0 ; i < n  ; i++){
    //     cin >> nums[i] ;
    // }
    // cout << "Largest rectangle Area is : " ;
    // cout << largestRectangleArea(nums) ;
    // cout << largestRectangleArea2(nums) ;

    // Maximal Rectangle ->
    // int n , m ;
    // cout << "Enter the number of rows and columns : " ;
    // cin >> n >> m ;
    // vector<vector<char>> matrix(n , vector<char>(m)) ;
    // cout << "Enter the binary matrix (0s and 1s) row by row : " << endl ;
    // for(int i = 0 ; i < n ; i++){
    //     for(int j = 0 ; j < m ; j++){
    //         cin >> matrix[i][j] ;
    //     }
    // }
    // cout << "Maximal Rectangle Area is : " << maximalRectangle(matrix) << endl ;

    // Online Stock Span (M1 & M2) ->
    // int n ;
    // cout << "Enter the number of days : " ;
    // cin >> n ;
    // stockSpanner sp ;
    // StockSpanner sp ;
    // cout << "Enter the stock prices for each day : " << endl ;
    // for(int i = 0 ; i < n ; i++){
    //     int price ;
    //     cin >> price ;
    //     cout << "Span for day " << i + 1 << " (" << price << ") : " << sp.next(price) << endl ;
    // }

    // Least Recently Used Cache ->
    // int capacity ;
    // cout << "Enter the capacity of LRU Cache : " ;
    // cin >> capacity ;
    // LRUCache cache(capacity) ;
    // int q ;
    // cout << "Enter the number of operations : " ;
    // cin >> q ;
    // cout << "Enter operations (put key value / get key) : " << endl ;
    // while(q--){
    //     string op ;
    //     cin >> op ;
    //     if(op == "put"){
    //         int key , value ;
    //         cin >> key >> value ;
    //         cache.put(key , value) ;
    //     }
    //     else if(op == "get"){
    //         int key ;
    //         cin >> key ;
    //         cout << cache.get(key) << endl ;
    //     }
    // }

    // Least Frequently Used Cache ->
    // int capacity ;
    // cout << "Enter the capacity of LFU Cache : " ;
    // cin >> capacity ;
    // LFUCache cache(capacity) ;
    // int q ;
    // cout << "Enter the number of operations : " ;
    // cin >> q ;
    // cout << "Enter operations (put key value / get key) : " << endl ;
    // while(q--){
    //     string op ;
    //     cin >> op ;
    //     if(op == "put"){
    //         int key , value ;
    //         cin >> key >> value ;
    //         cache.put(key , value) ;
    //     }
    //     else if(op == "get"){
    //         int key ;
    //         cin >> key ;
    //         cout << cache.get(key) << endl ;
    //     }
    // }

    return 0 ;
}