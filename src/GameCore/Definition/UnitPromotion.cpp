#include "GameCore/Definition/UnitPromotion.hpp"
#include "GameCore/Utilities/MakeHash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x221d940
void UnitPromotion::SetDescription(const char* description) {
    m_Description = description ? description : "";
}

// Linux XP2 RVA 0x221d960
void UnitPromotion::SetName(const char* name) {
    m_Name = name ? name : "";
}

// Linux XP2 RVA 0x221d980
void UnitPromotion::SetPromotionClass(const char* promotionClass) {
    if (promotionClass) m_PromotionClass = promotionClass;
    else m_PromotionClass.reset();
    m_PromotionClassHash = promotionClass ? GameCore::Utilities::MakeHash(promotionClass) : 0;
}

// Linux XP2 RVA 0x221da00
void UnitPromotion::SetSpecialization(const char* specialization) {
    if (specialization) m_Specialization = specialization;
    else m_Specialization.reset();
}

// Linux XP2 RVA 0x221da60
void UnitPromotion::SetUnitPromotionType(const char* unitPromotionType) {
    m_UnitPromotionType = unitPromotionType ? unitPromotionType : "";
    m_UnitPromotionTypeHash = unitPromotionType ? GameCore::Utilities::MakeHash(unitPromotionType) : 0;
}

// Linux XP2 RVA 0x22761c0
UnitPromotion::UnitPromotion() = default;

// Linux XP2 RVA 0x22817f0
// Linux XP2 RVA 0x2281850
UnitPromotion::~UnitPromotion() = default;

// Linux XP2 RVA 0x231f0c0
void UnitPromotion::ResolveProperties(Database::IDatabaseQuery1* query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x295bde0
const char* UnitPromotion::GetName() const {
    return m_Name.c_str();
}

} // namespace GameCore::Definition


namespace GameCore::Definition {

    // Linux XP2 RVA 0x2324ef0
    [[nodiscard]] std::int32_t UnitPromotion::GetDatabaseRowId() const { return m_DatabaseRowId; }

    // Linux XP2 RVA 0x2276280
    void UnitPromotion::SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }

    // Linux XP2 RVA 0x2314f10
    void UnitPromotion::SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

    // Linux XP2 RVA 0x2276290
    void UnitPromotion::SetColumn(std::int32_t column) { m_Column = column; }

    // Linux XP2 RVA 0x21d6360
    [[nodiscard]] std::int32_t UnitPromotion::GetLevel() const { return m_Level; }

    // Linux XP2 RVA 0x22762a0
    void UnitPromotion::SetLevel(std::int32_t level) { m_Level = level; }

    // Linux XP2 RVA 0x23251d0
    void UnitPromotion::SetPrereqUnitPromotionCollection(UnitPromotionPrereqReferenceCollection&& prereqUnitPromotionCollection) { m_PrereqUnitPromotionCollection = std::move(prereqUnitPromotionCollection); }

    // Linux XP2 RVA 0x2325290
    void UnitPromotion::SetPromotionClassReference(const UnitPromotionClass* promotionClassReference) { m_PromotionClassReference = promotionClassReference; }

    // Linux XP2 RVA 0x2c190b0
    [[nodiscard]] const DefinitionReferenceCollection<UnitPromotionPrereq>& UnitPromotion::GetPrereqUnitPromotionCollection() const { return m_PrereqUnitPromotionCollection; }

    // Linux XP2 RVA 0x2baa490
    [[nodiscard]] const char* UnitPromotion::GetPromotionClass() const { return m_PromotionClass ? m_PromotionClass->c_str() : nullptr; }

    // Linux XP2 RVA 0x231f0f0
    [[nodiscard]] const char* UnitPromotion::GetTypeName() const { return m_UnitPromotionType.c_str(); }

    // Linux XP2 RVA 0x20b44d0
    [[nodiscard]] const char* UnitPromotion::GetUnitPromotionType() const { return m_UnitPromotionType.c_str(); }

    // Linux XP2 RVA 0x20b44c0
    [[nodiscard]] std::uint32_t UnitPromotion::GetCollectionIndex() const { return m_CollectionIndex; }

    // Linux XP2 RVA 0x2bab250
    [[nodiscard]] std::uint32_t UnitPromotion::GetPromotionClassHash() const { return m_PromotionClassHash; }

    // Linux XP2 RVA 0x2315440
    [[nodiscard]] std::uint32_t UnitPromotion::GetTypeHash() const { return m_UnitPromotionTypeHash; }

}
