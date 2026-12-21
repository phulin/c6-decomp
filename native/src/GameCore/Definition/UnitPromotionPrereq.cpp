#include "String/BasicT.inl"
#include "GameCore/Definition/UnitPromotionPrereq.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/UnitPromotion.hpp"

// Linux XP2 RVA 0x2276820
void GameCore::Definition::UnitPromotionPrereq::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x2315f30
void GameCore::Definition::UnitPromotionPrereq::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

// Linux XP2 RVA 0x2324f90
int32 GameCore::Definition::UnitPromotionPrereq::GetDatabaseRowId() const {
    return m_DatabaseRowId;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x221dd70
void UnitPromotionPrereq::SetPrereqUnitPromotion(const char * prereqUnitPromotion) {
    if (prereqUnitPromotion) {
        m_PrereqUnitPromotion = prereqUnitPromotion;
    } else {
        m_PrereqUnitPromotion.Empty();
    }
}

// Linux XP2 RVA 0x221dd90
void UnitPromotionPrereq::SetUnitPromotion(const char * unitPromotion) {
    if (unitPromotion) {
        m_UnitPromotion = unitPromotion;
    } else {
        m_UnitPromotion.Empty();
    }
}

// Linux XP2 RVA 0x231f170
void UnitPromotionPrereq::ResolveProperties(::Database::IDatabaseQuery1 *) {}

// Linux XP2 RVA 0x2325660
void UnitPromotionPrereq::SetPrereqUnitPromotionReference(const GameCore::Definition::UnitPromotion * prereqUnitPromotionReference) { m_PrereqUnitPromotionReference = prereqUnitPromotionReference; }

// Linux XP2 RVA 0x2325690
void UnitPromotionPrereq::SetUnitPromotionReference(const GameCore::Definition::UnitPromotion * unitPromotionReference) { m_UnitPromotionReference = unitPromotionReference; }

// Linux XP2 RVA 0x2c190e0
const GameCore::Definition::UnitPromotion * UnitPromotionPrereq::GetPrereqUnitPromotionReference() const { return m_PrereqUnitPromotionReference; }

// Linux XP2 RVA 0x22767c0
UnitPromotionPrereq::UnitPromotionPrereq() = default;

// Linux XP2 RVA 0x2281940
// Linux XP2 RVA 0x2281970
UnitPromotionPrereq::~UnitPromotionPrereq() = default;

} // namespace GameCore::Definition
