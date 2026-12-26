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

// PreOrder Traversal ->
vector<int> preordertraversal(TreeNode* root){
    vector<int> PreOrder ;
    if(root == NULL) return PreOrder ;

    stack<TreeNode*> st ;
    st.push(root) ;

    while(!st.empty()){
        TreeNode* node = st.top() ;
        st.pop() ;
        PreOrder.push_back(node -> val) ;

        if(node -> right != NULL){
            st.push(node -> right) ; 
        }

        if(node -> left != NULL){
            st.push(node -> left) ;
        }
    }
    return PreOrder ;
}

// PostOrder Traversal ->
vector<int> postordertraversal(TreeNode* root){
    vector<int> PostOrder ;
    if(root == NULL) return PostOrder ;

    stack<TreeNode*> st1 , st2 ;
    st1.push(root) ;
    while(!st1.empty()){
        root = st1.top() ;
        st1.pop() ;
        st2.push(root) ;

        if(root -> left != NULL){
            st1.push(root -> left) ;
        }

        if(root -> right != NULL){
            st1.push(root -> right) ;
        }
    }
    while(!st2.empty()){
        PostOrder.push_back(st2.top() -> val) ;
        st2.pop() ;
    }
    return PostOrder ;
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

    // PreOrder Traversal ->
    // TreeNode* root = new TreeNode(1) ;
    // root -> left = new TreeNode(2) ;
    // root -> right = new TreeNode(3) ;
    // root -> left -> left = new TreeNode(4) ;
    // root -> left -> right = new TreeNode(5) ;
    // vector<int> ans = preordertraversal(root) ;
    // cout << "PreOrder Traversal : " ;
    // for(int x : ans){
    //     cout << x << " " ;
    // }
    // cout << endl ;

    // PostOrder Traversal ->
    // TreeNode* root = new TreeNode(1) ;
    // root -> left = new TreeNode(2) ;
    // root -> right = new TreeNode(3) ;
    // root -> left -> left = new TreeNode(4) ;
    // root -> left -> right = new TreeNode(5) ;
    // vector<int> ans = postordertraversal(root) ;
    // cout << "PostOrder Traversal : " ;
    // for(int x : ans){
    //     cout << x << " " ;
    // }
    // cout << endl ;

    return 0 ;
}

