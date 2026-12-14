#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class DiplomaticVisibilitySource_XP1 : public IProperties {
public:
    const Trait* m_TradePostTraitReference{};

    // Linux XP2 RVA 0x21b6f90
    [[nodiscard]] const Trait* GetTradePostTraitReference() const { return m_TradePostTraitReference; }

    std::uint32_t m_VisibilitySourceTypeHash{};

    // Linux XP2 RVA 0x21b7320
    [[nodiscard]] std::uint32_t GetTypeHash() const { return m_VisibilitySourceTypeHash; }

public:
    // XP2 declaration 0x21f4420
    void SetTradePostTrait(const char * tradePostTrait);
    // XP2 declaration 0x21f4480
    void SetVisibilitySourceType(const char * visibilitySourceType);
    // XP2 declaration 0x222e000
    static void Construct();
    // XP2 declaration 0x222e060
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x227ab60
    // XP2 declaration 0x227ab90
    void Destruct();
    // XP2 declaration 0x228cd90
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x228cdb0
    void SetTradePostTraitReference(const GameCore::Definition::Trait * tradePostTraitReference);
    // XP2 declaration 0x22c1b30
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231b9b0
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x231b9e0
    const char * GetTypeName() const;
};
}
