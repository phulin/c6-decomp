#pragma once

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class GovernorPromotion : public IProperties {
public:
    std::string m_GovernorPromotionType{};
    bool m_BaseAbility{};
    DefinitionReferenceCollection<Governor> m_GovernorCollection{};
    DefinitionReferenceCollection<GovernorPromotion> m_PrereqGovernorPromotions{};

    // Linux XP2 RVA 0x21d5cd0
    [[nodiscard]] const DefinitionReferenceCollection<Governor>& GetGovernorCollection() const { return m_GovernorCollection; }
    // Linux XP2 RVA 0x2b0d910
    [[nodiscard]] const DefinitionReferenceCollection<GovernorPromotion>& GetPrereqGovernorPromotions() const { return m_PrereqGovernorPromotions; }
    // Linux XP2 RVA 0x231c600
    [[nodiscard]] const char* GetTypeName() const { return m_GovernorPromotionType.c_str(); }
    // Linux XP2 RVA 0x2b0d850
    [[nodiscard]] bool IsBaseAbility() const { return m_BaseAbility; }

    std::uint32_t m_CollectionIndex{};
    std::uint32_t m_GovernorPromotionTypeHash{};

    // Linux XP2 RVA 0x2119360
    [[nodiscard]] std::uint32_t GetCollectionIndex() const { return m_CollectionIndex; }
    // Linux XP2 RVA 0x21195c0
    [[nodiscard]] std::uint32_t GetTypeHash() const { return m_GovernorPromotionTypeHash; }

};
}
