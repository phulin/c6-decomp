#pragma once

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class DistrictReplace : public IProperties {
public:
    std::string m_ReplacesDistrictType{};
    const District* m_BaseDistrictReference{};
    const District* m_ReplacementDistrictReference{};

    // Linux XP2 RVA 0x20dd960
    [[nodiscard]] const District* GetBaseDistrictReference() const { return m_BaseDistrictReference; }
    // Linux XP2 RVA 0x20f32b0
    [[nodiscard]] const District* GetReplacementDistrictReference() const { return m_ReplacementDistrictReference; }
    // Linux XP2 RVA 0x2baaff0
    [[nodiscard]] const char* GetReplacesDistrictType() const { return m_ReplacesDistrictType.c_str(); }

    std::uint32_t m_CivUniqueDistrictTypeHash{};

    // Linux XP2 RVA 0x2939440
    [[nodiscard]] std::uint32_t GetCivUniqueDistrictTypeHash() const { return m_CivUniqueDistrictTypeHash; }
    // Linux XP2 RVA 0x22c52c0
    [[nodiscard]] std::uint32_t GetTypeHash() const { return m_CivUniqueDistrictTypeHash; }

};
}
