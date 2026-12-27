#include "GameCore/Barbarian/UniqueUnitClaimData.hpp"
#include "Serialization/Array.inl"
#include "au/Serialization/GameCore/Barbarian.cpp.h"

namespace Serialization {

static const int CurrentVersion = 3;

// Linux XP2 RVA 0x2636d80
OStream& operator<<(OStream& stream, const GameCore::Barbarian::UniqueUnitClaimData& value) {
    stream << CurrentVersion;
    stream << value.m_eUnitType;
    stream << value.m_iTribeIndex;
    stream << value.m_iTurnClaimed;
    return stream;
}



} // namespace Serialization
