#include<bits/stdc++.h>
using namespace std ;

struct TreeNode {
    int val;
    TreeNode* left;
    TreeNode* right;

    TreeNode(int x) {
        val = x;
        left = nullptr;
        right = nullptr;
    }
};

// Inorder Traversal ->
vector<int> inorderTraversal(TreeNode* root){
    stack<TreeNode*> st ;
    TreeNode* node = root ;
    vector<int> Inorder ;

    while(true){
        if(node != NULL){
            st.push(node) ;
            node = node -> left ;
        }
        else{
            if(st.empty() == true) break ;
            node = st.top() ;
            st.pop() ;
            Inorder.push_back(node -> val) ;
            node = node -> right ;
        }
    } 
    return Inorder ;
}

int main(){

    // Inorder Traversal ->
    // TreeNode* root = new TreeNode(1) ;
    // root -> left = new TreeNode(2) ;
    // root -> right = new TreeNode(3) ;
    // root -> left -> left = new TreeNode(4) ;
    // root -> left -> right = new TreeNode(5) ;
    // vector<int> ans = inorderTraversal(root) ;
    // cout << "Inorder Traversal : " ;
    // for(int x : ans){
    //     cout << x << " " ;
    // }
    // cout << endl ;

    return 0 ;
}

// PreOrder Traversal ->
vector<int> preorderTraversal(TreeNode* root){
    return {} ;
}