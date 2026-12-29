#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitPromotionPrereq.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitPromotion.h"
inline void GameCore::Definition::UnitPromotionPrereq::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::UnitPromotionPrereq::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline int32 GameCore::Definition::UnitPromotionPrereq::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
namespace GameCore::Definition {
inline void UnitPromotionPrereq::SetPrereqUnitPromotion(const char * prereqUnitPromotion) {
    if (prereqUnitPromotion) {
        m_PrereqUnitPromotion = prereqUnitPromotion;
    } else {
        m_PrereqUnitPromotion.Empty();
    }
}
}
namespace GameCore::Definition {
inline void UnitPromotionPrereq::SetUnitPromotion(const char * unitPromotion) {
    if (unitPromotion) {
        m_UnitPromotion = unitPromotion;
    } else {
        m_UnitPromotion.Empty();
    }
}
}
namespace GameCore::Definition {
inline void UnitPromotionPrereq::ResolveProperties(::Database::IDatabaseQuery1 *) noexcept {}
}
namespace GameCore::Definition {
inline void UnitPromotionPrereq::SetPrereqUnitPromotionReference(const GameCore::Definition::UnitPromotion * prereqUnitPromotionReference) { m_PrereqUnitPromotionReference = prereqUnitPromotionReference; }
}
namespace GameCore::Definition {
inline void UnitPromotionPrereq::SetUnitPromotionReference(const GameCore::Definition::UnitPromotion * unitPromotionReference) { m_UnitPromotionReference = unitPromotionReference; }
}
namespace GameCore::Definition {
}
