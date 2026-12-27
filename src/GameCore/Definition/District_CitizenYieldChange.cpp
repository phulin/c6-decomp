#include "String/BasicT.inl"
#include "GameCore/Definition/District_CitizenYieldChange.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/District_CitizenYieldChange.cpp.h"













namespace GameCore::Definition {



// Linux XP2 RVA 0x21f57f0
void District_CitizenYieldChange::SetYieldType(const char * yieldType) {
    if (yieldType) {
        m_YieldType = yieldType;
        m_YieldTypeHash = GameCore::Utilities::MakeHash(yieldType);
    } else {
        m_YieldType.Empty();
        m_YieldTypeHash = 0;
    }
}









} // namespace GameCore::Definition
