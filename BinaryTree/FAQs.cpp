#include<bits/stdc++.h>
using namespace std ;

struct TreeNode{
    int val ;
    TreeNode* left ;
    TreeNode* right ;

    TreeNode(int x){
        val = x ;
        left = NULL ;
        right = NULL ;
        }
};

// ZigZag Level Order Traversal ->
vector<vector<int>> zigzagLevelOrder(TreeNode* root){
    vector<vector<int>> result ;
    if(root == NULL) return result ;

    queue<TreeNode*> nodesQueue ;
    nodesQueue.push(root) ;

    bool LeftToRight = true ;

    while(!nodesQueue.empty()){
        int size = nodesQueue.size() ;
        vector<int> row(size) ;

        for(int i = 0 ; i < size ; i++){
            TreeNode* node = nodesQueue.front() ;
            nodesQueue.pop() ;

            int index = (LeftToRight) ? i : (size - i - 1) ;

            row[index] = node -> val ;
            if(node -> left){
                nodesQueue.push(node -> left) ;
            }
            if(node -> right){
                nodesQueue.push(node -> right) ;    
            }
        }
        LeftToRight = ! LeftToRight ;
        result.push_back(row) ;
    }
    return result ;
}

// Boundary Traversal of the Binary Tree ->
bool isLeaf(TreeNode* root){
    return(root -> left == NULL && root -> right == NULL) ;
}

void addLeftBoundary(TreeNode* root , vector<int>& ans){
    TreeNode* curr = root -> left ;
    while(curr != NULL){
        if(!isLeaf(curr)){
            ans.push_back(curr -> val) ;
        }
        if(curr -> left != NULL){
            curr = curr -> left ;
        }
        else{
            curr = curr -> right ;
        }
    }
}

void addLeaves(TreeNode* root , vector<int>& ans){
    if(root == NULL) return ;
    if(isLeaf(root)){
        ans.push_back(root -> val) ;
        return ; 
    }

    addLeaves(root -> left , ans) ;
    addLeaves(root -> right , ans) ;
}

void addRightBoundary(TreeNode* root , vector<int>& ans){
    TreeNode* curr = root -> right ;
    vector<int> temp ;
    while(curr != NULL){
        if(!isLeaf(curr)){
            temp.push_back(curr -> val) ;
        }
        if(curr -> right != NULL){
            curr = curr -> right ;
        }
        else{
            curr = curr -> left ;
        }
    }
    for(int i = temp.size() - 1 ; i >= 0 ; i--){
        ans.push_back(temp[i]) ;
    }
}

vector<int> boundary(TreeNode* root){
    vector<int> ans ;
    if(root == NULL) return ans ;

    if(!isLeaf(root)){
        ans.push_back(root -> val) ;
    } 
    else{
        ans.push_back(root -> val) ;
        return ans ;
    }

    addLeftBoundary(root ,ans) ;
    addLeaves(root , ans) ;
    addRightBoundary(root , ans) ;

    return ans ;
}


int main(){

    // ZigZag Level Order Traversal ->
    // TreeNode* root = new TreeNode(3) ;
    // root -> left = new TreeNode(9) ;
    // root -> right = new TreeNode(20) ;
    // root -> right -> left = new TreeNode(15) ;
    // root -> right -> right = new TreeNode(7) ;
    // vector<vector<int>> ans = zigzagLevelOrder(root) ;
    // cout << "ZigZag Level Order Traversal : " << endl ;
    // for(auto &row : ans){
    //     for(int x : row){
    //         cout << x << " " ;
    //     }
    //     cout << endl ;
    // }

    // Boundary Traversal of the Binary Tree ->
    // TreeNode* root = new TreeNode(1) ;
    // root -> left = new TreeNode(2) ;
    // root -> right = new TreeNode(3) ;
    // root -> left -> left = new TreeNode(4) ;
    // root -> left -> right = new TreeNode(5) ;
    // root -> right -> left = new TreeNode(6) ;
    // root -> right -> right = new TreeNode(7) ;
    // vector<int> ans = boundary(root) ;
    // cout << "Boundary Traversal : " ;
    // for(int x : ans){
    //     cout << x << " " ;
    // }
    // cout << endl ;

    return 0 ;
}



