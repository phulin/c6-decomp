#include "GameCore/Unit/GreatPerson.hpp"
#include "Serialization/Array.inl"
#include "au/Serialization/GameCore/Unit/GreatPerson.cpp.h"

namespace Serialization {

static const int CurrentVersion_Unit_GreatPerson = 1;

// Linux XP2 RVA 0x2c194b0
OStream& operator<<(OStream& stream, const GameCore::Unit::GreatPerson& value) {
    stream << CurrentVersion_Unit_GreatPerson;
    stream << value.m_eIndividual;
    stream << value.m_eClass;
    stream << value.m_iActionCharges;
    return stream;
}

// Linux XP2 RVA 0x2c19500
IStream& operator>>(IStream& stream, GameCore::Unit::GreatPerson& value) {
    int version;
    stream >> version;
    stream >> value.m_eIndividual;
    stream >> value.m_eClass;
    stream >> value.m_iActionCharges;
    return stream;
}

} // namespace Serialization
