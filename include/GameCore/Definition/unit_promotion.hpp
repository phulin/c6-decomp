#pragma once

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class UnitPromotion : public IProperties {
public:
    std::string m_UnitPromotionType{};
    std::optional<std::string> m_PromotionClass{};
    DefinitionReferenceCollection<UnitPromotionPrereq> m_PrereqUnitPromotionCollection{};

    // Linux XP2 RVA 0x2c190b0
    [[nodiscard]] const DefinitionReferenceCollection<UnitPromotionPrereq>& GetPrereqUnitPromotionCollection() const { return m_PrereqUnitPromotionCollection; }
    // Linux XP2 RVA 0x2baa490
    [[nodiscard]] const char* GetPromotionClass() const { return m_PromotionClass ? m_PromotionClass->c_str() : nullptr; }
    // Linux XP2 RVA 0x231f0f0
    [[nodiscard]] const char* GetTypeName() const { return m_UnitPromotionType.c_str(); }
    // Linux XP2 RVA 0x20b44d0
    [[nodiscard]] const char* GetUnitPromotionType() const { return m_UnitPromotionType.c_str(); }

    std::uint32_t m_CollectionIndex{};
    std::uint32_t m_UnitPromotionTypeHash{};
    std::uint32_t m_PromotionClassHash{};

    // Linux XP2 RVA 0x20b44c0
    [[nodiscard]] std::uint32_t GetCollectionIndex() const { return m_CollectionIndex; }
    // Linux XP2 RVA 0x2bab250
    [[nodiscard]] std::uint32_t GetPromotionClassHash() const { return m_PromotionClassHash; }
    // Linux XP2 RVA 0x2315440
    [[nodiscard]] std::uint32_t GetTypeHash() const { return m_UnitPromotionTypeHash; }

};
}
