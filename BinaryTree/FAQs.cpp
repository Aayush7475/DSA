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

    
    return 0 ;
}



