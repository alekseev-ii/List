#ifndef LIST_H
#define LIST_H

template< class T >
struct List {
  T val;
  List * next, * prev;
};

template< class T >
List< T > * fake(List< T > * head);

template< class T >
List< T > rmfake(List< T > * fake) noexcept;

template< class T >
List< T > * before(List< T > * element, const T & value);

template< class T >
List< T > * after(List< T > * element, const T & value);

template< class T >
List< T > * remove(List< T > * element) noexcept;

template< class T >
List< T > * clear(List< T > * start, List< T > * end) noexcept;

template< class T, class F >
F traverse(F f, List< T > * start, List< T > * end);

#endif
