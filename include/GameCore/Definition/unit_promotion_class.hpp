#pragma once

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class UnitPromotionClass : public IProperties {
public:
    std::string m_PromotionClassType{};

    // Linux XP2 RVA 0x2c5fc20
    [[nodiscard]] const char* GetPromotionClassType() const { return m_PromotionClassType.c_str(); }
    // Linux XP2 RVA 0x20e3200
    [[nodiscard]] const char* GetTypeName() const { return m_PromotionClassType.c_str(); }

    std::uint32_t m_CollectionIndex{};
    std::uint32_t m_PromotionClassTypeHash{};

    // Linux XP2 RVA 0x20a1160
    [[nodiscard]] std::uint32_t GetCollectionIndex() const { return m_CollectionIndex; }
    // Linux XP2 RVA 0x2c5fcb0
    [[nodiscard]] std::uint32_t GetPromotionClassTypeHash() const { return m_PromotionClassTypeHash; }
    // Linux XP2 RVA 0x20e9c50
    [[nodiscard]] std::uint32_t GetTypeHash() const { return m_PromotionClassTypeHash; }

};
}
