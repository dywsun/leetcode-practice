#include <vector>
#include <string>
#include <cstdio>

struct ListNode {
  int data;
  ListNode* next;

  ListNode(int data) : data(data), next(nullptr) {}
};

ListNode* CopyList(ListNode* l) {
  ListNode dummy_head(0);
  ListNode* cur = &dummy_head;
  while (l) {
    cur->next = new ListNode(l->data);
    l = l->next;
    cur = cur->next;
  }
  return dummy_head.next;
}

ListNode* AddTwoNumbers(ListNode* l1, ListNode* l2) {
  ListNode result_list_head(0);
  if (!l1 && !l2) return nullptr;
  else if (l1 && !l2) return CopyList(l1);
  else if (!l1 && l2) return CopyList(l2);

  ListNode* cur = l1;
  ListNode* result_cur = &result_list_head;
  bool is_left = false;
  while (cur) {
    int data = is_left ? 1 : 0;
    if (l1) {
      data += l1->data;
      l1 = l1->next;
    }
    if (l2) {
      data += l2->data;
      l2 = l2->next;
    }
    cur = l1 ? l1 : l2;
    is_left = static_cast<bool>(data / 10);
    data %= 10;
    result_cur->next = new ListNode(data);
    result_cur = result_cur->next;
  }
  if (is_left) result_cur->next = new ListNode(1);

  return result_list_head.next;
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

void PrintListNode(ListNode* l, const char* prefix) {
  printf("%s", prefix);
  while (l) {
    printf("%d ", l->data);
    l = l->next;
  }
  printf("\n");
}

void ReleaseListNode(ListNode* l) {
  while (l) {
    ListNode* next = l->next;
    free(l);
    l = next;
  }
}

int main(int argc, char** argv)
{
  ListNode* l1 = CreateListByVector({ 5, 4, 3, 5 });
  ListNode* l2 = CreateListByVector({ 5 });
  
  printf("before:\n");
  PrintListNode(l1, "l1: ");
  PrintListNode(l2, "l2: ");

  ListNode* result = AddTwoNumbers(l1, nullptr);

  printf("after:\n");
  PrintListNode(l1, "l1: ");
  PrintListNode(l2, "l2: ");
  PrintListNode(result, "result: ");

  ReleaseListNode(l1);
  ReleaseListNode(l2);
  ReleaseListNode(result);
  return 0;
}
