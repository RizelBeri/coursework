#include <algorithm>
#include <chrono>
#include <iostream>
#include <vector>

#include "Sorter.hpp"

using namespace std;
using namespace std::chrono;

/*
    Допоміжна функція:
    Призначення: Вивід масиву у консоль
*/
void printArray(const vector<int> &v) {
  for (size_t i = 0; i < v.size(); ++i)
    cout << v[i] << " ";
  cout << endl;
}

/*
    Допоміжна функція:
    Призначення: Перевіряє, чи масив відсортований за зростанням
*/
bool isSortedAscending(const vector<int> &v) {
  for (size_t i = 1; i < v.size(); ++i)
    if (v[i - 1] > v[i])
      return false;
  return true;
}

/*
    Допоміжна функція:
    Призначення: Перевіряє, чи масив відсортований за спаданням
*/
bool isSortedDescending(const vector<int> &v) {
  for (size_t i = 1; i < v.size(); ++i)
    if (v[i - 1] < v[i])
      return false;
  return true;
}

// Перевірка коректності роботи всіх алгоритмів сортування
void testCorrectness() {
  cout << "\nTest 1: Sorting correctness\n";

  Sorter<int> sorter;

  vector<int> data = {5, 1, 4, 2, 8, 0, -3};

  vector<int> bubble_asc = data;
  vector<int> quick_asc = data;
  vector<int> merge_asc = data;

  cout << "Unsorted array: ";
  printArray(data);
  sorter.sort(bubble_asc.data(), bubble_asc.size(), SortAlgorithm::Bubble);
  sorter.sort(quick_asc.data(), quick_asc.size(), SortAlgorithm::Quick);
  sorter.sort(merge_asc.data(), merge_asc.size(), SortAlgorithm::Merge);

  vector<int> bubble_desc = data;
  vector<int> quick_desc = data;
  vector<int> merge_desc = data;

  sorter.sort(bubble_desc.data(), bubble_desc.size(), SortAlgorithm::Bubble,
              SortPolicy::Descending);
  sorter.sort(quick_desc.data(), quick_desc.size(), SortAlgorithm::Quick,
              SortPolicy::Descending);
  sorter.sort(merge_desc.data(), merge_desc.size(), SortAlgorithm::Merge,
              SortPolicy::Descending);

  cout << "Bubble sorted descending: ";
  printArray(bubble_asc);

  cout << "Quick sorted descending: ";
  printArray(quick_asc);

  cout << "Merge sorted descending: ";
  printArray(merge_asc);

  cout << "Bubble sort result: "
       << (isSortedAscending(bubble_asc) ? "OK" : "ERROR") << endl;
  cout << "Quick sort result:  "
       << (isSortedAscending(quick_asc) ? "OK" : "ERROR") << endl;
  cout << "Merge sort result:  "
       << (isSortedAscending(merge_asc) ? "OK" : "ERROR") << endl;

  cout << "Bubble sorted ascending: ";
  printArray(bubble_desc);

  cout << "Quick sorted ascending: ";
  printArray(quick_desc);

  cout << "Merge sorted ascending: ";
  printArray(merge_desc);

  cout << "Bubble sort result: "
       << (isSortedDescending(bubble_desc) ? "OK" : "ERROR") << endl;
  cout << "Quick sort result:  "
       << (isSortedDescending(quick_desc) ? "OK" : "ERROR") << endl;
  cout << "Merge sort result:  "
       << (isSortedDescending(merge_desc) ? "OK" : "ERROR") << endl;
}

/*
    ТЕСТ №2
    Призначення: Порівняння часу роботи алгоритмів сортування
*/
void testPerformance() {
  cout << "\nTest 2: Performance comparison\n";

  const size_t SIZE = 10000;
  vector<int> data(SIZE);

  srand(42); // Фіксований seed
  for (auto &x : data)
    x = rand() % 200001 - 100000; // Діапазон від -100000 до 100000

  Sorter<int> sorter;

  vector<int> bubble = data;
  vector<int> quick = data;
  vector<int> merge = data;

  // high_resolution_clock - високоточний таймер з <chrono>
  // Використовується для точного вимірювання часу виконання коду
  auto start = high_resolution_clock::now(); // Початок вимірювання часу
                                             // виконання алгоритму
  sorter.sort(bubble.data(), bubble.size(), SortAlgorithm::Bubble);
  auto end = high_resolution_clock::now(); // Кінець вимірювання
  cout << "Bubble sort time: " << duration<double, milli>(end - start).count()<< " ms\n";

  start = high_resolution_clock::now(); // Початок вимірювання часу виконання
                                        // алгоритму
  sorter.sort(quick.data(), quick.size(), SortAlgorithm::Quick);
  end = high_resolution_clock::now(); // Кінець вимірювання
  cout << "Quick sort time:  " << duration<double, milli>(end - start).count()<< " ms\n";

  start = high_resolution_clock::now(); // Початок вимірювання часу виконання
                                        // алгоритму
  sorter.sort(merge.data(), merge.size(), SortAlgorithm::Merge);
  end = high_resolution_clock::now();
  cout << "Merge sort time:  " << duration<double, milli>(end - start).count()<< " ms\n";
}

/*
    ТЕСТ №3
    Призначення: Порівняння власної реалізації з std::sort
*/
void testWithStdSort() {
  cout << "\nTest 3: Comparison with std::sort\n";

  const size_t SIZE = 100000; // Великий масив для порівняння ефективності
  vector<int> data(SIZE);     // Масив випадкових чисел

  srand(123); // Фіксований seed
  for (auto &x : data)
    x = rand() % 2000001 - 1000000; // Числа у діапазоні [-1000000, 1000000]

  // Копіюємо дані для власного сортування та для std::sort
  vector<int> custom = data;
  vector<int> stl = data;

  Sorter<int> sorter; // Об'єкт сортувальника для власної реалізації QuickSort

  // Власний QuickSort
  auto start = high_resolution_clock::now();
  sorter.sort(custom.data(), custom.size(), SortAlgorithm::Quick);
  auto end = high_resolution_clock::now();
  cout << "Custom QuickSort time: "
       << duration<double, milli>(end - start).count() << " ms\n";

  // Стандартна бібліотечна функція std::sort
  start = high_resolution_clock::now();
  sort(stl.begin(), stl.end());
  end = high_resolution_clock::now();
  cout << "std::sort time: " << duration<double, milli>(end - start).count()
       << " ms\n";

  // Перевіряємо, чи результати сортування збігаються
  cout << "Results are identical: " << ((custom == stl) ? "YES" : "NO") << endl;
}

int main() {
  testCorrectness();
  testPerformance();
  testWithStdSort();

  return 0;
}
