#pragma once

#include "String/BasicT.inl"
#include "Platform/StaticTempAllocator.hpp"
#include "String/Temp.hpp"

namespace String {

template<Encoding E>
class TempT : public BasicT<Platform::StaticTempAllocator<5, 0>, E> {
public:
    TempT() = default;
    explicit TempT(const typename Base<E>::CharType*);
};

Temp Format(const char*, ...);

} // namespace String
