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

ListNode* RemoveNthFromEnd(ListNode* head, int n) {
  ListNode dummy_head(0);
  dummy_head.next = head;
  ListNode* prev = &dummy_head;
  ListNode* left = head;
  ListNode* right = head;
  int i = 0;
  for (; i < n && right; ++i) {
    right = right->next;
  }
  if (i != n) return head;

  while (right) {
    prev = left;
    left = left->next;
    right = right->next;
  }

  prev->next = left->next;
  free(left);

  return dummy_head.next;
}

int main(int argc, char** argv)
{
  ListNode* l = CreateListByVector({ 1, 2, 3, 4, 5 });
  PrintListNode(l, "before: ");

  l = RemoveNthFromEnd(l, 5);
  
  PrintListNode(l, "after: ");

  ReleaseListNode(l);
  return 0;
}
