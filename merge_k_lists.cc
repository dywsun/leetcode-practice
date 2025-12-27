#include <vector>
#include <queue>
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

struct CompareListNode {
  bool operator()(const ListNode* l, const ListNode* r) const {
    return r->data < l->data;
  }
};

ListNode* MergeKLists(const std::vector<ListNode*>& lists) {
  std::priority_queue<ListNode*, std::vector<ListNode*>, CompareListNode>
      min_heap;
  for (auto list : lists) {
    while (list) {
      min_heap.push(list);
      list = list->next;
    }
  }
  ListNode* head = min_heap.top();
  ListNode* cur = head;
  min_heap.pop();
  while (!min_heap.empty()) {
    cur->next = min_heap.top();
    cur = cur->next;
    min_heap.pop();
  }
  return head;
}

int main(int argc, char** argv)
{
  ListNode* l1 = CreateListByVector({ 1, 4, 5 });
  ListNode* l2 = CreateListByVector({ 1, 3, 4 });
  ListNode* l3 = CreateListByVector({ 2, 6 });
  std::vector<ListNode*> inputs{ l1, l2, l3 };

  PrintListNode(l1, "l1: ");
  PrintListNode(l2, "l2: ");
  PrintListNode(l3, "l3: ");

  ListNode* result = MergeKLists(inputs);

  PrintListNode(l1, "l1: ");
  PrintListNode(l2, "l2: ");
  PrintListNode(l3, "l3: ");
  PrintListNode(result, "result: ");

  ReleaseListNode(result);
  return 0;
}
