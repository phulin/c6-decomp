#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class UnitPromotionClass : public IProperties {
public:
    std::int32_t m_DatabaseRowId{};
    UnitPromotionReferenceCollection m_PromotionCollection{};
    UnitReferenceCollection m_UnitCollection{};

    // Linux XP2 RVA 0x2110820
    [[nodiscard]] std::int32_t GetDatabaseRowId() const { return m_DatabaseRowId; }
    // Linux XP2 RVA 0x2276550
    void SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }
    // Linux XP2 RVA 0x2315740
    void SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }
    // Linux XP2 RVA 0x2325570
    void SetPromotionCollection(UnitPromotionReferenceCollection&& promotionCollection) { m_PromotionCollection = std::move(promotionCollection); }
    // Linux XP2 RVA 0x2325630
    void SetUnitCollection(UnitReferenceCollection&& unitCollection) { m_UnitCollection = std::move(unitCollection); }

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

    // XP2 declaration 0x221dc40
    void SetName(const char * name);
    // XP2 declaration 0x221dc60
    void SetPromotionClassType(const char * promotionClassType);
    // XP2 declaration 0x22764e0
    static void Construct();
    // XP2 declaration 0x22818b0
    // XP2 declaration 0x22818f0
    void Destruct();
    // XP2 declaration 0x231f120
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x295e360
    const char * GetName() const;
};
}
