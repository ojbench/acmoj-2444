#include <iostream>
#include <vector>
#include <unordered_map>
#include <sstream>

using namespace std;

struct TreeNode{
    int val;
    TreeNode* left;
    TreeNode* right;
    TreeNode(): val(-1), left(nullptr), right(nullptr){};
    TreeNode(int x): val(x), left(nullptr), right(nullptr){};
    TreeNode(int x,TreeNode* l,TreeNode* r): val(x),left(l), right(r){};
};

TreeNode* buildTree(vector<int>& data, int& index){
    if(data.empty() || data[index] == -1){
        index++;
        return nullptr;
    }

    TreeNode* root = new TreeNode(data[index]);
    index++;

    root->left = buildTree(data, index);
    root->right = buildTree(data, index);

    return root;
}

void dfs(TreeNode* root, int dp, unordered_map<int, int>& d, unordered_map<int, int>& p){
    if(root == nullptr) return;
    d[root->val] = dp;

    if(root->left) p[root->left->val] = root->val;
    if(root->right) p[root->right->val] = root->val;

    dp++;
    dfs(root->left, dp, d, p);
    dfs(root->right, dp, d, p);
}

void deleteTree(TreeNode* root){
    if(root == nullptr) return;

    deleteTree(root->left);
    deleteTree(root->right);

    delete root;
    root = nullptr;
}

int main(){
    int n;
    vector<int> data1;
    vector<int> data2;

    cin >> n;
    for(int i = 0; i < n; i++){
        int tmp1, tmp2;
        cin >> tmp1 >> tmp2;
        data1.push_back(tmp1);
        data2.push_back(tmp2);
    }

    cin.ignore();
    vector<int> rootData;
    string input;
    getline(cin, input);
    stringstream ss(input);
    int tmp;
    while(ss >> tmp){
        rootData.push_back(tmp);
    }

    int index = 0;
    TreeNode* root = buildTree(rootData, index);

    unordered_map<int, int> depth;
    unordered_map<int, int> parent;

    int dp_init = 0;
    dfs(root, dp_init, depth, parent);

    for(int i = 0; i < n; i++){
        if(depth[data1[i]] == depth[data2[i]] && parent[data1[i]] != parent[data2[i]]){
            cout << 1 << endl;
        }
        else cout << 0 << endl;
    }

    deleteTree(root);

    return 0;
}