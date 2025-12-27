#include <vector>
#include <string>
#include <cstdio>

struct ListNode {
  int data;
  ListNode* next;

  ListNode(int data) : data(data), next(nullptr) {}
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

ListNode* RotateRight(ListNode* head, int k) {
  if (!head) return nullptr;

  ListNode* left = head;
  ListNode* tail = head;
  int n = 1;
  while (tail->next) {
    tail = tail->next;
    ++n;
  }
  int m = k % n;
  if (m == 0) return head;

  ListNode* right = head;
  for (int i = 0; i < m; ++i) {
    right = right->next;
  }
  ListNode* prev = tail;
  while (right) {
    prev = left;
    left = left->next;
    right = right->next;
  }

  tail->next = head;
  prev->next = nullptr;
  return left;
}

int main(int argc, char** argv)
{
  ListNode* l = CreateListByVector({ 1, 2, 3, 4, 5 });
  PrintListNode(l, "before: ");

  l = RotateRight(l, 100);
  
  PrintListNode(l, "after: ");

  ReleaseListNode(l);
  return 0;
}
