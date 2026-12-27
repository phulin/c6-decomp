#include "String/BasicT.inl"
#include "GameCore/Definition/DefinitionReferenceCollection.inl"
#include <utility>
#include "GameCore/Definition/BehaviorTree.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/BehaviorTree.cpp.h"











namespace GameCore::Definition {

// Linux XP2 RVA 0x21eaef0
void BehaviorTree::SetTreeName(const char * treeName) {
    if (treeName) {
        m_TreeName = treeName;
        m_TreeNameHash = GameCore::Utilities::MakeHash(treeName);
    } else {
        m_TreeName.Empty();
        m_TreeNameHash = 0;
    }
}









} // namespace GameCore::Definition
