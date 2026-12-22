#include "GameCore/Barbarian/ClansManager.hpp"
#include "Serialization/FieldStreams.inl"

namespace Serialization {

static const int CurrentVersion = 3;

// Linux XP2 RVA 0x2636cb0
OStream& operator<<(OStream& stream, const GameCore::Barbarian::ClansManager& value) {
    stream << CurrentVersion;
    stream << value.m_aUniqueUnitClaims;
    stream << value.m_iUniqueUnitClaimCounter;
    return stream;
}

} // namespace Serialization
