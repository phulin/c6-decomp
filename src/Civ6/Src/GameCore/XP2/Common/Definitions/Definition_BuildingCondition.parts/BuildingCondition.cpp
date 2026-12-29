#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BuildingCondition.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/BuildingCondition.cpp.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x231b150
const char * BuildingCondition::GetTypeName() const {
    return m_BuildingType.c_str();
}

} // namespace GameCore::Definition
