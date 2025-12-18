#include "Sorter.hpp"
#include <iostream>

using namespace std;

// Структура Student
// Призначення: демонстрація універсальності шаблонного класу Sorter<T>
struct Student {
  string name;
  int grade;

  // оператори порівняння, необхідні для сортування
  bool operator>(const Student &other) const { return grade > other.grade; }

  bool operator<(const Student &other) const { return grade < other.grade; }
};

// Функція виводу масиву
template <typename T> void printArray(const T *arr, size_t size) {
  for (size_t i = 0; i < size; ++i)
    cout << arr[i] << " ";
  cout << endl;
}

// Головна функція
int main() {
  // Демонстрація роботи з користувацьким типом

  // Створюємо масив студентів з іменами та оцінками
  Student students[] = {{"Ivan", 75},
                        {"Anna", 90},
                        {"Oleh", 82},
                        {"Rostyslav", 60},
                        {"Diana", 75}};

  size_t count = 5;

  Sorter<Student>
      studentSorter; // Створюємо об'єкт сортувальника для типу Student

  cout << "\nСтуденти до сортування:\n";
  for (size_t i = 0; i < count; ++i)
    cout << students[i].name << " (" << students[i].grade << ") ";
  cout << endl;

  // Сортування студентів за спаданням оцінки
  studentSorter.sort(students, count, SortAlgorithm::Merge,SortPolicy::Descending);

  cout << "Студенти після сортування (Merge, Descending):\n";
  for (size_t i = 0; i < count; ++i)
    cout << students[i].name << " (" << students[i].grade << ") ";
  cout << endl;

  return 0;
}
