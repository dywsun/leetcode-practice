#include <vector>
#include <memory>
#include <cstdio>
#include <cstdlib>

struct list {
  list(int data) : next(nullptr), data(data) { }
  list* next;
  int data;
};

list* n_reverse_list(list* l, int n) {
  if (!l) return nullptr;

  list* reverse_head = l;
  list* prev = nullptr;
  list* left = l;
  list* right = l;
  list* prev_section_reverse_last_node = nullptr;
  list* cur_section_reverse_last_node = l;

  for (;;) {
    int i = 0;
    for (; i < n && right; ++i) {
      right = right->next;
    }
    if (i != n) {
      if (prev_section_reverse_last_node) {
        prev_section_reverse_last_node->next = left;
      }
      break;
    }

    while (left != right) {
      list* next = left->next;
      left->next = prev;
      prev = left;
      left = next;
    }

    if (prev_section_reverse_last_node) {
      prev_section_reverse_last_node->next = prev;
    } else {
      reverse_head = prev;
    }
    prev_section_reverse_last_node = cur_section_reverse_last_node;
    cur_section_reverse_last_node = left;
  }

  return reverse_head;
}

int main(int argc, char** argv)
{
  if (argc < 3) {
    printf("%s size n\n", *argv);
    exit(1);
  }
  int size = atoi(argv[1]);
  int n = atoi(argv[2]);

  std::vector<list> nodes;
  nodes.reserve(size);

  for (int i = 0; i < size; ++i) {
    nodes.emplace_back(i + 1);
  }

  for (int i = 1; i < size; ++i) {
    nodes[i - 1].next = &nodes[i];
  }

  list* l = &*nodes.begin();
  list* tmp = l;
  while (tmp) {
    printf("%d\t", tmp->data);
    tmp = tmp->next;
  }
  printf("\n");
  
  list* r_l = n_reverse_list(l, n);

  tmp = r_l;
  while (tmp) {
    printf("%d\t", tmp->data);
    tmp = tmp->next;
  }
  printf("\n");
  
  return 0;
}
