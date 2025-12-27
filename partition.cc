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

ListNode* Partition(ListNode* head, int x) {
  if (!head) return nullptr;
  ListNode* cur = head;
  ListNode dummy_head(0);
  dummy_head.next = head;
  ListNode* prev = &dummy_head;
  while (cur && cur->data < x) {
    prev = cur;
    cur = cur->next;
  }
  if (!cur) return head;
  ListNode* node = cur;
  ListNode* pprev = cur;
  cur = cur->next;
  while (cur) {
    if (cur->data < x) {
      prev->next = cur;
      pprev->next = cur->next;
      cur->next = node;
      prev = cur;
      cur = pprev->next;
    } else {
      pprev = cur;
      cur = cur->next;
    }
  }
  return head;
}

int main(int argc, char** argv)
{
  ListNode* l = CreateListByVector({ 1, 6, 3, 2, 6, 2, 1, 5, 2, 8 });
  PrintListNode(l, "before: ");

  l = Partition(l, 3);
  
  PrintListNode(l, "after: ");

  ReleaseListNode(l);
  return 0;
}
