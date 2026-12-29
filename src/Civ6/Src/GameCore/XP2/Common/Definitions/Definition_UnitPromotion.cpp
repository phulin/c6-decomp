#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "Civ6/Src/GameCore/Shared/Optional.inl"
#include <utility>
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitPromotion.parts/UnitPromotion.inl"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitPromotionClass.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitPromotion.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitPromotionPrereq.h"
#include "Reconstruction/inc/Libraries.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
#include "Reconstruction/inc/GameCore/Definition/Functions.hpp"
#include "Reconstruction/src/Database/IDatabaseConnection1.hpp"

namespace GameCore::Definition {

class UnitPromotionPrereqUnitPromotionCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::UnitPromotionPrereqUnitPromotionCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitPromotionPrereq> > {
public:
    // XP2 declaration 0x2324ee0
    static const char * GetPropertySql();
    // XP2 declaration 0x2324f80
    static void AssignProperty(GameCore::Definition::UnitPromotion * unitPromotion, GameCore::Definition::UnitPromotionPrereqReferenceCollection && prereqUnitPromotionCollection);
};

inline const char * UnitPromotionPrereqUnitPromotionCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from UnitPromotionPrereqs as T1 "
           "inner join UnitPromotions as T2 on T2.UnitPromotionType = T1.UnitPromotion "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}

inline void UnitPromotionPrereqUnitPromotionCollectionPropertyBuilder::AssignProperty(UnitPromotion * unitPromotion, UnitPromotionPrereqReferenceCollection && prereqUnitPromotionCollection) {
    unitPromotion->SetPrereqUnitPromotionCollection(std::move(prereqUnitPromotionCollection));
}

class UnitPromotionPromotionClassReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::UnitPromotionPromotionClassReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2325270
    static const char * GetPropertySql();
    // XP2 declaration 0x2325280
    static void AssignProperty(GameCore::Definition::UnitPromotion * unitPromotion, const GameCore::Definition::UnitPromotionClass * promotionClassReference);
};

inline const char * UnitPromotionPromotionClassReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from UnitPromotionClasses as T1 "
           "inner join UnitPromotions as T2 on T2.PromotionClass = T1.PromotionClassType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void UnitPromotionPromotionClassReferencePropertyBuilder::AssignProperty(GameCore::Definition::UnitPromotion * row, const GameCore::Definition::UnitPromotionClass * value) {
    row->SetPromotionClassReference(value);
}

// Linux XP2 RVA 0x221d980
void UnitPromotion::SetPromotionClass(const char * promotionClass) {
    if (promotionClass) {
        m_PromotionClass = promotionClass;
        m_PromotionClassHash = GameCore::Utilities::MakeHash(promotionClass);
    } else {
        m_PromotionClass.Clear();
        m_PromotionClassHash = 0;
    }
}

// Linux XP2 RVA 0x221da00
void UnitPromotion::SetSpecialization(const char * specialization) {
    if (specialization) m_Specialization = specialization;
    else m_Specialization.Clear();
}

// Linux XP2 RVA 0x221daa0
GameCore::Definition::UnitPromotion * UnitPromotionCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x22761c0
    auto* row = new UnitPromotion();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetColumn(query->GetInt(1));
    row->SetDescription(query->GetText(2));
    row->SetLevel(query->GetInt(3));
    row->SetName(query->GetText(4));
    if (query->ColumnType(5) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetPromotionClass(nullptr);
    } else {
        row->SetPromotionClass(query->GetText(5));
    }
    if (query->ColumnType(6) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetSpecialization(nullptr);
    } else {
        row->SetSpecialization(query->GetText(6));
    }
    row->SetUnitPromotionType(query->GetText(7));
    return row;
}

// Linux XP2 RVA 0x2212030
void ResolveReferences_UnitPromotionPrereqUnitPromotionCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::UnitPromotionCollection & rows, const GameCore::Definition::UnitPromotionPrereqCollection & targets) {
    UnitPromotionPrereqUnitPromotionCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2212040
void ResolveReferences_UnitPromotionPromotionClassReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::UnitPromotionCollection & rows, const GameCore::Definition::UnitPromotionClassCollection & targets) {
    UnitPromotionPromotionClassReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

} // namespace GameCore::Definition

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitPromotion.parts/UnitPromotion.auto.inl"

namespace GameCore::Definition {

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

// Linux XP2 RVA 0x221dc20
const char * UnitPromotionCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from UnitPromotions";
}

// Linux XP2 RVA 0x221dc30
const char * UnitPromotionCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, Column, Description, Level, Name, PromotionClass, Specialization, UnitPromotionType "
           "FROM UnitPromotions ORDER BY rowid";
}

} // namespace GameCore::Definition
