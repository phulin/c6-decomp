#include "String/BasicT.inl"
#include "GameCore/Definition/Government_SlotCount.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Government.hpp"
#include "GameCore/Definition/GovernmentSlot.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/Government_SlotCount.cpp.h"











namespace GameCore::Definition {





// Linux XP2 RVA 0x21fb1a0
void Government_SlotCount::SetGovernmentType(const char * governmentType) {
    if (governmentType) {
        m_GovernmentType = governmentType;
        m_GovernmentTypeHash = GameCore::Utilities::MakeHash(governmentType);
    } else {
        m_GovernmentType.Empty();
        m_GovernmentTypeHash = 0;
    }
}









} // namespace GameCore::Definition
