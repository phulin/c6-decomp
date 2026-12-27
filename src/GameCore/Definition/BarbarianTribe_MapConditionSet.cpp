#include "String/BasicT.inl"
#include "GameCore/Definition/BarbarianTribe_MapConditionSet.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/BarbarianTribe.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/BarbarianTribe_MapConditionSet.cpp.h"

















namespace GameCore::Definition {











// Linux XP2 RVA 0x231adb0
const char * BarbarianTribe_MapConditionSet::GetTypeName() const {
    return m_MapConditionSetType.c_str();
}



} // namespace GameCore::Definition
