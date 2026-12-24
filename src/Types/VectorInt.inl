#pragma once

#include "Types/Vector.inl"

template Types::ptr64<int>::operator int*() const;
template unsigned Types::Vector<int, Types::LinearAlloc::Default<1, 0>>::size() const;
template int& Types::Vector<int, Types::LinearAlloc::Default<1, 0>>::operator[](size_t);
