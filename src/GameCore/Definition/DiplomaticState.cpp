#include "GameCore/Definition/DiplomaticState.hpp"
#include "GameCore/Utilities/MakeHash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2096fd0
const char* DiplomaticState::GetStateType() const {
    return m_StateType.c_str();
}

// Linux XP2 RVA 0x21f3420
void DiplomaticState::SetName(const char* name) {
    m_Name = name ? name : "";
}

// Linux XP2 RVA 0x21f3440
void DiplomaticState::SetStateType(const char* stateType) {
    m_StateType = stateType ? stateType : "";
    m_StateTypeHash = stateType ? GameCore::Utilities::MakeHash(stateType) : 0;
}

// Linux XP2 RVA 0x222c9e0
DiplomaticState::DiplomaticState() = default;

// Linux XP2 RVA 0x227a860
// Linux XP2 RVA 0x227a8b0
DiplomaticState::~DiplomaticState() = default;

// Linux XP2 RVA 0x231b8b0
void DiplomaticState::ResolveProperties(Database::IDatabaseQuery1* query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231b8e0
const char* DiplomaticState::GetTypeName() const {
    return m_StateType.c_str();
}

// Linux XP2 RVA 0x295c680
const char* DiplomaticState::GetName() const {
    return m_Name.c_str();
}

} // namespace GameCore::Definition


namespace GameCore::Definition {

    // Linux XP2 RVA 0x228bd80
    [[nodiscard]] std::int32_t DiplomaticState::GetDatabaseRowId() const { return m_DatabaseRowId; }

    // Linux XP2 RVA 0x222ca60
    void DiplomaticState::SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }

    // Linux XP2 RVA 0x2096ab0
    [[nodiscard]] std::uint32_t DiplomaticState::GetCollectionIndex() const { return m_CollectionIndex; }

    // Linux XP2 RVA 0x22bf6f0
    void DiplomaticState::SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

    // Linux XP2 RVA 0x2097f50
    [[nodiscard]] std::uint32_t DiplomaticState::GetTypeHash() const { return m_StateTypeHash; }

    // Linux XP2 RVA 0x2096fe0
    [[nodiscard]] std::int32_t DiplomaticState::GetDiplomaticYieldBonus() const { return m_DiplomaticYieldBonus; }

    // Linux XP2 RVA 0x222ca70
    void DiplomaticState::SetDiplomaticYieldBonus(std::int32_t diplomaticYieldBonus) { m_DiplomaticYieldBonus = diplomaticYieldBonus; }

    // Linux XP2 RVA 0x222ca80
    void DiplomaticState::SetRelationshipLevel(std::int32_t relationshipLevel) { m_RelationshipLevel = relationshipLevel; }

    // Linux XP2 RVA 0x2096c70
    [[nodiscard]] const DiplomaticStateActionReferenceCollection& DiplomaticState::GetTransitionActionCollection() const { return m_TransitionActionCollection; }

    // Linux XP2 RVA 0x228c4f0
    void DiplomaticState::SetTransitionActionCollection(DiplomaticStateActionReferenceCollection&& transitionActionCollection) { m_TransitionActionCollection = std::move(transitionActionCollection); }

    // Linux XP2 RVA 0x2097080
    [[nodiscard]] const DiplomaticStateTransitionReferenceCollection& DiplomaticState::GetTransitionsOut() const { return m_TransitionsOut; }

    // Linux XP2 RVA 0x228c870
    void DiplomaticState::SetTransitionsOut(DiplomaticStateTransitionReferenceCollection&& transitionsOut) { m_TransitionsOut = std::move(transitionsOut); }

    // Linux XP2 RVA 0x228c930
    void DiplomaticState::SetValidActions(DiplomaticStateActionReferenceCollection&& validActions) { m_ValidActions = std::move(validActions); }

    // Linux XP2 RVA 0x208c4a0
    [[nodiscard]] const DefinitionReferenceCollection<DiplomaticStateAction>& DiplomaticState::GetValidActions() const { return m_ValidActions; }

}
