#include "String/BasicT.inl"
#include "GameCore/Optional.inl"
#include "GameCore/Definition/GovernorPromotionCondition.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Era.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/GovernorPromotionCondition.cpp.h"













namespace GameCore::Definition {









// Linux XP2 RVA 0x231c640
const char * GovernorPromotionCondition::GetTypeName() const {
    return m_GovernorPromotionType.c_str();
}





} // namespace GameCore::Definition
