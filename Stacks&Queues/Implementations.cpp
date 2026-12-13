#include<bits/stdc++.h>
using namespace std ;

class ArrayStack{
private: 
    vector<int> nums ;
    int capacity ;
    int size ;
    int top ;
public : 
    ArrayStack(int cap){
        nums.resize(cap) ;
        capacity = cap ;
        top = -1 ;
    }
public : 
    void push(int x){
        if(top == capacity - 1){
            cout << "Stack Overflow" ;
            return ;
        }
        top = top + 1 ;
        nums[top] = x ;
    }

    void pop(){
        if(top == -1){
            cout << "Stack Underflow" ;
            return ;
        }
        top = top - 1 ;
    }

    void peek(){
        if(top == -1){
            cout << "Stack is Empty" ;
        }
        else{
            cout << top ;
        }
    }

    bool isEmpty(){
        return top == -1 ;
    }
};

class QueueStack{
private :
    vector<int> nums ;
    int capacity ;
    int size ;
public : 
    QueueStack(int cap){
        capacity = cap ;
        size = 0 ;
        nums.resize(capacity) ;
    }
public : 
    void push(int x){
        if(size == capacity){
            return ;
        }
        nums[size] = x ;
        size ++ ;
    }

    int pop(){
        if(size == 0){
            return -1 ;
        }
        int frontValue = nums[0] ;
        for(int index = 1 ; index < size ; index ++){
            nums[index - 1] = nums[index] ;
        }
        size -- ;
        return frontValue ;
    }

    int peek(){
        if(size == 0){
            return -1 ;
        }
        return nums[0] ;
    }

    bool empty(){
        return size == 0 ;
    }
};


class Node{
public : 
    int data ; 
    Node* next ;

    Node(int value){
        data = value ;
        next = NULL ;
    }
};
class LinkedListStack{
private:
    Node* top ;
    int count ;
public :
    LinkedListStack(){
        top = NULL ;
        count = 0 ;
    }

    void push(int x){
        Node* newNode = new Node(x) ;
        newNode -> next = top ;
        top = newNode ;
        count ++ ;
    }

    int pop(){
        if(top == NULL){
            return -1 ;
        }
        Node* removedNode = top ;
        int removedValue = removedNode -> data ;
        top = top -> next ;
        count -- ;
        delete removedNode ;
        return removedValue ;
    }

    int peek(){
        if(top == NULL){
            return -1 ;
        }
        return top -> data ;
    }

    bool isEmpty(){
        return top == NULL ;
    }

    int size(){
        return count ;
    }
};

class LinkedListQueue{
private:
    Node* front ;
    Node* rear ;
    int count ;
public : 
    LinkedListQueue(){
        front = NULL ;
        rear = NULL ;
        count = 0 ;
    }

    void enqueue(int x){
        Node* newNode = new Node(x) ;

        if(newNode == NULL){
            front = rear = NULL ;
        }
        else{
            rear -> next = newNode ;
            newNode = rear ;
        }
        count ++ ;
    }

    int dequeue(){
        if(front == NULL){
            return -1 ;
        }
        Node* removedNode = front ;
        int removedValue = removedNode -> data ; 

        front = front -> next ;

        if(front == NULL){
            rear = NULL ;
        }
        delete removedNode ;
        count -- ;
        return removedValue ;
    }

    int peek(){
        if(front == NULL){
            return -1 ;
        }
        return front -> data ;
    }

    bool isEmpty(){
        return front == NULL ;
    }

    int size(){
        return count ;
    }
};

class StackUsingQueue{
private:
    queue<int> q1 ;
    queue<int> q2 ;
public:
    StackUsingQueue(){
    }

    void push(int x){
        q2.push(x) ;

        while(!q1.empty()){
            q2.push(q1.front()) ;
            q1.pop() ;
        }
        swap(q1 ,q2) ;
    }

    int pop(){
        int ans = q1.front() ;
        q1.pop() ;
        return ans ;
    }

    int top(){
        return q1.front() ;
    }

    bool empty(){
        return q1.empty() ;
    }
};

class QueueUsingStack{
private:
    stack<int> mainStack ;
    stack<int> helperStack ;
public: 
    QueueUsingStack(){
    }

    void push(int x){
        while(!mainStack.empty()){
            helperStack.push(mainStack.top()) ;
            mainStack.pop() ;
        }
        mainStack.push(x) ;
        while(!helperStack.empty()){
            mainStack.push(helperStack.top()) ;
            helperStack.pop() ;
        }
    }

    int pop(){
        if(mainStack.empty()){
            return -1 ;
        }
        int frontValue = mainStack.top() ;
        mainStack.pop() ;
        return frontValue ;
    }

    int peek(){
        if(mainStack.empty()){
            return -1 ;
        }
        return mainStack.top() ;
    }

    bool isEmpty(){
        return mainStack.empty() ;
    }
};

class MinStack{
private: 
    stack<pair<int , int>> st ;
public: 
    MinStack(){
    }

    void push(int x){
        int mini = x ;
        if(!st.empty()){
            mini = min(x , st.top().second) ;
        }
        st.push({x , mini}) ;
    }

    void pop(){
        st.pop() ;
    }

    int top(){
        return st.top().first ;
    }

    int getMin(){
        return st.top().second ;
    }
};

class MinStack2{
private:
    stack<int> st ;
    stack<int> minSt ;
public:
    MinStack2(){
    }

    void push(int x){
        st.push(x) ;

        if(minSt.empty() || x <= minSt.top()){
            minSt.push(x) ;
        }
    }

    void pop(){
        int x = st.top() ;
        st.pop() ;

        if(x == minSt.top()){
            minSt.pop() ;
        }
    }

    int top(){
        return st.top() ;
    }

    int getMin(){
        return minSt.top() ;
    }
};