#pragma once

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class ScoringCategory : public IProperties {
public:
    float m_Multiplier{};
    std::string m_CategoryType{};
    DefinitionReferenceCollection<ScoringLineItem> m_ScoringLineItemCollection{};

    // Linux XP2 RVA 0x2b7c560
    [[nodiscard]] const char* GetCategoryType() const { return m_CategoryType.c_str(); }
    // Linux XP2 RVA 0x2b7c580
    [[nodiscard]] float GetMultiplier() const { return m_Multiplier; }
    // Linux XP2 RVA 0x2b7c590
    [[nodiscard]] const DefinitionReferenceCollection<ScoringLineItem>& GetScoringLineItemCollection() const { return m_ScoringLineItemCollection; }

    std::uint32_t m_CollectionIndex{};

    // Linux XP2 RVA 0x2b7c570
    [[nodiscard]] std::uint32_t GetCollectionIndex() const { return m_CollectionIndex; }

};
}
