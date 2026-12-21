#include "String/BasicT.inl"
#include "GameCore/Definition/DefinitionReferenceCollection.inl"
#include "GameCore/Optional.inl"
#include <utility>
#include "GameCore/Definition/UnitPromotion.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/UnitPromotionClass.hpp"
#include "GameCore/Utilities/Functions.hpp"

// Linux XP2 RVA 0x20b44c0
uint32 GameCore::Definition::UnitPromotion::GetCollectionIndex() const {
    return m_CollectionIndex;
}

// Linux XP2 RVA 0x21d6360
int32 GameCore::Definition::UnitPromotion::GetLevel() const {
    return m_Level;
}

// Linux XP2 RVA 0x2276280
void GameCore::Definition::UnitPromotion::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x2276290
void GameCore::Definition::UnitPromotion::SetColumn(int32 column) {
    this->m_Column = column;
}

// Linux XP2 RVA 0x22762a0
void GameCore::Definition::UnitPromotion::SetLevel(int32 level) {
    this->m_Level = level;
}

// Linux XP2 RVA 0x2314f10
void GameCore::Definition::UnitPromotion::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

// Linux XP2 RVA 0x2315440
uint32 GameCore::Definition::UnitPromotion::GetTypeHash() const {
    return m_UnitPromotionTypeHash;
}

// Linux XP2 RVA 0x2324ef0
int32 GameCore::Definition::UnitPromotion::GetDatabaseRowId() const {
    return m_DatabaseRowId;
}

// Linux XP2 RVA 0x2bab250
uint32 GameCore::Definition::UnitPromotion::GetPromotionClassHash() const {
    return m_PromotionClassHash;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x20b44d0
const char * UnitPromotion::GetUnitPromotionType() const { return m_UnitPromotionType.c_str(); }

// Linux XP2 RVA 0x221d940
void UnitPromotion::SetDescription(const char * description) {
    if (description) {
        m_Description = description;
    } else {
        m_Description.Empty();
    }
}

// Linux XP2 RVA 0x221d960
void UnitPromotion::SetName(const char * name) {
    if (name) {
        m_Name = name;
    } else {
        m_Name.Empty();
    }
}

// Linux XP2 RVA 0x221d980
void UnitPromotion::SetPromotionClass(const char * promotionClass) {
    if (promotionClass) m_PromotionClass = promotionClass;
    else m_PromotionClass.Clear();
    m_PromotionClassHash = promotionClass ? GameCore::Utilities::MakeHash(promotionClass) : 0;
}

// Linux XP2 RVA 0x221da00
void UnitPromotion::SetSpecialization(const char * specialization) {
    if (specialization) m_Specialization = specialization;
    else m_Specialization.Clear();
}

// Linux XP2 RVA 0x221da60
void UnitPromotion::SetUnitPromotionType(const char * unitPromotionType) {
    if (unitPromotionType) {
        m_UnitPromotionType = unitPromotionType;
        m_UnitPromotionTypeHash = GameCore::Utilities::MakeHash(unitPromotionType);
    } else {
        m_UnitPromotionType.Empty();
        m_UnitPromotionTypeHash = 0;
    }
}

// Linux XP2 RVA 0x231f0c0
void UnitPromotion::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231f0f0
const char * UnitPromotion::GetTypeName() const { return m_UnitPromotionType.c_str(); }

// Linux XP2 RVA 0x2325290
void UnitPromotion::SetPromotionClassReference(const GameCore::Definition::UnitPromotionClass * promotionClassReference) { m_PromotionClassReference = promotionClassReference; }

// Linux XP2 RVA 0x295bde0
const char * UnitPromotion::GetName() const {
    return m_Name.c_str();
}

// Linux XP2 RVA 0x2baa490
const char * UnitPromotion::GetPromotionClass() const { return m_PromotionClass.IsValid() ? m_PromotionClass.Get().c_str() : nullptr; }

// Linux XP2 RVA 0x22761c0
UnitPromotion::UnitPromotion() = default;

// Linux XP2 RVA 0x22817f0
// Linux XP2 RVA 0x2281850
UnitPromotion::~UnitPromotion() = default;

// Linux XP2 RVA 0x2c190b0
const UnitPromotionPrereqReferenceCollection & UnitPromotion::GetPrereqUnitPromotionCollection() const {
    return m_PrereqUnitPromotionCollection;
}

// Linux XP2 RVA 0x23251d0
void UnitPromotion::SetPrereqUnitPromotionCollection(UnitPromotionPrereqReferenceCollection && prereqUnitPromotionCollection) {
    m_PrereqUnitPromotionCollection = std::move(prereqUnitPromotionCollection);
}

} // namespace GameCore::Definition
