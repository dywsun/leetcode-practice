#include <vector>
#include <cstdio>

int MaxArea(const std::vector<int>& height) {
  if (height.size() < 2) return -1;
  
  int left = 0;
  int right = static_cast<int>(height.size() - 1);
  int max = 0;

  while (left < right) {
    int len = right - left;
    int cur_area = len * std::min(height[left], height[right]);
    max = std::max(cur_area, max);
    if (left <= right) {
      ++left;
      while (left < right && height[left - 1] >= height[left]) ++left;
    } else {
      --right;
      while (left < right && height[right + 1] >= height[right]) --right;
    }
  }

  return max;
}

int MaxAreaPoorMethod(const std::vector<int>& height) {
  if (height.size() < 2) return -1;
  int max = 0;
  int right = static_cast<int>(height.size() - 1);
  for (int i = 0; i < right; ++i) {
    for (int j = i + 1; j <= right; ++j) {
      int len = j - i;
      max = std::max(max, len * std::min(height[i], height[j]));
    }
  }
  return max;
}

int main(int argc, char** argv)
{
  std::vector<int> height{ 1, 8, 6, 2, 5, 4, 8, 3, 7 };
  printf("result: %d\n", MaxArea(height));
  printf("result: %d\n", MaxAreaPoorMethod(height));
  return 0;
}
