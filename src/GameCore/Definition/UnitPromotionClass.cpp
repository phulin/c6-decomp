#include "GameCore/Definition/UnitPromotionClass.hpp"
#include "GameCore/Utilities/MakeHash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x221dc40
void UnitPromotionClass::SetName(const char* name) {
    m_Name = name ? name : "";
}

// Linux XP2 RVA 0x221dc60
void UnitPromotionClass::SetPromotionClassType(const char* promotionClassType) {
    m_PromotionClassType = promotionClassType ? promotionClassType : "";
    m_PromotionClassTypeHash = promotionClassType ? GameCore::Utilities::MakeHash(promotionClassType) : 0;
}

// Linux XP2 RVA 0x22764e0
UnitPromotionClass::UnitPromotionClass() = default;

// Linux XP2 RVA 0x22818b0
// Linux XP2 RVA 0x22818f0
UnitPromotionClass::~UnitPromotionClass() = default;

// Linux XP2 RVA 0x231f120
void UnitPromotionClass::ResolveProperties(Database::IDatabaseQuery1* query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x295e360
const char* UnitPromotionClass::GetName() const {
    return m_Name.c_str();
}

} // namespace GameCore::Definition


namespace GameCore::Definition {

    // Linux XP2 RVA 0x2110820
    [[nodiscard]] std::int32_t UnitPromotionClass::GetDatabaseRowId() const { return m_DatabaseRowId; }

    // Linux XP2 RVA 0x2276550
    void UnitPromotionClass::SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }

    // Linux XP2 RVA 0x2315740
    void UnitPromotionClass::SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

    // Linux XP2 RVA 0x2325570
    void UnitPromotionClass::SetPromotionCollection(UnitPromotionReferenceCollection&& promotionCollection) { m_PromotionCollection = std::move(promotionCollection); }

    // Linux XP2 RVA 0x2325630
    void UnitPromotionClass::SetUnitCollection(UnitReferenceCollection&& unitCollection) { m_UnitCollection = std::move(unitCollection); }

    // Linux XP2 RVA 0x2c5fc20
    [[nodiscard]] const char* UnitPromotionClass::GetPromotionClassType() const { return m_PromotionClassType.c_str(); }

    // Linux XP2 RVA 0x20e3200
    [[nodiscard]] const char* UnitPromotionClass::GetTypeName() const { return m_PromotionClassType.c_str(); }

    // Linux XP2 RVA 0x20a1160
    [[nodiscard]] std::uint32_t UnitPromotionClass::GetCollectionIndex() const { return m_CollectionIndex; }

    // Linux XP2 RVA 0x2c5fcb0
    [[nodiscard]] std::uint32_t UnitPromotionClass::GetPromotionClassTypeHash() const { return m_PromotionClassTypeHash; }

    // Linux XP2 RVA 0x20e9c50
    [[nodiscard]] std::uint32_t UnitPromotionClass::GetTypeHash() const { return m_PromotionClassTypeHash; }

}
