#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class DiplomaticState : public IProperties {
public:
    DefinitionReferenceCollection<DiplomaticStateAction> m_ValidActions{};

    // Linux XP2 RVA 0x208c4a0
    [[nodiscard]] const DefinitionReferenceCollection<DiplomaticStateAction>& GetValidActions() const { return m_ValidActions; }

public:
    // XP2 declaration 0x2096ab0
    uint32_t GetCollectionIndex() const;
    // XP2 declaration 0x2096c70
    const GameCore::Definition::DiplomaticStateActionReferenceCollection & GetTransitionActionCollection() const;
    // XP2 declaration 0x2096fd0
    const char * GetStateType() const;
    // XP2 declaration 0x2096fe0
    int32_t GetDiplomaticYieldBonus() const;
    // XP2 declaration 0x2097080
    const GameCore::Definition::DiplomaticStateTransitionReferenceCollection & GetTransitionsOut() const;
    // XP2 declaration 0x2097f50
    uint32_t GetTypeHash() const;
    // XP2 declaration 0x21f3420
    void SetName(const char * name);
    // XP2 declaration 0x21f3440
    void SetStateType(const char * stateType);
    // XP2 declaration 0x222c9e0
    static void Construct();
    // XP2 declaration 0x222ca60
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x222ca70
    void SetDiplomaticYieldBonus(int32_t diplomaticYieldBonus);
    // XP2 declaration 0x222ca80
    void SetRelationshipLevel(int32_t relationshipLevel);
    // XP2 declaration 0x227a860
    // XP2 declaration 0x227a8b0
    void Destruct();
    // XP2 declaration 0x228bd80
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x228c4f0
    void SetTransitionActionCollection(GameCore::Definition::DiplomaticStateActionReferenceCollection && transitionActionCollection);
    // XP2 declaration 0x228c870
    void SetTransitionsOut(GameCore::Definition::DiplomaticStateTransitionReferenceCollection && transitionsOut);
    // XP2 declaration 0x228c930
    void SetValidActions(GameCore::Definition::DiplomaticStateActionReferenceCollection && validActions);
    // XP2 declaration 0x22bf6f0
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231b8b0
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x231b8e0
    const char * GetTypeName() const;
    // XP2 declaration 0x295c680
    const char * GetName() const;
};
}
