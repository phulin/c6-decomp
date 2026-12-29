#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/MovementModifiers.hpp"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.parts/FieldStreams.inl"
#include "au/Serialization/GameCore/Unit/MovementModifiers.cpp.h"

namespace Serialization {

// Linux XP2 RVA 0x2c24c80
IStream& operator>>(IStream& stream, GameCore::Unit::MovementModifiers& value) {
    int version;
    stream >> version;
    stream >> value.m_iExtraMoves;
    stream >> value.m_iClearTerrainStartMovement;
    ReadVersioned(stream, value.m_bEnterForeignLands, version, 3, false);
    ReadVersioned(stream, value.m_bIgnoreRivers, version, 2, false);
    ReadVersioned(stream, value.m_bIgnoreCliffs, version, 2, false);
    ReadVersioned(stream, value.m_bIgnoreShores, version, 2, false);
    ReadVersioned(stream, value.m_bEscortMobility, version, 4, false);
    ReadVersioned(stream, value.m_iFriendlyTerritoryStartMovement, version, 5, 0);
    ReadVersioned(stream, value.m_iEnemyTerritoryStartMovement, version, 8, 0);
    ReadVersioned(stream, value.m_bCanParadrop, version, 6, false);
    ReadVersioned(stream, value.m_iJumpRange, version, 7, 0);
    return stream;
}

} // namespace Serialization
