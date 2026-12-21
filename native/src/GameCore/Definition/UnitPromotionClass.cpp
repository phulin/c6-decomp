#include "String/BasicT.inl"
#include "GameCore/Definition/DefinitionReferenceCollection.inl"
#include <utility>
#include "GameCore/Definition/UnitPromotionClass.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Utilities/Functions.hpp"

// Linux XP2 RVA 0x20a1160
uint32 GameCore::Definition::UnitPromotionClass::GetCollectionIndex() const {
    return m_CollectionIndex;
}

// Linux XP2 RVA 0x20e9c50
uint32 GameCore::Definition::UnitPromotionClass::GetTypeHash() const {
    return m_PromotionClassTypeHash;
}

// Linux XP2 RVA 0x2110820
int32 GameCore::Definition::UnitPromotionClass::GetDatabaseRowId() const {
    return m_DatabaseRowId;
}

// Linux XP2 RVA 0x2276550
void GameCore::Definition::UnitPromotionClass::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x2315740
void GameCore::Definition::UnitPromotionClass::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

// Linux XP2 RVA 0x2c5fcb0
uint32 GameCore::Definition::UnitPromotionClass::GetPromotionClassTypeHash() const {
    return m_PromotionClassTypeHash;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x20e3200
const char * UnitPromotionClass::GetTypeName() const { return m_PromotionClassType.c_str(); }

// Linux XP2 RVA 0x221dc40
void UnitPromotionClass::SetName(const char * name) {
    if (name) {
        m_Name = name;
    } else {
        m_Name.Empty();
    }
}

// Linux XP2 RVA 0x221dc60
void UnitPromotionClass::SetPromotionClassType(const char * promotionClassType) {
    if (promotionClassType) {
        m_PromotionClassType = promotionClassType;
        m_PromotionClassTypeHash = GameCore::Utilities::MakeHash(promotionClassType);
    } else {
        m_PromotionClassType.Empty();
        m_PromotionClassTypeHash = 0;
    }
}

// Linux XP2 RVA 0x231f120
void UnitPromotionClass::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x295e360
const char * UnitPromotionClass::GetName() const {
    return m_Name.c_str();
}

// Linux XP2 RVA 0x2c5fc20
const char * UnitPromotionClass::GetPromotionClassType() const { return m_PromotionClassType.c_str(); }

// Linux XP2 RVA 0x22764e0
UnitPromotionClass::UnitPromotionClass() = default;

// Linux XP2 RVA 0x22818b0
// Linux XP2 RVA 0x22818f0
UnitPromotionClass::~UnitPromotionClass() = default;

// Linux XP2 RVA 0x2325570
void UnitPromotionClass::SetPromotionCollection(UnitPromotionReferenceCollection && promotionCollection) {
    m_PromotionCollection = std::move(promotionCollection);
}

// Linux XP2 RVA 0x2325630
void UnitPromotionClass::SetUnitCollection(UnitReferenceCollection && unitCollection) {
    m_UnitCollection = std::move(unitCollection);
}

} // namespace GameCore::Definition
