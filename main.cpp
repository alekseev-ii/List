#include <cstddef>
#include <iostream>
#include "List.h"
#include "../../../../Program Files/JetBrains/CLion 2025.2/bin/mingw/lib/gcc/x86_64-w64-mingw32/13.1.0/include/c++/array"

template< class T >
List< T > * convert(T * array, size_t s);

void square(int & a)
{
  a *= a;
}

int main()
{
  int arr[] = {0, 1, 2, 3, 4, 5, 6, 7, 8, 9};
  List< int > * list = convert(arr, 10);
  try {
    traverse< int, void (*)(int &) >(square, list->next, list);
  } catch (...) {
    clear_all(list);
    return 1;
  }
  print_list< int >(std::cout, list->next, list);
  clear_all(list);
}

template< class T >
List< T > * convert(T * array, size_t s)
{
  List< T > * head = new List< T >();
  head->next = head;
  head->prev = head;
  List< T > * fake_node = nullptr;
  try {
    fake_node = fake(head);
  } catch (...) {
    delete head;
    throw;
  }
  head->val = array[0];
  List< T > * current = head;
  try {
    for (size_t i = 1; i < s; ++i) {
      current = after(current, array[i]);
    }
  } catch (...) {
    clear_all(fake_node);
    throw;
  }
  return fake_node;
}
