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


namespace GameCore::Definition {

    // Linux XP2 RVA 0x228ca70
    [[nodiscard]] std::int32_t DiplomaticTrigger::GetDatabaseRowId() const { return m_DatabaseRowId; }

    // Linux XP2 RVA 0x222d440
    void DiplomaticTrigger::SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }

    // Linux XP2 RVA 0x2096d50
    [[nodiscard]] std::uint32_t DiplomaticTrigger::GetCollectionIndex() const { return m_CollectionIndex; }

    // Linux XP2 RVA 0x22c04f0
    void DiplomaticTrigger::SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

    // Linux XP2 RVA 0x22c0a10
    [[nodiscard]] std::uint32_t DiplomaticTrigger::GetTypeHash() const { return m_TriggerTypeHash; }

    // Linux XP2 RVA 0x2097240
    [[nodiscard]] const DiplomaticStateReferenceCollection& DiplomaticTrigger::GetRequiredStateCollection() const { return m_RequiredStateCollection; }

    // Linux XP2 RVA 0x228ca90
    void DiplomaticTrigger::SetRequiredStateCollection(DiplomaticStateReferenceCollection&& requiredStateCollection) { m_RequiredStateCollection = std::move(requiredStateCollection); }

}
