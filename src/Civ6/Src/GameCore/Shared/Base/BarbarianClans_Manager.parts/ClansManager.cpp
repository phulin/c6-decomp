#include "Civ6/Src/GameCore/Shared/Base/BarbarianClans_Manager.h"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.parts/FieldStreams.inl"
#include "au/Serialization/GameCore/Barbarian/ClansManager.cpp.h"

namespace Serialization {

static const int CurrentVersion_Barbarian_ClansManager = 3;

// Linux XP2 RVA 0x2636cb0
OStream& operator<<(OStream& stream, const GameCore::Barbarian::ClansManager& value) {
    stream << CurrentVersion_Barbarian_ClansManager;
    stream << value.m_aUniqueUnitClaims;
    stream << value.m_iUniqueUnitClaimCounter;
    return stream;
}

} // namespace Serialization

namespace Serialization {

// Linux XP2 RVA 0x2636d00
IStream& operator>>(IStream& stream, GameCore::Barbarian::ClansManager& value) {
    int version;
    stream >> version;
    ReadVersioned(stream, value.m_aUniqueUnitClaims, version, 2, value.m_aUniqueUnitClaims);
    ReadVersioned(stream, value.m_iUniqueUnitClaimCounter, version, 3, 0);
    return stream;
}

} // namespace Serialization
