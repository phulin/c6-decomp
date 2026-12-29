#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_YieldsOutsideTerritory.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_YieldsOutsideTerritory.parts/Improvement_YieldsOutsideTerritory.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_YieldsOutsideTerritory.parts/Improvement_YieldsOutsideTerritoryCollectionBuilder.auto.inl"

namespace GameCore::Definition {

// Linux XP2 RVA 0x231cc50
const char * Improvement_YieldsOutsideTerritory::GetTypeName() const {
    return m_ImprovementType.c_str();
}

} // namespace GameCore::Definition
