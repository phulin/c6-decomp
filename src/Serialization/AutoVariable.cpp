#include "GameCore/City/Citizens.hpp"
#include "Serialization/AutoVariable.inl"
#include "au/Serialization/AutoVariable.cpp.h"

template Serialization::IStream& operator>>(
    Serialization::IStream&, FAutoVariable<GameCore::City::Citizens, GameCore::City::Instance>&);
