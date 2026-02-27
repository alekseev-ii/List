#include <cstddef>
#include <iostream>
#include "List.h"

template< class T >
List< T > * convert(T * array);

template< class T >
auto print(T & obj)
{
  std::sout << obj;
}

int main()
{
  int arr[] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10};
  List< int > * list = convert(arr);
  traverse(print, list, list->)
}

template< class T >
List< T > * convert(T * array, size_t s)
{
  List< T > * head = new List< T >();
  head->val = array[0];
  fake(head);
  head->next = head;
  for (size_t i = 1; i < s; ++i) {
    after(head, array[i]);
  }
  return head;
}
