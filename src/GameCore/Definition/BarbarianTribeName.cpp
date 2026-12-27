#include "GameCore/Definition/BarbarianTribeName.inl"
#include "String/BasicT.inl"
#include "GameCore/Definition/DefinitionReferenceCollection.inl"
#include "GameCore/Optional.inl"
#include <utility>
#include "GameCore/Definition/BarbarianTribeName.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/BarbarianTribe.hpp"
#include "GameCore/Utilities/Functions.hpp"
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



// Linux XP2 RVA 0x21ea250
void BarbarianTribeName::SetTribeNameType(const char * tribeNameType) {
    if (tribeNameType) {
        m_TribeNameType = tribeNameType;
        m_TribeNameTypeHash = GameCore::Utilities::MakeHash(tribeNameType);
    } else {
        m_TribeNameType.Empty();
        m_TribeNameTypeHash = 0;
    }
}







// Linux XP2 RVA 0x231ae50
const char * BarbarianTribeName::GetTypeName() const {
    return m_TribeNameType.c_str();
}



































} // namespace GameCore::Definition
