#ifndef BILIST_H
#define BILIST_H
#include <iostream>

template< class T >
struct BiList {
  T val;
  BiList * next, * prev;
};

template< class T >
BiList< T > * fake(BiList< T > * head)
{
  BiList< T > * fake_node = static_cast< BiList< T > * >(::operator new(sizeof(BiList< T >)));
  if (head->next) {
    head->prev->next = fake_node;
  } else {
    head->next = fake_node;
  }
  fake_node->next = head;
  fake_node->prev = head->prev;
  head->prev = fake_node;
  return fake_node;
}

template< class T >
BiList< T > * rmfake(BiList< T > * fake) noexcept
{
  BiList< T > * head = fake->next;
  head->prev = fake->prev;
  fake->prev->next = head;
  ::operator delete(fake);
  return head;
}

template< class T >
BiList< T > * create_bi_fake_list(const T & value)
{
  BiList< T > * head = new BiList< T >();
  head->next = head;
  head->prev = head;
  BiList< T > * fake_node = nullptr;
  try {
    fake_node = fake(head);
  } catch (...) {
    delete head;
    throw;
  }
  head->val = value;
  return fake_node;
}

template< class T >
BiList< T > * before(BiList< T > * element, const T & value)
{
  BiList< T > * res = new BiList< T >();
  res->val = value;
  BiList< T > * prev = element->prev;
  prev->next = res;
  res->prev = prev;
  element->prev = res;
  res->next = element;
  return res;
}

template< class T >
BiList< T > * after(BiList< T > * element, const T & value)
{
  BiList< T > * res = new BiList< T >();
  res->val = value;
  BiList< T > * next = element->next;
  next->prev = res;
  res->next = next;
  res->prev = element;
  element->next = res;
  return res;
}

template< class T >
BiList< T > * remove(BiList< T > * element) noexcept
{
  BiList< T > * prev = element->prev;
  BiList< T > * next = element->next;
  prev->next = next;
  next->prev = prev;
  delete element;
  return next;
}

template< class T >
BiList< T > * clear(BiList< T > * start, BiList< T > * end) noexcept
{
  while (start != end) {
    start = remove(start);
  }
  return start;
}

template< class T >
void clear_all(BiList< T > * fake) noexcept
{
  BiList< T > * start = fake->next;
  while (start != fake) {
    start = remove(start);
  }
  rmfake(fake);
}

template< class T, class F >
F traverse(F f, BiList< T > * start, BiList< T > * end)
{
  while (start != end) {
    f(start->val);
    start = start->next;
  }
  return f;
}

template< class T >
std::ostream & print_list(std::ostream & out, BiList< T > * start, BiList< T > * end) noexcept
{
  while (start != end) {
    out << start->val << "\n";
    start = start->next;
  }
  return out;
}

#endif
