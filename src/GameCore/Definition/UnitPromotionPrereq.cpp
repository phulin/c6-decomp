#include "GameCore/Definition/UnitPromotionPrereq.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x221dd70
void UnitPromotionPrereq::SetPrereqUnitPromotion(const char* prereqUnitPromotion) {
    m_PrereqUnitPromotion = prereqUnitPromotion ? prereqUnitPromotion : "";
}

// Linux XP2 RVA 0x221dd90
void UnitPromotionPrereq::SetUnitPromotion(const char* unitPromotion) {
    m_UnitPromotion = unitPromotion ? unitPromotion : "";
}

// Linux XP2 RVA 0x22767c0
UnitPromotionPrereq::UnitPromotionPrereq() = default;

// Linux XP2 RVA 0x2281940
// Linux XP2 RVA 0x2281970
UnitPromotionPrereq::~UnitPromotionPrereq() = default;

// Linux XP2 RVA 0x231f170
void UnitPromotionPrereq::ResolveProperties(Database::IDatabaseQuery1*) {}

} // namespace GameCore::Definition


namespace GameCore::Definition {

    // Linux XP2 RVA 0x2324f90
    [[nodiscard]] std::int32_t UnitPromotionPrereq::GetDatabaseRowId() const { return m_DatabaseRowId; }

    // Linux XP2 RVA 0x2276820
    void UnitPromotionPrereq::SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }

    // Linux XP2 RVA 0x2315f30
    void UnitPromotionPrereq::SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

    // Linux XP2 RVA 0x2325660
    void UnitPromotionPrereq::SetPrereqUnitPromotionReference(const UnitPromotion* prereqUnitPromotionReference) { m_PrereqUnitPromotionReference = prereqUnitPromotionReference; }

    // Linux XP2 RVA 0x2325690
    void UnitPromotionPrereq::SetUnitPromotionReference(const UnitPromotion* unitPromotionReference) { m_UnitPromotionReference = unitPromotionReference; }

    // Linux XP2 RVA 0x2c190e0
    [[nodiscard]] const UnitPromotion* UnitPromotionPrereq::GetPrereqUnitPromotionReference() const { return m_PrereqUnitPromotionReference; }

}
