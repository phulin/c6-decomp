#pragma once

#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.parts/FieldStreams.inl"

// Linux XP2 RVA 0x289a380
template<class T, class Owner>
Serialization::IStream& operator>>(Serialization::IStream& stream, FAutoVariable<T, Owner>& value) {
    value.load(stream);
    return stream;
}

// Linux XP2 RVA 0x20192a0
template<class T, class Owner>
Serialization::OStream& operator<<(Serialization::OStream& stream, const FAutoVariable<T, Owner>& value) {
    value.save(stream);
    return stream;
}
