#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitPromotionPrereq.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitPromotion.h"
#include "Reconstruction/inc/Libraries.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Reconstruction/inc/GameCore/Definition/Functions.hpp"
#include "Reconstruction/src/Database/IDatabaseConnection1.hpp"

namespace GameCore::Definition {

class UnitPromotionPrereqPrereqUnitPromotionReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::UnitPromotionPrereqPrereqUnitPromotionReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2325640
    static const char * GetPropertySql();
    // XP2 declaration 0x2325650
    static void AssignProperty(GameCore::Definition::UnitPromotionPrereq * unitPromotionPrereq, const GameCore::Definition::UnitPromotion * prereqUnitPromotionReference);
};

inline const char * UnitPromotionPrereqPrereqUnitPromotionReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from UnitPromotions as T1 "
           "inner join UnitPromotionPrereqs as T2 on T2.PrereqUnitPromotion = T1.UnitPromotionType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void UnitPromotionPrereqPrereqUnitPromotionReferencePropertyBuilder::AssignProperty(GameCore::Definition::UnitPromotionPrereq * row, const GameCore::Definition::UnitPromotion * value) {
    row->SetPrereqUnitPromotionReference(value);
}

class UnitPromotionPrereqUnitPromotionReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::UnitPromotionPrereqUnitPromotionReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2325670
    static const char * GetPropertySql();
    // XP2 declaration 0x2325680
    static void AssignProperty(GameCore::Definition::UnitPromotionPrereq * unitPromotionPrereq, const GameCore::Definition::UnitPromotion * unitPromotionReference);
};

inline const char * UnitPromotionPrereqUnitPromotionReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from UnitPromotions as T1 "
           "inner join UnitPromotionPrereqs as T2 on T2.UnitPromotion = T1.UnitPromotionType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void UnitPromotionPrereqUnitPromotionReferencePropertyBuilder::AssignProperty(GameCore::Definition::UnitPromotionPrereq * row, const GameCore::Definition::UnitPromotion * value) {
    row->SetUnitPromotionReference(value);
}

// Linux XP2 RVA 0x221ddb0
GameCore::Definition::UnitPromotionPrereq * UnitPromotionPrereqCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x22767c0
    auto* row = new UnitPromotionPrereq();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetPrereqUnitPromotion(query->GetText(1));
    row->SetUnitPromotion(query->GetText(2));
    return row;
}

// Linux XP2 RVA 0x2212070
void ResolveReferences_UnitPromotionPrereqPrereqUnitPromotionReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::UnitPromotionPrereqCollection & rows, const GameCore::Definition::UnitPromotionCollection & targets) {
    UnitPromotionPrereqPrereqUnitPromotionReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2212080
void ResolveReferences_UnitPromotionPrereqUnitPromotionReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::UnitPromotionPrereqCollection & rows, const GameCore::Definition::UnitPromotionCollection & targets) {
    UnitPromotionPrereqUnitPromotionReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

} // namespace GameCore::Definition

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

// Linux XP2 RVA 0x221de50
const char * UnitPromotionPrereqCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from UnitPromotionPrereqs";
}

// Linux XP2 RVA 0x221de60
const char * UnitPromotionPrereqCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, PrereqUnitPromotion, UnitPromotion FROM UnitPromotionPrereqs ORDER BY rowid";
}

} // namespace GameCore::Definition
