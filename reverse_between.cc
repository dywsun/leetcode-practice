// Given the head of a singly linked list and two integers left and right where left <= right,
// reverse the nodes of the list from position left to position right, and return the reversed list.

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

ListNode* ReverseBetween(ListNode* head, int left, int right) {
  if (!head) return nullptr;
  if (left == 0) return head;
  if (left == right) return head;

  ListNode* l = head;
  ListNode dummy_head(0);
  dummy_head.next = head;
  ListNode* l_prev = &dummy_head;
  int i = 1;
  for (; i < left && l; ++i) {
    l_prev = l;
    l = l->next;
  }
  if (!l) return head;
  ListNode* r = l->next;
  for (i = i + 1; i < right && r; ++i) {
    r = r->next;
  }
  if (!r) return head;

  ListNode* r_next = r->next;
  ListNode* prev = nullptr;
  ListNode* cur = l;
  while (cur != r_next) {
    ListNode* next = cur->next;
    cur->next = prev;
    prev = cur;
    cur = next;
  }
  l_prev->next = r;
  l->next = r_next;

  return dummy_head.next;
}

int main(int argc, char** argv)
{
  ListNode* l = CreateListByVector({ 1, 2, 3, 4, 6, 8 });
  PrintListNode(l, "before: ");

  l = ReverseBetween(l, 2, 5);
  
  PrintListNode(l, "after: ");

  ReleaseListNode(l);
  return 0;
}
