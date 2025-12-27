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

ListNode* SwapPairs(ListNode* head) {
  if (!head) return nullptr;

  int n = 2;
  ListNode* prev = nullptr;
  ListNode* left = head;
  ListNode* right = head;
  ListNode* prev_section_reverse_last_node = nullptr;
  ListNode* cur_section_reverse_last_node = head;
  ListNode* result = left;
  
  for (;;) {
    int i = 0; 
    for (; i < n && right; ++i) {
      right = right->next;
    }
    if (i != n) {
      if (prev_section_reverse_last_node) {
        prev_section_reverse_last_node->next = cur_section_reverse_last_node;
      }
      break;
    }

    while (left != right) {
      ListNode* next = left->next;
      left->next = prev;
      prev = left;
      left = next;
    }

    if (prev_section_reverse_last_node) {
      prev_section_reverse_last_node->next = prev;
    } else {
      result = prev;
    }
    prev_section_reverse_last_node = cur_section_reverse_last_node;
    cur_section_reverse_last_node = left;
  }

  return result;
}

int main(int argc, char** argv)
{
  ListNode* l = CreateListByVector({ 1, 2, 3, 4 });
  PrintListNode(l, "l: ");

  ListNode* result = SwapPairs(l);

  PrintListNode(l, "l: ");
  PrintListNode(result, "result: ");

  ReleaseListNode(result);
  return 0;
}
