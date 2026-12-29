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

// LevelOrder Traversal ->
vector<vector<int>> levelordertraversal(TreeNode* root){
    vector<vector<int>> ans;
    if(root == NULL) return ans ;

    queue<TreeNode*> q ;
    q.push(root) ;

    while(!q.empty()){
        vector<int> level ;
        int size = q.size() ;

        for(int i = 0 ; i < size ; i++){
            TreeNode* node = q.front() ;
            q.pop() ;

            if(node -> left != NULL){
                q.push(node -> left) ;
            }
            if(node -> right != NULL){
                q.push(node -> right) ;
            }

            level.push_back(node -> val) ;
        }
        ans.push_back(level) ;
    }
    return ans ;
}

// All order in one Traversal ->
vector<vector<int>> allordertravesal(TreeNode* root){
    stack<pair<TreeNode* , int>> st ;
    st.push({root , 1}) ;

    vector<int> pre , in , post ;
    if(root == NULL) return {} ;

    while(!st.empty()){
        auto it = st.top() ;
        st.pop() ;

        if(it.second == 1){
            pre.push_back(it.first -> val) ;
            it.second ++ ;
            st.push(it) ;

            if(it.first -> left != NULL){
                st.push({it.first -> left , 1}) ;
            }
        }

        else if(it.second == 2){
            in.push_back(it.first -> val) ;
            it.second ++ ;
            st.push(it) ;

            if(it.first -> right != NULL){
                st.push({it.first -> right , 1}) ;
            }
        }

        else{
            post.push_back(it.first -> val) ;
        }
    }
    return {pre , in , post} ;
}

// Max Depth of the Tree ->
int maxDepth(TreeNode* root){
    if(root == NULL) return 0 ;

    int lh = maxDepth(root -> left) ;
    int rh = maxDepth(root -> right) ;

    return 1 + max(lh , rh) ;
} 

// Same Trees ->
bool isSameTrees(TreeNode* p , TreeNode* q){
    if(p == NULL && q == NULL){
        return true ;
    }
    else if(p == NULL || q == NULL){
        return false ;
    }
    else if(p -> val != q -> val){
        return false ;
    }
    return isSameTrees(p -> left , q -> left) && isSameTrees(p -> right , q -> right) ;
}

// Balanced Binary Tree ->
int depth(TreeNode* root){
    if(root == NULL) return 0 ;

    int lh = depth(root -> left) ;
    if(lh == -1) return -1 ;

    int rh = depth(root -> right) ;
    if(rh == -1) return -1 ;

    if(abs(lh - rh) > 1) return -1 ;

    return 1 + max(lh , rh) ;
}
bool isBalancedTree(TreeNode* root){
    return depth(root) != -1 ;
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

    // LevelOrder Traversal ->
    // TreeNode* root = new TreeNode(1) ;
    // root -> left = new TreeNode(2) ;
    // root -> right = new TreeNode(3) ;
    // root-> left -> left = new TreeNode(4) ;
    // root -> right -> right = new TreeNode(5) ;
    // vector<vector<int>> ans = levelordertraversal(root) ;
    // cout << "Level Order Traversal : " ;
    // for(auto &level : ans){
    //     for(int x : level){
    //         cout << x << " " ;
    //     }
    // }
    // cout << endl ;

    // All order in one Traversal ->
    // TreeNode* root = new TreeNode(1) ;
    // root -> left = new TreeNode(2) ;
    // root -> right = new TreeNode(3) ;
    // root -> left -> left = new TreeNode(4) ;
    // root -> left -> right = new TreeNode(5) ;
    // vector<vector<int>> ans = allordertravesal(root) ;
    // cout << "PreOrder : " ;
    // for(int x : ans[0]) cout << x << " " ;
    // cout << endl ;
    // cout << "InOrder : " ;
    // for(int x : ans[1]) cout << x << " " ;
    // cout << endl ;
    // cout << "PostOrder : " ;
    // for(int x : ans[2]) cout << x << " " ;
    // cout << endl ;

    // Max Depth of the Tree -> 
    // TreeNode* root = new TreeNode(1) ;
    // root -> left = new TreeNode(2) ;
    // root -> right = new TreeNode(3) ;
    // root -> left -> left = new TreeNode(4) ;
    // root -> left -> right = new TreeNode(5) ;
    // cout << "Max Depth of the Tree : " << maxDepth(root) << endl ;

    // Is Same Trees ->
    // TreeNode* p = new TreeNode(1) ;
    // p -> left = new TreeNode(2) ;
    // p -> right = new TreeNode(3) ;
    // TreeNode* q = new TreeNode(1) ;
    // q -> left = new TreeNode(2) ;
    // q -> right = new TreeNode(4) ;
    // if(isSameTrees(p , q) == true){
    //     cout << "Both Trees are same " ;
    // }
    // else{
    //     cout << "Both are not the same " ;
    // }

    // Balanced Binary Tree ->
    // TreeNode* root = new TreeNode(1) ;
    // root -> left = new TreeNode(2) ;
    // root -> right = new TreeNode(3) ;
    // root -> left -> left = new TreeNode(4) ;
    // root -> left -> right = new TreeNode(5) ;
    // root -> left -> left -> left = new TreeNode(6) ;
    // if(isBalancedTree(root)){
    //     cout << "Tree is Balanced" << endl ;
    // }
    // else{
    //     cout << "Tree is Not Balanced" << endl ;
    // }

    return 0 ;
}

