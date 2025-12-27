// Given the head of a singly linked list where elements are sorted in ascending order,
// convert it to a height-balanced binary search tree.

#include <vector>
#include <string>
#include <cstdio>
#include <queue>

struct ListNode {
  int data;
  ListNode* next;

  ListNode(int data) : data(data), next(nullptr) {}
};

struct TreeNode {
  int data;
  TreeNode* left;
  TreeNode* right;

  TreeNode(int data) : data(data), left(nullptr), right(nullptr) {}
};

void PrintListNode(ListNode* l, const char* prefix) {
  printf("%s", prefix);
  while (l) {
    printf("%d ", l->data);
    l = l->next;
  }
  printf("\n");
}

ListNode* CreateListByVector(const std::vector<int>& v) {
  if (v.empty()) return nullptr;
  ListNode dummy_head(0);
  ListNode* cur = &dummy_head;
  for (auto data : v) {
    cur->next = new ListNode(data);
    cur = cur->next;
  }
  return dummy_head.next;
}

void ReleaseListNode(ListNode* l) {
  while (l) {
    ListNode* next = l->next;
    free(l);
    l = next;
  }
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
TreeNode* SortedListToBST(ListNode* left, ListNode* right) {
  if (!left) return nullptr;
  if (left == right) return nullptr;
  if (left->next == right) return new TreeNode(left->data);

  ListNode* cur = left;
  ListNode* d_cur = left;
  while (d_cur != right && d_cur->next != right) {
    cur = cur->next;
    d_cur = d_cur->next->next;
  }
  TreeNode* root = new TreeNode(cur->data);
  root->left = SortedListToBST(left, cur);
  root->right = SortedListToBST(cur->next, right);
  return root;
}

TreeNode* SortedListToBST(ListNode* head) {
  return SortedListToBST(head, nullptr);
}

int main(int argc, char** argv)
{
  ListNode* l = CreateListByVector({ -10, -3, 0, 5, 9, 10 });
  PrintListNode(l, "before: ");

  TreeNode* root = SortedListToBST(l);
  
  PrintListNode(l, "after: ");
  printf("inorder traverse: ");
  InorderTraverse(root);
  printf("\n");
  LevelTraverse(root);
  printf("\n");

  ReleaseListNode(l);
  ReleaseBinaryTree(root);
  return 0;
}
