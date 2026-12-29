#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatPersonClass.parts/GreatPersonClassDistrictValue.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatPersonClass.parts/GreatPersonClassName.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "Civ6/Src/GameCore/Shared/Optional.inl"
#include <utility>
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatPersonClass.parts/GreatPersonClass.inl"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_PseudoYield.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatPersonClass.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_ExcludedGreatPersonClass.h"
#include "Reconstruction/inc/Libraries.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
#include "Reconstruction/inc/GameCore/Definition/Functions.hpp"
#include "Reconstruction/src/Database/IDatabaseConnection1.hpp"

namespace GameCore::Definition {

class GreatPersonClassDistrictReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::GreatPersonClassDistrictReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2295b40
    static const char * GetPropertySql();
    // XP2 declaration 0x2295b70
    static void AssignProperty(GameCore::Definition::GreatPersonClass * greatPersonClass, const GameCore::Definition::District * districtReference);
};

inline const char * GreatPersonClassDistrictReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Districts as T1 "
           "inner join GreatPersonClasses as T2 on T2.DistrictType = T1.DistrictType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void GreatPersonClassDistrictReferencePropertyBuilder::AssignProperty(GameCore::Definition::GreatPersonClass * row, const GameCore::Definition::District * value) {
    row->SetDistrictReference(value);
}

class GreatPersonClassExclusionReferencePropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::GreatPersonClassExclusionReferencePropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::ExcludedGreatPersonClass> > {
public:
    // XP2 declaration 0x2295b90
    static const char * GetPropertySql();
    // XP2 declaration 0x2295c20
    static void AssignProperty(GameCore::Definition::GreatPersonClass * greatPersonClass, GameCore::Definition::ExcludedGreatPersonClassReferenceCollection && exclusionReference);
};

inline const char * GreatPersonClassExclusionReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from ExcludedGreatPersonClasses as T1 "
           "inner join GreatPersonClasses as T2 on T2.GreatPersonClassType = T1.GreatPersonClassType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}

inline void GreatPersonClassExclusionReferencePropertyBuilder::AssignProperty(GreatPersonClass * greatPersonClass, ExcludedGreatPersonClassReferenceCollection && exclusionReference) {
    greatPersonClass->SetExclusionReference(std::move(exclusionReference));
}

class GreatPersonClassPseudoYieldReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::GreatPersonClassPseudoYieldReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2295f00
    static const char * GetPropertySql();
    // XP2 declaration 0x2295f10
    static void AssignProperty(GameCore::Definition::GreatPersonClass * greatPersonClass, const GameCore::Definition::PseudoYield * pseudoYieldReference);
};

inline const char * GreatPersonClassPseudoYieldReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from PseudoYields as T1 "
           "inner join GreatPersonClasses as T2 on T2.PseudoYieldType = T1.PseudoYieldType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void GreatPersonClassPseudoYieldReferencePropertyBuilder::AssignProperty(GameCore::Definition::GreatPersonClass * row, const GameCore::Definition::PseudoYield * value) {
    row->SetPseudoYieldReference(value);
}

class GreatPersonClassUnitReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::GreatPersonClassUnitReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2295f30
    static const char * GetPropertySql();
    // XP2 declaration 0x2295f40
    static void AssignProperty(GameCore::Definition::GreatPersonClass * greatPersonClass, const GameCore::Definition::Unit * unitReference);
};

inline const char * GreatPersonClassUnitReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Units as T1 "
           "inner join GreatPersonClasses as T2 on T2.UnitType = T1.UnitType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void GreatPersonClassUnitReferencePropertyBuilder::AssignProperty(GameCore::Definition::GreatPersonClass * row, const GameCore::Definition::Unit * value) {
    row->SetUnitReference(value);
}

// Linux XP2 RVA 0x21fc2c0
void GreatPersonClass::SetPseudoYieldType(const char * pseudoYieldType) {
    if (pseudoYieldType) m_PseudoYieldType = pseudoYieldType;
    else m_PseudoYieldType.Clear();
}

// Linux XP2 RVA 0x21fc360
GreatPersonClass * GreatPersonClassCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x22376a0
    auto* row = new GreatPersonClass();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetActionIcon(query->GetText(1));
    row->SetIsAvailableInTimeline(query->GetBool(2));
    row->SetDistrictType(query->GetText(3));
    row->SetIsGenerateDuplicateIndividuals(query->GetBool(4));
    row->SetGreatPersonClassType(query->GetText(5));
    row->SetIconString(query->GetText(6));
    if (query->ColumnType(7) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetMaxPlayerInstances(Optional<int>(nullptr));
    } else {
        row->SetMaxPlayerInstances(Optional<int>(query->GetInt(7)));
    }
    row->SetName(query->GetText(8));
    if (query->ColumnType(9) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetPseudoYieldType(nullptr);
    } else {
        row->SetPseudoYieldType(query->GetText(9));
    }
    row->SetUnitType(query->GetText(10));
    return row;
}

// Linux XP2 RVA 0x21fc590
void ResolveReferences_GreatPersonClassDistrictReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::GreatPersonClassCollection & rows, const GameCore::Definition::DistrictCollection & targets) {
    GreatPersonClassDistrictReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21fc5a0
void ResolveReferences_GreatPersonClassExclusionReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::GreatPersonClassCollection & rows, const GameCore::Definition::ExcludedGreatPersonClassCollection & targets) {
    GreatPersonClassExclusionReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21fc5b0
void ResolveReferences_GreatPersonClassPseudoYieldReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::GreatPersonClassCollection & rows, const GameCore::Definition::PseudoYieldCollection & targets) {
    GreatPersonClassPseudoYieldReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21fc5c0
void ResolveReferences_GreatPersonClassUnitReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::GreatPersonClassCollection & rows, const GameCore::Definition::UnitCollection & targets) {
    GreatPersonClassUnitReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

} // namespace GameCore::Definition

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatPersonClass.parts/GreatPersonClass.auto.inl"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21fc200
void GreatPersonClass::SetActionIcon(const char * actionIcon) {
    if (actionIcon) m_ActionIcon = actionIcon;
    else m_ActionIcon.Empty();
}

// Linux XP2 RVA 0x21fc220
void GreatPersonClass::SetDistrictType(const char * districtType) {
    if (districtType) m_DistrictType = districtType;
    else m_DistrictType.Empty();
}

// Linux XP2 RVA 0x21fc240
void GreatPersonClass::SetGreatPersonClassType(const char * greatPersonClassType) {
    if (greatPersonClassType) {
        m_GreatPersonClassType = greatPersonClassType;
        m_GreatPersonClassTypeHash = GameCore::Utilities::MakeHash(greatPersonClassType);
    } else {
        m_GreatPersonClassType.Empty();
        m_GreatPersonClassTypeHash = 0;
    }
}

// Linux XP2 RVA 0x21fc280
void GreatPersonClass::SetIconString(const char * iconString) {
    if (iconString) m_IconString = iconString;
    else m_IconString.Empty();
}

// Linux XP2 RVA 0x21fc2a0
void GreatPersonClass::SetName(const char * name) {
    if (name) m_Name = name;
    else m_Name.Empty();
}

// Linux XP2 RVA 0x21fc320
void GreatPersonClass::SetUnitType(const char * unitType) {
    if (unitType) {
        m_UnitType = unitType;
        m_UnitTypeHash = GameCore::Utilities::MakeHash(unitType);
    } else {
        m_UnitType.Empty();
        m_UnitTypeHash = 0;
    }
}

// Linux XP2 RVA 0x21fc570
const char * GreatPersonClassCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from GreatPersonClasses";
}

// Linux XP2 RVA 0x21fc580
const char * GreatPersonClassCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, ActionIcon, AvailableInTimeline, DistrictType, GenerateDuplicateIndividuals, "
           "GreatPersonClassType, IconString, MaxPlayerInstances, Name, PseudoYieldType, UnitType FROM "
           "GreatPersonClasses ORDER BY rowid";
}

} // namespace GameCore::Definition
