#ifndef SORTS_H_
#define SORTS_H_

#include <algorithm>
#include <vector>

// Declarations

// Sorting algorithm functions - all take vector by reference and sort
// elements in the range [first, last] inclusive.

// BubbleSort - O(n^2) time complexity
void BubbleSort(std::vector<int>& items, int first, int last);

// InsertionSort - O(n^2) time complexity
void InsertionSort(std::vector<int>& items, int first, int last);

// MergeSort - O(n log n) time complexity, recursive
void MergeSort(std::vector<int>& items, int first, int last);

// IterativeMergeSort - O(n log n) time complexity, non-recursive
void IterativeMergeSort(std::vector<int>& items, int first, int last);

// QuickSort - O(n log n) average, O(n^2) worst case
void QuickSort(std::vector<int>& items, int first, int last);

// ShellSort - O(n^(3/2)) time complexity
void ShellSort(std::vector<int>& items, int first, int last);

// Helper functions
void Merge(std::vector<int>& items, int first, int mid, int last);
int Partition(std::vector<int>& items, int first, int last);


// Implementations

// BubbleSort
void BubbleSort(std::vector<int>& items, int first, int last) {
  bool swapped = true;
  while (swapped) {
    swapped = false;
    for (int i = first; i < last; i++) {
      if (items[i] > items[i + 1]) {
        std::swap(items[i], items[i + 1]);
        swapped = true;
      }
    }
    last--;  // Last element is now in place
  }
}

// InsertionSort
void InsertionSort(std::vector<int>& items, int first, int last) {
  for (int i = first + 1; i <= last; i++) {
    int next_item = items[i];
    int loc = i;
    while ((loc > first) && (items[loc - 1] > next_item)) {
      items[loc] = items[loc - 1];
      loc--;
    }
    items[loc] = next_item;
  }
}

// MergeSort Helper - Merge
void Merge(std::vector<int>& items, int first, int mid, int last) {
  std::vector<int> temp_array(last - first + 1);

  int first1 = first;    // Beginning of first subarray
  int last1 = mid;       // End of first subarray
  int first2 = mid + 1;  // Beginning of second subarray
  int last2 = last;      // End of second subarray

  int index = 0;  // Next available location in temp_array

  // While both subarrays are not empty, copy the smaller item
  while ((first1 <= last1) && (first2 <= last2)) {
    if (items[first1] <= items[first2]) {
      temp_array[index] = items[first1];
      first1++;
    } else {
      temp_array[index] = items[first2];
      first2++;
    }
    index++;
  }

  // Copy remaining elements from first subarray
  while (first1 <= last1) {
    temp_array[index] = items[first1];
    first1++;
    index++;
  }

  // Copy remaining elements from second subarray
  while (first2 <= last2) {
    temp_array[index] = items[first2];
    first2++;
    index++;
  }

  // Copy the result back into the original array
  for (index = first; index <= last; index++) {
    items[index] = temp_array[index - first];
  }
}

// MergeSort - recursive
void MergeSort(std::vector<int>& items, int first, int last) {
  if (first < last) {
    int mid = first + (last - first) / 2;
    MergeSort(items, first, mid);
    MergeSort(items, mid + 1, last);
    Merge(items, first, mid, last);
  }
}

// IterativeMergeSort - nonrecursive
void IterativeMergeSort(std::vector<int>& items, int first, int last) {
  int n = last - first + 1;
  if (n <= 1) {
    return;
  }

  // Allocate one extra vector for the entire operation
  std::vector<int> temp(items.begin() + first, items.begin() + last + 1);

  // Pointer to source and destination arrays (alternating)
  std::vector<int>* src = &items;
  std::vector<int>* dest = &temp;
  int src_offset = first;
  int dest_offset = 0;

  // Start with subarrays of size 1, double each iteration
  for (int width = 1; width < n; width *= 2) {
    // Merge subarrays of current width
    for (int i = 0; i < n; i += 2 * width) {
      int left = i;
      int mid = std::min(i + width, n);
      int right = std::min(i + 2 * width, n);

      // Merge [left, mid) and [mid, right) from src into destination
      int i1 = left;
      int i2 = mid;
      int j = left;

      while (i1 < mid && i2 < right) {
        if ((*src)[src_offset + i1] <= (*src)[src_offset + i2]) {
          (*dest)[dest_offset + j] = (*src)[src_offset + i1];
          i1++;
        } else {
          (*dest)[dest_offset + j] = (*src)[src_offset + i2];
          i2++;
        }
        j++;
      }

      while (i1 < mid) {
        (*dest)[dest_offset + j] = (*src)[src_offset + i1];
        i1++;
        j++;
      }

      while (i2 < right) {
        (*dest)[dest_offset + j] = (*src)[src_offset + i2];
        i2++;
        j++;
      }
    }

    // Swap source and destination for next iteration
    std::swap(src, dest);
    std::swap(src_offset, dest_offset);
  }

  // If result ended up in temp, copy back to items
  if (src != &items) {
    for (int i = 0; i < n; i++) {
      items[first + i] = temp[i];
    }
  }
}

// QuickSort Helper - Partition
int Partition(std::vector<int>& items, int first, int last) {
  // Choose middle element as pivot to avoid worst case on sorted data
  int mid = first + (last - first) / 2;
  std::swap(items[mid], items[last]);  // Move pivot to end

  int pivot = items[last];
  int i = first - 1;

  for (int j = first; j < last; j++) {
    if (items[j] <= pivot) {
      i++;
      std::swap(items[i], items[j]);
    }
  }
  std::swap(items[i + 1], items[last]);
  return i + 1;
}

// QuickSort
void QuickSort(std::vector<int>& items, int first, int last) {
  if (first < last) {
    int pivot_index = Partition(items, first, last);
    QuickSort(items, first, pivot_index - 1);
    QuickSort(items, pivot_index + 1, last);
  }
}

// ShellSort
void ShellSort(std::vector<int>& items, int first, int last) {
  int n = last - first + 1;

  // Start with a large gap, then reduce
  for (int gap = n / 2; gap > 0; gap /= 2) {
    // Do a gapped insertion sort for this gap size
    for (int i = first + gap; i <= last; i++) {
      int temp = items[i];
      int j;
      for (j = i; j >= first + gap && items[j - gap] > temp; j -= gap) {
        items[j] = items[j - gap];
      }
      items[j] = temp;
    }
  }
}

#endif  // SORTS_H_
