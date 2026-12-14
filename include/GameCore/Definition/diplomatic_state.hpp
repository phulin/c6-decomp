#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class DiplomaticState : public IProperties {
public:
    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};
    std::uint32_t m_StateTypeHash{};
    std::int32_t m_DiplomaticYieldBonus{};
    std::int32_t m_RelationshipLevel{};
    DiplomaticStateActionReferenceCollection m_TransitionActionCollection{};
    DiplomaticStateTransitionReferenceCollection m_TransitionsOut{};

    // Linux XP2 RVA 0x228bd80
    [[nodiscard]] std::int32_t GetDatabaseRowId() const { return m_DatabaseRowId; }
    // Linux XP2 RVA 0x222ca60
    void SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }
    // Linux XP2 RVA 0x2096ab0
    [[nodiscard]] std::uint32_t GetCollectionIndex() const { return m_CollectionIndex; }
    // Linux XP2 RVA 0x22bf6f0
    void SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }
    // Linux XP2 RVA 0x2097f50
    [[nodiscard]] std::uint32_t GetTypeHash() const { return m_StateTypeHash; }
    // Linux XP2 RVA 0x2096fe0
    [[nodiscard]] std::int32_t GetDiplomaticYieldBonus() const { return m_DiplomaticYieldBonus; }
    // Linux XP2 RVA 0x222ca70
    void SetDiplomaticYieldBonus(std::int32_t diplomaticYieldBonus) { m_DiplomaticYieldBonus = diplomaticYieldBonus; }
    // Linux XP2 RVA 0x222ca80
    void SetRelationshipLevel(std::int32_t relationshipLevel) { m_RelationshipLevel = relationshipLevel; }
    // Linux XP2 RVA 0x2096c70
    [[nodiscard]] const DiplomaticStateActionReferenceCollection& GetTransitionActionCollection() const { return m_TransitionActionCollection; }
    // Linux XP2 RVA 0x228c4f0
    void SetTransitionActionCollection(DiplomaticStateActionReferenceCollection&& transitionActionCollection) { m_TransitionActionCollection = std::move(transitionActionCollection); }
    // Linux XP2 RVA 0x2097080
    [[nodiscard]] const DiplomaticStateTransitionReferenceCollection& GetTransitionsOut() const { return m_TransitionsOut; }
    // Linux XP2 RVA 0x228c870
    void SetTransitionsOut(DiplomaticStateTransitionReferenceCollection&& transitionsOut) { m_TransitionsOut = std::move(transitionsOut); }
    // Linux XP2 RVA 0x228c930
    void SetValidActions(DiplomaticStateActionReferenceCollection&& validActions) { m_ValidActions = std::move(validActions); }

    DefinitionReferenceCollection<DiplomaticStateAction> m_ValidActions{};

    // Linux XP2 RVA 0x208c4a0
    [[nodiscard]] const DefinitionReferenceCollection<DiplomaticStateAction>& GetValidActions() const { return m_ValidActions; }

    // XP2 declaration 0x2096fd0
    const char * GetStateType() const;
    // XP2 declaration 0x21f3420
    void SetName(const char * name);
    // XP2 declaration 0x21f3440
    void SetStateType(const char * stateType);
    // XP2 declaration 0x222c9e0
    static void Construct();
    // XP2 declaration 0x227a860
    // XP2 declaration 0x227a8b0
    void Destruct();
    // XP2 declaration 0x231b8b0
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x231b8e0
    const char * GetTypeName() const;
    // XP2 declaration 0x295c680
    const char * GetName() const;
};
}
