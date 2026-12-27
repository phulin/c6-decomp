#include "String/BasicT.inl"
#include "GameCore/Definition/DefinitionReferenceCollection.inl"
#include <utility>
#include "GameCore/Definition/DiplomaticTrigger.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/DiplomaticTrigger.cpp.h"











namespace GameCore::Definition {

// Linux XP2 RVA 0x21f3c00
void DiplomaticTrigger::SetTriggerType(const char * triggerType) {
    if (triggerType) {
        m_TriggerType = triggerType;
        m_TriggerTypeHash = GameCore::Utilities::MakeHash(triggerType);
    } else {
        m_TriggerType.Empty();
        m_TriggerTypeHash = 0;
    }
}



// Linux XP2 RVA 0x231b940
const char * DiplomaticTrigger::GetTypeName() const {
    return m_TriggerType.c_str();
}







} // namespace GameCore::Definition
