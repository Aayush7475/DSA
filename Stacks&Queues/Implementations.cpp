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




