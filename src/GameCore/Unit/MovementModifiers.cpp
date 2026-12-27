#include "AutoVariableString.hpp"
#include "GameCore/Unit/MovementModifiers.hpp"
#include "au/GameCore/Unit/MovementModifiers.cpp.h"
#include <algorithm>

namespace GameCore::Unit {



























// Linux XP2 RVA 0x2c2cac0
AutoVariableString MovementModifiers::toString() const {
    AutoVariableString text;
    text.reserve(0x40);
    text.sprintf("m_iClearTerrainStartMovement: %i, m_iFriendlyTerritoryStartMovement: %i, m_iEnemyTerritoryStartMovement: %i, m_iExtraMoves: %i, m_bEnterForeignLands: %i, m_bIgnoreRivers: %i, m_bIgnoreCliffs: %i, m_bIgnoreShores: %i, m_bEscortMobility: %i, m_bCanParadrop: %i, m_iJumpRange: %i",
        m_iClearTerrainStartMovement, m_iFriendlyTerritoryStartMovement,
        m_iEnemyTerritoryStartMovement, m_iExtraMoves, m_bEnterForeignLands, m_bIgnoreRivers,
        m_bIgnoreCliffs, m_bIgnoreShores, m_bEscortMobility, m_bCanParadrop, m_iJumpRange);
    return text;
}

} // namespace GameCore::Unit



















// Linux XP2 RVA 0x2c29c60
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Unit::MovementModifiers & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}
