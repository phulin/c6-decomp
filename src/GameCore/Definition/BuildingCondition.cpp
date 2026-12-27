#include "String/BasicT.inl"
#include "GameCore/Definition/BuildingCondition.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/BuildingCondition.cpp.h"











namespace GameCore::Definition {







// Linux XP2 RVA 0x231b150
const char * BuildingCondition::GetTypeName() const {
    return m_BuildingType.c_str();
}



} // namespace GameCore::Definition
