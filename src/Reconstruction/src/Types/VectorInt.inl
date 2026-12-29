#pragma once

#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"

// (conversion instantiation removed)
template unsigned Types::Vector<int, Types::LinearAlloc::Default<1, 0>>::size() const;
template int& Types::Vector<int, Types::LinearAlloc::Default<1, 0>>::operator[](size_t);
