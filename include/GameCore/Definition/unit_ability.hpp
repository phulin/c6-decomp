#pragma once

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class UnitAbility : public IProperties {
public:
    std::string m_UnitAbilityType{};
    bool m_Inactive{};
    bool m_Permanent{};

    // Linux XP2 RVA 0x20e3330
    [[nodiscard]] const char* GetTypeName() const { return m_UnitAbilityType.c_str(); }
    // Linux XP2 RVA 0x242f970
    [[nodiscard]] const char* GetUnitAbilityType() const { return m_UnitAbilityType.c_str(); }
    // Linux XP2 RVA 0x2c2c5e0
    [[nodiscard]] bool IsInactive() const { return m_Inactive; }
    // Linux XP2 RVA 0x2d81980
    [[nodiscard]] bool IsPermanent() const { return m_Permanent; }

    std::uint32_t m_CollectionIndex{};
    std::uint32_t m_UnitAbilityTypeHash{};

    // Linux XP2 RVA 0x20e3340
    [[nodiscard]] std::uint32_t GetCollectionIndex() const { return m_CollectionIndex; }
    // Linux XP2 RVA 0x2312290
    [[nodiscard]] std::uint32_t GetTypeHash() const { return m_UnitAbilityTypeHash; }

};
}
