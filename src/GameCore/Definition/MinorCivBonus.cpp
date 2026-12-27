#include "String/BasicT.inl"
#include "GameCore/Definition/MinorCivBonus.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/MinorCivBonus.cpp.h"











namespace GameCore::Definition {

// Linux XP2 RVA 0x2202740
void MinorCivBonus::SetMinorCivBonusType(const char * minorCivBonusType) {
    if (minorCivBonusType) {
        m_MinorCivBonusType = minorCivBonusType;
        m_MinorCivBonusTypeHash = GameCore::Utilities::MakeHash(minorCivBonusType);
    } else {
        m_MinorCivBonusType.Empty();
        m_MinorCivBonusTypeHash = 0;
    }
}













} // namespace GameCore::Definition
