#include "GameCore/Player/CasusBelliData.hpp"
#include "Serialization/FieldStreams.inl"
#include "au/Serialization/GameCore/Player/CasusBelliData.cpp.h"

namespace Serialization {

// Linux XP2 RVA 0x2a9bff0
IStream& operator>>(IStream& stream, GameCore::Player::CasusBelliData& value) {
    int version;
    stream >> version;
    stream >> value.m_bColonialWar;
    stream >> value.m_bHolyWar;
    stream >> value.m_bLiberationWar;
    stream >> value.m_bProtectorateWar;
    stream >> value.m_bReconquestWar;
    stream >> value.m_bTerritorialWar;
    ReadVersioned(stream, value.m_bGoldenAgeWar, version, 31, false);
    ReadVersioned(stream, value.m_bRetributionWar, version, 35, false);
    ReadVersioned(stream, value.m_bIdeologicalWar, version, 35, false);
    return stream;
}

} // namespace Serialization
