#pragma once

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class DiplomaticVisibilitySource : public IProperties {
public:
    std::string m_VisibilitySourceType{};
    bool m_Spy{};
    bool m_Trader{};
    bool m_Delegate{};
    bool m_Ally{};
    const GreatPersonIndividual* m_GreatPersonIndividualReference{};
    const Technology* m_PrereqTechReference{};
    const Trait* m_TraitReference{};

    // Linux XP2 RVA 0x2ab76c0
    [[nodiscard]] const GreatPersonIndividual* GetGreatPersonIndividualReference() const { return m_GreatPersonIndividualReference; }
    // Linux XP2 RVA 0x29b34b0
    [[nodiscard]] const Technology* GetPrereqTechReference() const { return m_PrereqTechReference; }
    // Linux XP2 RVA 0x29b34c0
    [[nodiscard]] const Trait* GetTraitReference() const { return m_TraitReference; }
    // Linux XP2 RVA 0x231b9a0
    [[nodiscard]] const char* GetTypeName() const { return m_VisibilitySourceType.c_str(); }
    // Linux XP2 RVA 0x2ab76a0
    [[nodiscard]] bool IsAlly() const { return m_Ally; }
    // Linux XP2 RVA 0x2ab7690
    [[nodiscard]] bool IsDelegate() const { return m_Delegate; }
    // Linux XP2 RVA 0x29b34a0
    [[nodiscard]] bool IsSpy() const { return m_Spy; }
    // Linux XP2 RVA 0x2ab7680
    [[nodiscard]] bool IsTrader() const { return m_Trader; }

    std::uint32_t m_CollectionIndex{};
    std::uint32_t m_VisibilitySourceTypeHash{};
    std::int32_t m_LevelRequired{};

    // Linux XP2 RVA 0x21b6fa0
    [[nodiscard]] std::uint32_t GetCollectionIndex() const { return m_CollectionIndex; }
    // Linux XP2 RVA 0x2ab76b0
    [[nodiscard]] std::int32_t GetLevelRequired() const { return m_LevelRequired; }
    // Linux XP2 RVA 0x21b6f80
    [[nodiscard]] std::uint32_t GetTypeHash() const { return m_VisibilitySourceTypeHash; }

};
}
