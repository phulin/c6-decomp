#include "String/BasicT.inl"
#include "GameCore/Definition/GreatWork_ValidSubType.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/GreatWorkObjectType.hpp"
#include "GameCore/Definition/GreatWorkSlotType.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/GreatWork_ValidSubType.cpp.h"











namespace GameCore::Definition {





// Linux XP2 RVA 0x21fe120
void GreatWork_ValidSubType::SetGreatWorkObjectType(const char * greatWorkObjectType) {
    if (greatWorkObjectType) {
        m_GreatWorkObjectType = greatWorkObjectType;
        m_GreatWorkObjectTypeHash = GameCore::Utilities::MakeHash(greatWorkObjectType);
    } else {
        m_GreatWorkObjectType.Empty();
        m_GreatWorkObjectTypeHash = 0;
    }
}

// Linux XP2 RVA 0x21fe160
void GreatWork_ValidSubType::SetGreatWorkSlotType(const char * greatWorkSlotType) {
    if (greatWorkSlotType) {
        m_GreatWorkSlotType = greatWorkSlotType;
        m_GreatWorkSlotTypeHash = GameCore::Utilities::MakeHash(greatWorkSlotType);
    } else {
        m_GreatWorkSlotType.Empty();
        m_GreatWorkSlotTypeHash = 0;
    }
}









} // namespace GameCore::Definition
