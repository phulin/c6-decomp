#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BarbarianTribe_MapConditionSet.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BarbarianTribe.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/BarbarianTribe_MapConditionSet.cpp.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x231adb0
const char * BarbarianTribe_MapConditionSet::GetTypeName() const {
    return m_MapConditionSetType.c_str();
}

} // namespace GameCore::Definition
