#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BarbarianTribeName.parts/BarbarianTribeName.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "Civ6/Src/GameCore/Shared/Optional.parts/Optional.inl"
#include <utility>
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BarbarianTribeName.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BarbarianTribe.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/BarbarianTribeName.cpp.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21ea170
void BarbarianTribeName::SetRaidingBehaviorTree(const char * raidingBehaviorTree) {
    if (raidingBehaviorTree) m_RaidingBehaviorTree = raidingBehaviorTree;
    else m_RaidingBehaviorTree.Clear();
}

// Linux XP2 RVA 0x21ea1d0
void BarbarianTribeName::SetScoutingBehaviorTree(const char * scoutingBehaviorTree) {
    if (scoutingBehaviorTree) m_ScoutingBehaviorTree = scoutingBehaviorTree;
    else m_ScoutingBehaviorTree.Clear();
}

// Linux XP2 RVA 0x231ae50
const char * BarbarianTribeName::GetTypeName() const {
    return m_TribeNameType.c_str();
}

} // namespace GameCore::Definition
