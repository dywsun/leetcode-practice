// Given the head of a singly linked list where elements are sorted in ascending order,
// convert it to a height-balanced binary search tree.

#include <vector>
#include <string>
#include <cstdio>
#include <queue>
#include <sstream>

struct TreeNode {
  int data;
  TreeNode* left;
  TreeNode* right;

  TreeNode(int data) : data(data), left(nullptr), right(nullptr) {}
};

TreeNode* CreateBinaryTree(const std::vector<std::string>& array) {
  TreeNode dummy(0);
  TreeNode** node = &dummy.left;
  std::queue<TreeNode**> q;
  q.push(node);
  auto it = array.begin();
  while (!q.empty() && it != array.end()) {
    TreeNode** node_ptr = q.front();
    q.pop();
    if(*it != "null") {
      std::istringstream iss(*it);
      int data;
      iss >> data;
      *node_ptr = new TreeNode(data);
      q.push(&((*node_ptr)->left));
      q.push(&((*node_ptr)->right));
    }
    ++it;
  }
  return dummy.left;
}

void InorderTraverse(TreeNode* root) {
  if (!root) return ;

  InorderTraverse(root->left);
  printf("%d ", root->data);
  InorderTraverse(root->right);
}

void LevelTraverse(TreeNode* root) {
  if (!root) return ;
  std::queue<std::vector<TreeNode*>> q;
  q.push({root});
  int level = 1;
  while (!q.empty()) {
    auto level_all_nodes = q.front();
    q.pop();
    printf("\nlevel=%d: ", level);
    std::vector<TreeNode*> cur_nodes;
    for (auto node : level_all_nodes) {
      if (node) {
        printf("%d ", node->data);
        cur_nodes.push_back(node->left);
        cur_nodes.push_back(node->right);
      }
      else
        printf("nullptr ");
    }
    if (!cur_nodes.empty()) {
      ++level;
      q.push(cur_nodes);
    }
  }
}

void ReleaseBinaryTree(TreeNode* root) {
  if (!root) return ;
  ReleaseBinaryTree(root->left);
  ReleaseBinaryTree(root->right);
  free(root);
}

// [left, right)
TreeNode* Flatten1(TreeNode* root) {
  if (!root) return nullptr;
  TreeNode* node = Flatten1(root->left);
  TreeNode* right = root->right;
  if (node) {
    node->right = right;
    root->right = root->left;
    root->left = nullptr;
  }
  TreeNode* r = Flatten1(right);
  if (r) return r;
  if (node) return node;
  return root;
}

TreeNode* Flatten(TreeNode* root) {
  TreeNode* res = root;
  Flatten1(root);
  return res;
}

void PrintListNode(TreeNode* root) {
  while (root) {
    printf("%d ", root->data);
    root = root->right;
  }
  printf("\n");
}

int main(int argc, char** argv)
{
  TreeNode* r = CreateBinaryTree({"1", "2", "null", "3", "4", "null", "6"});
  printf("inorder traverse: ");
  InorderTraverse(r);
  printf("\n");
  LevelTraverse(r);
  printf("\n");

  TreeNode* res = Flatten(r);

  PrintListNode(res);

  ReleaseBinaryTree(r);
  return 0;
}
