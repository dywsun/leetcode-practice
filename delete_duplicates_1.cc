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

ListNode* DeleteDuplicates(ListNode* head) {
  if (!head) return nullptr;
  ListNode dummy_head(0);
  dummy_head.next = head;
  ListNode* prev = &dummy_head;
  ListNode* cur = head;

  while (cur) {
    if (cur->next && cur->next->data == cur->data) {
      int data = cur->data;
      prev = cur;
      cur = cur->next->next;
      while (cur && cur->data == data)
        cur = cur->next;
      prev->next = cur;
    } else {
      prev = cur;
      cur = cur->next;
    }
  }

  return dummy_head.next;
}

int main(int argc, char** argv)
{
  ListNode* l = CreateListByVector({ 1, 1, 2, 2, 3, 4, 5, 5 });
  PrintListNode(l, "before: ");

  l = DeleteDuplicates(l);
  
  PrintListNode(l, "after: ");

  ReleaseListNode(l);
  return 0;
}
