#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {
class DiplomaticVisibilitySource_XP1 : public IProperties {
public:
    std::optional<std::string> m_TradePostTrait{};
    std::string m_VisibilitySourceType{};

    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};

    // Linux XP2 RVA 0x228cd90
    [[nodiscard]] std::int32_t GetDatabaseRowId() const { return m_DatabaseRowId; }
    // Linux XP2 RVA 0x222e060
    void SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }
    // Linux XP2 RVA 0x22c1b30
    void SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }
    // Linux XP2 RVA 0x228cdb0
    void SetTradePostTraitReference(const Trait* tradePostTraitReference) { m_TradePostTraitReference = tradePostTraitReference; }

    const Trait* m_TradePostTraitReference{};

    // Linux XP2 RVA 0x21b6f90
    [[nodiscard]] const Trait* GetTradePostTraitReference() const { return m_TradePostTraitReference; }

    std::uint32_t m_VisibilitySourceTypeHash{};

    // Linux XP2 RVA 0x21b7320
    [[nodiscard]] std::uint32_t GetTypeHash() const { return m_VisibilitySourceTypeHash; }

    void SetTradePostTrait(const char * tradePostTrait);
    void SetVisibilitySourceType(const char * visibilitySourceType);
    // XP2 declaration 0x222e000
    static void Construct();
    // XP2 declaration 0x227ab60
    // XP2 declaration 0x227ab90
    void Destruct();
    // XP2 declaration 0x231b9b0
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    const char * GetTypeName() const;
};
}
