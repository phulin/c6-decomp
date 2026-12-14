#include "GameCore/Definition/DiplomaticTrigger.hpp"
#include "GameCore/Utilities/MakeHash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f3c00
void DiplomaticTrigger::SetTriggerType(const char* triggerType) {
    m_TriggerType = triggerType ? triggerType : "";
    m_TriggerTypeHash = triggerType ? GameCore::Utilities::MakeHash(triggerType) : 0;
}

// Linux XP2 RVA 0x222d3f0
DiplomaticTrigger::DiplomaticTrigger() = default;

// Linux XP2 RVA 0x227a9e0
// Linux XP2 RVA 0x227aa10
DiplomaticTrigger::~DiplomaticTrigger() = default;

// Linux XP2 RVA 0x231b910
void DiplomaticTrigger::ResolveProperties(Database::IDatabaseQuery1* query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231b940
const char* DiplomaticTrigger::GetTypeName() const {
    return m_TriggerType.c_str();
}

} // namespace GameCore::Definition
