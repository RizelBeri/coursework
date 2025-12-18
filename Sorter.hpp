#pragma once

#include <cstddef>
// Перелік алгоритмів сортування
enum class SortAlgorithm { 
    Bubble, // Сортування бульбашкою
    Quick,  // Швидке сортування
    Merge   // Сортування злиттям
};
// Перелік політик сортування
enum class SortPolicy { 
    Ascending,  // За зростанням
    Descending  // За спаданням
};
template <typename T>
class Sorter {
public:
    /*  Конструктор за замовчуванням
        Алгоритм: Ініціалізує порожній об'єкт Sorter*/
    Sorter();

    /*  Конструктор копіювання
        Алгоритм: Створює копію іншого об'єкта Sorter*/ 
    Sorter(const Sorter& other);

    /*  Конструктор переміщення
        Алгоритм: Переміщує ресурси з іншого об'єкта*/ 
    Sorter(Sorter&& other);

    /* Деструктор
        Алгоритм: Звільняє ресурси об'єкта*/ 
    ~Sorter();

    Sorter& operator =(const Sorter& other);

    //  Універсальний метод сортування з вибором алгоритму та політики
    void sort(T* arr, size_t size, SortAlgorithm algo = SortAlgorithm::Quick, SortPolicy policy = SortPolicy::Ascending) const;
private:
    
    static bool compare (const T& a, const T& b, SortPolicy policy);//  Компаратор для елементів.

    static void swap(T& a, T& b);//  Обмін значеннями двох елементів

    // Реалізації алгоритмів
    void bubbleSort(T* arr, size_t size, SortPolicy pol) const;//  Реалізація сортування бульбашкою.
    void quickSort(T* arr, int left, int right, SortPolicy pol) const;//  Реалізація алгоритму QuickSort.
    void mergeSort(T* arr, int left, int right, SortPolicy pol) const;//  Реалізація MergeSort.

    void merge(T* arr, int left, int mid, int right, SortPolicy pol) const; //  Злиття двох відсортованих частин масиву.
};

// === РЕАЛІЗАЦІЯ === 

template < typename T >
Sorter<T>::Sorter() {}

template < typename T >
Sorter<T>::Sorter(const Sorter&) {}

template < typename T >
Sorter<T>::Sorter(Sorter&&) {}

template < typename T >
Sorter<T>::~Sorter() {}

/*Алгоритм: Порівнює два значення відповідно до політики сортування.
   Повертає true, якщо елементи потрібно поміняти місцями.*/
template < typename T >
bool Sorter<T>::compare(const T& a, const T& b, SortPolicy policy) {
    return (policy == SortPolicy::Ascending ? a > b : a < b);
}

// Алгоритм: Використовує тимчасову змінну для обміну
template < typename  T>
void Sorter<T>::swap(T& a, T&b) {
    T tmp = a;
    a = b;
    b = tmp;
}

/* Алгоритм: Викликає відповідний алгоритм сортування згідно параметрів
arr - вказівник на початок масиву
size - розмір масиву
algo - алгоритм сортування
pol - політика сортування*/
template < typename T>
void Sorter<T>::sort(T* arr, size_t size, SortAlgorithm algo, SortPolicy policy) const {
    switch (algo) {
        case SortAlgorithm::Bubble:bubbleSort(arr, size, policy);
        break;

        case SortAlgorithm::Quick:quickSort(arr, 0, size - 1, policy);
        break;

        case SortAlgorithm::Merge:mergeSort(arr, 0, size - 1, policy);
        break;
    
    }
}

// === Bubble Sort ===
/* Алгоритм: Повторно проходить масив, обмінюючи сусідні елементи,доки масив не стане впорядкованим.
        arr - масив
        size - розмір масиву
        pol - політика сортування
    */
template < typename T >
void Sorter<T>::bubbleSort(T* arr, size_t size, SortPolicy pol) const {
    for (size_t i = 0; i < size; ++i)
        for(size_t j = 0; j + 1 < size - i; ++j)
            if(compare(arr[j], arr[j+1], pol))
                swap(arr[j], arr[j + 1]);
}

// === Quick Sort ===
/* Алгоритм: Рекурсивно ділить масив на частини відносно опорного елемента та впорядковує їх.
        left/right - межі підмасиву*/
template < typename T >
void Sorter<T>::quickSort(T* arr, int left, int right, SortPolicy pol) const {
    if (left >= right) return;

    T pivot = arr[(left + right) / 2];
    int i = left, j = right;

    while (i < j) {
        while (compare(pivot, arr[i], pol)) i++;     
        while (compare(arr[j], pivot, pol)) j--;

        if (i <= j) {
            swap(arr[i], arr[j]);
            i++; j--;
        }
    }

    if (left < j) quickSort(arr, left, j, pol);
    if (i < right) quickSort(arr, i, right, pol);
}

// === Merge Sort ===
/* Алгоритм: Рекурсивно ділить масив на половини, сортує їх, а потім зливає у відсортований масив.*/
template < typename T >
void Sorter<T>::mergeSort(T* arr, int left, int right, SortPolicy pol) const {
    if (left >= right) return;

    int mid = (left + right) / 2;

    mergeSort(arr, left, mid, pol);
    mergeSort(arr, mid + 1, right, pol);

    merge(arr, left, mid, right, pol);
}

// Алгоритм: Створює допоміжні масиви для обох половин,поелементно копіює їх назад у основний масив.
template < typename T >
void Sorter<T>::merge(T* arr, int left, int mid, int right, SortPolicy pol) const {
    int n1 = mid - left + 1;
    int n2 = right - mid;

    T* L = new T[n1];
    T* R = new T[n2];

    for (int i = 0; i < n1; ++i) L[i] = arr[left + i];
    for (int i = 0; i < n2; ++i) R[i] = arr[mid + 1 + i];

    int i = 0, j = 0, k = left;

    while (i < n1 && j < n2) {
        if (!compare(L[i], R[j], pol))
            arr[k++] = L[i++];
        else
            arr[k++] = R[j++];
    }

    while (i < n1) arr[k++] = L[i++];
    while (j < n2) arr[k++] = R[j++];

    delete[] L;
    delete[] R;
}