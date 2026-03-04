#ifndef LIST_H
#define LIST_H
#include <iostream>

template< class T >
struct List {
  T val;
  List * next, * prev;
};

template< class T >
List< T > * fake(List< T > * head)
{
  List< T > * res = static_cast< List< T > * >(::operator new(sizeof(List< T >)));
  res->next = head;
  res->prev = head->prev ? head->prev : head;
  head->next = head->next ? head->next : res;
  head->prev = res;
  return res;
}

template< class T >
List< T > * rmfake(List< T > * fake) noexcept
{
  List< T > * head = fake->next;
  head->prev = fake->prev;
  fake->prev->prev = head;
  ::operator delete(fake);
  return head;
}

template< class T >
List< T > * before(List< T > * element, const T & value)
{
  List< T > * res = new List< T >();
  res->val = value;
  List< T > * prev = element->prev;
  prev->next = res;
  res->prev = prev;
  element->prev = res;
  res->next = element;
  return res;
}

template< class T >
List< T > * after(List< T > * element, const T & value)
{
  List< T > * res = new List< T >();
  res->val = value;
  List< T > * next = element->next;
  next->prev = res;
  res->next = next;
  res->prev = element;
  element->next = res;
  return res;
}

template< class T >
List< T > * remove(List< T > * element) noexcept
{
  List< T > * prev = element->prev;
  List< T > * next = element->next;
  prev->next = next;
  next->prev = prev;
  delete element;
  return next;
}

template< class T >
void clear(List< T > * head) noexcept
{
  rmfake(head->prev);
  while (head->next != head) {
    head = remove(head);
  }

}

template< class T, class F >
F traverse(F f, List< T > * start, List< T > * end)
{
  while (start != end) {
    f(start->val);
    start = start->next;
  }
  return f;
}

template< class T >
std::ostream & print_list(std::ostream & out, List< T > * start, List< T > * end)
{
  while (start != end) {
    out << start->val << "\n";
    start = start->next;
  }
  return out;
}

#endif
