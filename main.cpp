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
    clear_all(list);
    return 1;
  }
  print_list< int >(std::cout, list->next, list);
  clear_all(list);
}

template< class T >
BiList< T > * convert(T * array, size_t s)
{
  BiList< T > * fake_node = create_bi_fake_list(array[0]);
  BiList< T > * current = fake_node->next;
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
