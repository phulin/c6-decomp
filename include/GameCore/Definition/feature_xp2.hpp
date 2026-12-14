#pragma once

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class Feature_XP2 : public IProperties {
public:
    bool m_ValidWonderPlacement{};
    bool m_ValidDistrictPlacement{};
    bool m_ValidForReplacement{};
    bool m_Eruptable{};
    bool m_Volcano{};

    // Linux XP2 RVA 0x2dd94b0
    [[nodiscard]] bool IsEruptable() const { return m_Eruptable; }
    // Linux XP2 RVA 0x21d5aa0
    [[nodiscard]] bool IsValidDistrictPlacement() const { return m_ValidDistrictPlacement; }
    // Linux XP2 RVA 0x2974e10
    [[nodiscard]] bool IsValidForReplacement() const { return m_ValidForReplacement; }
    // Linux XP2 RVA 0x21d5550
    [[nodiscard]] bool IsValidWonderPlacement() const { return m_ValidWonderPlacement; }
    // Linux XP2 RVA 0x2dd9880
    [[nodiscard]] bool IsVolcano() const { return m_Volcano; }

    std::uint32_t m_FeatureTypeHash{};

    // Linux XP2 RVA 0x21d6c60
    [[nodiscard]] std::uint32_t GetTypeHash() const { return m_FeatureTypeHash; }

};
}
