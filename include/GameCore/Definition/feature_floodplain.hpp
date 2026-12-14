#pragma once

#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class Feature_Floodplain : public IProperties {
public:
    std::uint32_t m_FeatureTypeHash{};

    // Linux XP2 RVA 0x22cbc40
    [[nodiscard]] std::uint32_t GetTypeHash() const { return m_FeatureTypeHash; }

};
}
