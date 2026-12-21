#include "String/BasicT.inl"
#include "GameCore/Definition/DefinitionReferenceCollection.inl"
#include <utility>
#include "GameCore/Definition/DiplomaticTrigger.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Utilities/Functions.hpp"

// Linux XP2 RVA 0x2096d50
uint32 GameCore::Definition::DiplomaticTrigger::GetCollectionIndex() const {
    return m_CollectionIndex;
}

// Linux XP2 RVA 0x222d440
void GameCore::Definition::DiplomaticTrigger::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x228ca70
int32 GameCore::Definition::DiplomaticTrigger::GetDatabaseRowId() const {
    return m_DatabaseRowId;
}

// Linux XP2 RVA 0x22c04f0
void GameCore::Definition::DiplomaticTrigger::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

// Linux XP2 RVA 0x22c0a10
uint32 GameCore::Definition::DiplomaticTrigger::GetTypeHash() const {
    return m_TriggerTypeHash;
}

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

// Linux XP2 RVA 0x231b910
void DiplomaticTrigger::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231b940
const char * DiplomaticTrigger::GetTypeName() const {
    return m_TriggerType.c_str();
}

// Linux XP2 RVA 0x222d3f0
DiplomaticTrigger::DiplomaticTrigger() = default;

// Linux XP2 RVA 0x227a9e0
// Linux XP2 RVA 0x227aa10
DiplomaticTrigger::~DiplomaticTrigger() = default;

// Linux XP2 RVA 0x2097240
const DiplomaticStateReferenceCollection & DiplomaticTrigger::GetRequiredStateCollection() const {
    return m_RequiredStateCollection;
}

// Linux XP2 RVA 0x228ca90
void DiplomaticTrigger::SetRequiredStateCollection(DiplomaticStateReferenceCollection && requiredStateCollection) {
    m_RequiredStateCollection = std::move(requiredStateCollection);
}

} // namespace GameCore::Definition
