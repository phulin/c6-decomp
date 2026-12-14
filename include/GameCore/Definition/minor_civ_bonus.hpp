#pragma once

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class MinorCivBonus : public IProperties {
public:
    std::string m_MinorCivBonusType{};

    // Linux XP2 RVA 0x2c606f0
    [[nodiscard]] const char* GetMinorCivBonusType() const { return m_MinorCivBonusType.c_str(); }
    // Linux XP2 RVA 0x231cf30
    [[nodiscard]] const char* GetTypeName() const { return m_MinorCivBonusType.c_str(); }

    std::uint32_t m_CollectionIndex{};
    std::uint32_t m_MinorCivBonusTypeHash{};

    // Linux XP2 RVA 0x20e9ef0
    [[nodiscard]] std::uint32_t GetCollectionIndex() const { return m_CollectionIndex; }
    // Linux XP2 RVA 0x2c607a0
    [[nodiscard]] std::uint32_t GetMinorCivBonusTypeHash() const { return m_MinorCivBonusTypeHash; }
    // Linux XP2 RVA 0x20e95c0
    [[nodiscard]] std::uint32_t GetTypeHash() const { return m_MinorCivBonusTypeHash; }

};
}
