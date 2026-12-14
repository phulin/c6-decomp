#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class GovernorPromotionModifier : public IProperties {
public:
    std::string m_ModifierId{};
    const GovernorPromotion* m_GovernorPromotionReference{};

    // Linux XP2 RVA 0x242fa80
    [[nodiscard]] const GovernorPromotion* GetGovernorPromotionReference() const { return m_GovernorPromotionReference; }
    // Linux XP2 RVA 0x242fa90
    [[nodiscard]] const char* GetModifierId() const { return m_ModifierId.c_str(); }

public:
    // XP2 declaration 0x21fbcd0
    void SetGovernorPromotionType(const char * governorPromotionType);
    // XP2 declaration 0x21fbcf0
    void SetModifierId(const char * modifierId);
    // XP2 declaration 0x2237180
    static void Construct();
    // XP2 declaration 0x22371e0
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x227c9f0
    // XP2 declaration 0x227ca20
    void Destruct();
    // XP2 declaration 0x2295a80
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x2295aa0
    void SetGovernorPromotionReference(const GameCore::Definition::GovernorPromotion * governorPromotionReference);
    // XP2 declaration 0x22d6bf0
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231c650
    void ResolveProperties(Database::IDatabaseQuery1 * db);
};
}
