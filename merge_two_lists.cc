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

ListNode* MergeTwoLists(ListNode* list1, ListNode* list2) {
  if (!list2) return list1;
  if (!list1) return list2;

  // preprocess
  ListNode* head = nullptr;
  ListNode* prev = nullptr;
  ListNode* cur = nullptr;
  ListNode* compare = nullptr;
  if (list1->data <= list2->data) {
    head = list1;
    prev = list1;
    cur = list2;
    compare = list1->next;
  } else {
    head = list2;
    prev = list2;
    cur = list1;
    compare = list2->next;
  }
  prev->next = cur;
  while (compare) {
    int cmp_value = compare->data;
    while (cur && cur->data <= cmp_value) {
      prev = cur;
      cur = cur->next;
    }
    prev->next = compare;
    prev = compare;
    ListNode* tmp = compare->next;
    compare = cur;
    cur = tmp;
  }
  return head;
}

int main(int argc, char** argv)
{
  ListNode* l1 = CreateListByVector({ 1, 2, 4 });
  ListNode* l2 = CreateListByVector({ 1 });

  PrintListNode(l1, "l1: ");
  PrintListNode(l2, "l2: ");

  ListNode* l = MergeTwoLists(l1, l2);

  PrintListNode(l1, "l1: ");
  PrintListNode(l2, "l2: ");
  PrintListNode(l, "result: ");

  ReleaseListNode(l);
  
  return 0;
}
