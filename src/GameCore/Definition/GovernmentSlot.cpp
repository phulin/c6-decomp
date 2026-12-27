#include "String/BasicT.inl"
#include "GameCore/Definition/GovernmentSlot.inl"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/GovernmentSlot.cpp.h"













namespace GameCore::Definition {



// Linux XP2 RVA 0x21faf30
void GovernmentSlot::SetGovernmentSlotType(const char * governmentSlotType) {
    if (governmentSlotType) {
        m_GovernmentSlotType = governmentSlotType;
        m_GovernmentSlotTypeHash = GameCore::Utilities::MakeHash(governmentSlotType);
    } else {
        m_GovernmentSlotType.Empty();
        m_GovernmentSlotTypeHash = 0;
    }
}





// Linux XP2 RVA 0x29c6000
const char * GovernmentSlot::GetName() const {
    return m_Name.c_str();
}



} // namespace GameCore::Definition
