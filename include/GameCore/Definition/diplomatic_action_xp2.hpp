#pragma once

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class DiplomaticAction_XP2 : public IProperties {
public:
    std::optional<std::string> m_RequiredPromise{};

    // Linux XP2 RVA 0x2ab70a0
    [[nodiscard]] const char* GetRequiredPromise() const { return m_RequiredPromise ? m_RequiredPromise->c_str() : nullptr; }

    std::uint32_t m_DiplomaticActionTypeHash{};
    std::uint32_t m_PromiseTypeHash{};
    std::uint32_t m_RequiredPromiseHash{};
    std::int32_t m_FavorCost{};
    std::int32_t m_GrievancesForRefusal{};
    std::int32_t m_GrievancesPerIncursion{};

    // Linux XP2 RVA 0x291cb00
    [[nodiscard]] std::int32_t GetFavorCost() const { return m_FavorCost; }
    // Linux XP2 RVA 0x2ab7f00
    [[nodiscard]] std::int32_t GetGrievancesForRefusal() const { return m_GrievancesForRefusal; }
    // Linux XP2 RVA 0x2ab88d0
    [[nodiscard]] std::int32_t GetGrievancesPerIncursion() const { return m_GrievancesPerIncursion; }
    // Linux XP2 RVA 0x291caf0
    [[nodiscard]] std::uint32_t GetPromiseTypeHash() const { return m_PromiseTypeHash; }
    // Linux XP2 RVA 0x2ab70d0
    [[nodiscard]] std::uint32_t GetRequiredPromiseHash() const { return m_RequiredPromiseHash; }
    // Linux XP2 RVA 0x22bf0f0
    [[nodiscard]] std::uint32_t GetTypeHash() const { return m_DiplomaticActionTypeHash; }

};
}
