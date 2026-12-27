#include "String/BasicT.inl"
#include "GameCore/Optional.inl"
#include "GameCore/Definition/TriggeredBehaviorTree.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/AiEvent.hpp"
#include "GameCore/Definition/BehaviorTree.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/TriggeredBehaviorTree.cpp.h"













namespace GameCore::Definition {







// Linux XP2 RVA 0x221a4a0
void TriggeredBehaviorTree::SetAIEvent(const char * aIEvent) {
    if (aIEvent) {
        m_AIEvent = aIEvent;
        m_AIEventHash = GameCore::Utilities::MakeHash(aIEvent);
    } else {
        m_AIEvent.Empty();
        m_AIEventHash = 0;
    }
}

// Linux XP2 RVA 0x221a4e0
void TriggeredBehaviorTree::SetOperationName(const char * operationName) {
    if (operationName) m_OperationName = operationName;
    else m_OperationName.Clear();
}



// Linux XP2 RVA 0x221a560
void TriggeredBehaviorTree::SetTriggerType(const char * triggerType) {
    if (triggerType) {
        m_TriggerType = triggerType;
        m_TriggerTypeHash = GameCore::Utilities::MakeHash(triggerType);
    } else {
        m_TriggerType.Empty();
        m_TriggerTypeHash = 0;
    }
}



// Linux XP2 RVA 0x231eb20
const char * TriggeredBehaviorTree::GetTypeName() const {
    return m_TriggerType.c_str();
}







} // namespace GameCore::Definition
