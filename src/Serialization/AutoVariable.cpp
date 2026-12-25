#include "GameCore/City/Citizens.hpp"
#include "Serialization/AutoVariable.inl"

template Serialization::IStream& operator>>(
    Serialization::IStream&, FAutoVariable<GameCore::City::Citizens, GameCore::City::Instance>&);
