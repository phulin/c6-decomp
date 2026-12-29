#include "Civ6/Src/GameCore/XP2/Common/City_Citizens.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/AutoVariable.inl"
#include "au/Serialization/AutoVariable.cpp.h"

template Serialization::IStream& operator>>(
    Serialization::IStream&, FAutoVariable<GameCore::City::Citizens, GameCore::City::Instance>&);
