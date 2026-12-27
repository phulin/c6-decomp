#include "String/BasicT.inl"
#include "GameCore/Definition/GreatWorkSlotType.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/GreatWorkSlotType.cpp.h"











namespace GameCore::Definition {

// Linux XP2 RVA 0x21fdc40
void GreatWorkSlotType::SetGreatWorkSlotType(const char * greatWorkSlotType) {
    if (greatWorkSlotType) {
        m_GreatWorkSlotType = greatWorkSlotType;
        m_GreatWorkSlotTypeHash = GameCore::Utilities::MakeHash(greatWorkSlotType);
    } else {
        m_GreatWorkSlotType.Empty();
        m_GreatWorkSlotTypeHash = 0;
    }
}







} // namespace GameCore::Definition
