#pragma once

#include "Platform/StaticTempAllocator.hpp"
#include "String/BasicT.hpp"
#include "String/Temp.hpp"

namespace String {

// Civ6 0x3c7f0f4 constructs the BasicT base. XP2 0x2d72e05 destroys it.
template<Encoding E>
class TempT : public BasicT<Platform::StaticTempAllocator<5, 0>, E> {
public:
    explicit TempT(const typename ::String::Base<E>::CharType*);
};

Temp Format(const char*, ...);

} // namespace String
