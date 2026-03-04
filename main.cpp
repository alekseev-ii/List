#include <cstddef>
#include <iostream>
#include "List.h"

template< class T >
List< T > * convert(T * array, size_t s);

void square(int &a)
{
  a *= a;
}

int main()
{
  int arr[] = {0, 1, 2, 3, 4, 5, 6, 7, 8, 9};
  List< int > * head = convert(arr, 10);
  traverse< int, void (*)(int&) >(square, head, head->prev);
  print_list< int >(std::cout, head, head->prev);
}

template< class T >
List< T > * convert(T * array, size_t s)
{
  List< T > * head = new List< T >();
  head->val = array[0];
  fake(head);
  //head->next = head;
  List< T > * current = head;
  for (size_t i = 1; i < s; ++i) {
    after(current, array[i]);
    current = current->next;
  }
  return head;
}
