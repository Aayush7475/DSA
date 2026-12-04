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
    void push(int value){
        if(top == capacity - 1){
            cout << "Stack Overflow" ;
            return ;
        }
        top = top + 1 ;
        nums[top] = value ;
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