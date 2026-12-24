#include "GameCore/City/Citizens.hpp"
#include "Serialization/FieldStreams.inl"

// Linux XP2 RVA 0x289a380
template<class T, class Owner>
Serialization::IStream& operator>>(Serialization::IStream& stream, FAutoVariable<T, Owner>& value) {
    value.load(stream);
    return stream;
}

template Serialization::IStream& operator>>(
    Serialization::IStream&, FAutoVariable<GameCore::City::Citizens, GameCore::City::Instance>&);
