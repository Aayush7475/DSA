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

// Diameter of Binary Tree -> 
int height(TreeNode* root , int &diameter){
    if(root ==  NULL) return 0 ;

    int lh = height(root -> left , diameter) ;
    int rh = height(root -> right , diameter) ;

    diameter = max(diameter , lh+rh) ;

    return 1 + max(lh , rh) ;
}
int diameter(TreeNode* root){
    int diameter = 0 ;
    height(root , diameter) ;
    return diameter ;
}

// Maximum Path Sum of Binary Tree ->
int maxPathDown(TreeNode* root , int &maxi){
    if(root == NULL) return 0 ;
    int left = max(0 , maxPathDown(root -> left , maxi)) ;
    int right = max(0 , maxPathDown(root -> right , maxi)) ;
    maxi = max(maxi , left + right + root -> val) ;
    return max(left , right) + root -> val ;
}
int maxPathSum(TreeNode* root){
    int maxi = INT_MIN ; 
    maxPathDown(root , maxi) ;
    return maxi ;
}

// Symmetric Tree ->
bool isMirror(TreeNode* left , TreeNode* right){
    if(left == NULL && right == NULL) return true ;
    if(left == NULL || right == NULL) return false ;
    if(left -> val != right -> val) return false ;
    return isMirror(left -> left , right -> right) && isMirror(left -> right , right -> left) ;
}
bool isSymmetric(TreeNode* root){
    if(root == NULL) return false ;
    return isMirror(root -> left , root -> right) ;
}

// Children Sum Property ->
bool isSum(TreeNode* root){
    if(root == NULL) return true ;
    if(root -> left == NULL && root -> right == NULL) return true ;

    int leftSum = 0 ;
    int rightSum = 0 ;

    if(root -> left != NULL){
        leftSum = root -> left -> val ;
    }

    if(root -> right != NULL){
        rightSum = root -> right -> val ;
    }

    if(root -> val != leftSum + rightSum) return false ;

    return isSum(root -> left) && isSum(root -> right) ;
}

int main(){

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
    //     cout << "Both Trees are same" << endl ;
    // }
    // else{
    //     cout << "Both are not the same" << endl ;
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

    // Diameter of Binary Tree -> 
    // TreeNode* root = new TreeNode(1) ;
    // root -> left = new TreeNode(2) ;
    // root -> right = new TreeNode(3) ;
    // root -> left -> left = new TreeNode(4) ;
    // root -> left -> right = new TreeNode(5) ;
    // cout << "Diameter of Binary Tree : " << diameter(root) << endl ;

    // Maximum Path Of Sum of Binary Tree ->
    // TreeNode* root = new TreeNode (-10) ;
    // root -> left = new TreeNode (9) ;
    // root -> right = new TreeNode (20) ;
    // root -> right -> left = new TreeNode (15) ;
    // root -> right -> right= new TreeNode (7) ;
    // cout << "Maximum path sum of the binary tree : " ;
    // cout << maxPathSum(root) ; 

    // Symmetric Tree ->
    // TreeNode* root = new TreeNode(1) ;
    // root -> left = new TreeNode(2) ;
    // root -> right = new TreeNode(2) ;
    // root -> left -> left = new TreeNode(3) ;
    // root -> left -> right = new TreeNode(4) ;
    // root -> right -> left = new TreeNode(4) ;
    // root -> right -> right = new TreeNode(3) ;
    // if(isSymmetric(root) == true){
    //     cout << "Tree is symmetric" ;
    // }
    // else{
    //     cout << "Tree is not symmetric" ;
    // }
    
    // Children Sum Property ->
    // TreeNode* root = new TreeNode(10) ;
    // root -> left = new TreeNode(2) ;
    // root -> right = new TreeNode(8) ;
    // root -> left -> left = new TreeNode(1) ;
    // root -> right -> left = new TreeNode(1) ;
    // root -> right -> right = new TreeNode(7) ;
    // if(isSum(root) == true){
    //     cout << "Children Sum Property is satisfied" ;
    // }
    // else{
    //     cout << "Children Sum property is not Satisfied" ; 
    // }
    
    return 0 ;
}

