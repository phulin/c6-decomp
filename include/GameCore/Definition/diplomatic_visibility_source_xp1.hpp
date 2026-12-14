#pragma once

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

};
}
