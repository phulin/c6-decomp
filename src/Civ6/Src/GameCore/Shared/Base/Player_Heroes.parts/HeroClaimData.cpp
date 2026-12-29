#include "Civ6/Src/GameCore/Shared/Base/Player_Heroes.h"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.parts/FieldStreams.inl"
#include "au/Serialization/GameCore/Player/HeroClaimData.cpp.h"

namespace Serialization {

// Linux XP2 RVA 0x269b5a0
IStream& operator>>(IStream& stream, GameCore::Player::HeroClaimData& value) {
    int version;
    stream >> version;
    stream >> value.m_eHeroClass;
    stream >> value.m_eClaimEra;
    stream >> value.m_iClaimTurn;
    ReadVersioned(stream, value.m_eLastAppearanceEra, version, 6, value.m_eLastAppearanceEra);
    return stream;
}

} // namespace Serialization
