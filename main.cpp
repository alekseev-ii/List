#include <cstddef>
#include <iostream>
#include "BiList.h"

template< class T >
BiList< T > * convert(T * array, size_t s);

void square(int & a)
{
  a *= a;
}

int main()
{
  int arr[] = {0, 1, 2, 3, 4, 5, 6, 7, 8, 9};
  BiList< int > * list = convert(arr, 10);
  try {
    traverse< int, void (*)(int &) >(square, list->next, list);
  } catch (...) {
    clear(list->next, list);
    rmfake(list);
    return 1;
  }
  print_list< int >(std::cout, list->next, list);
  clear(list->next, list);
  rmfake(list);
}

template< class T >
BiList< T > * convert(T * array, size_t s)
{
  BiList< T > * fake_node = fake< T >();
  BiList< T > * current = fake_node;
  try {
    for (size_t i = 0; i < s; ++i) {
      current = after(current, array[i]);
    }
  } catch (...) {
    clear(fake_node->next, fake_node);
    rmfake(fake_node);
    throw;
  }
  return fake_node;
}
