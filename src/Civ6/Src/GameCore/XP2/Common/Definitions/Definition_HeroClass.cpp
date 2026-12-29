#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/Shared/Optional.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_HeroClass.parts/HeroClass.inl"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_HeroClass.parts/HeroClass.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_HeroClass.h"
#include "Reconstruction/inc/Libraries.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Reconstruction/inc/GameCore/Definition/Functions.hpp"
#include "Reconstruction/src/Database/IDatabaseConnection1.hpp"

namespace GameCore::Definition {

class HeroClassDiscoveryMinEraReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::HeroClassDiscoveryMinEraReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2296a40
    static const char * GetPropertySql();
    // XP2 declaration 0x2296a80
    static void AssignProperty(GameCore::Definition::HeroClass * heroClass, const GameCore::Definition::Era * discoveryMinEraReference);
};

inline const char * HeroClassDiscoveryMinEraReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Eras as T1 "
           "inner join HeroClasses as T2 on T2.DiscoveryMinEraType = T1.EraType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void HeroClassDiscoveryMinEraReferencePropertyBuilder::AssignProperty(GameCore::Definition::HeroClass * row, const GameCore::Definition::Era * value) {
    row->SetDiscoveryMinEraReference(value);
}

class HeroClassUnitReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::HeroClassUnitReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2296aa0
    static const char * GetPropertySql();
    // XP2 declaration 0x2296ab0
    static void AssignProperty(GameCore::Definition::HeroClass * heroClass, const GameCore::Definition::Unit * unitReference);
};

inline const char * HeroClassUnitReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Units as T1 "
           "inner join HeroClasses as T2 on T2.UnitType = T1.UnitType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void HeroClassUnitReferencePropertyBuilder::AssignProperty(GameCore::Definition::HeroClass * row, const GameCore::Definition::Unit * value) {
    row->SetUnitReference(value);
}

void HeroClass::SetArtifactGreatWorkType(const char * artifactGreatWorkType) {
    if (artifactGreatWorkType) {
        m_ArtifactGreatWorkType = artifactGreatWorkType;
        m_ArtifactGreatWorkTypeHash = GameCore::Utilities::MakeHash(artifactGreatWorkType);
    } else {
        m_ArtifactGreatWorkType.Clear();
        m_ArtifactGreatWorkTypeHash = 0;
    }
}

void HeroClass::SetDiscoveryMinEraType(const char * discoveryMinEraType) {
    if (discoveryMinEraType) {
        m_DiscoveryMinEraType = discoveryMinEraType;
        m_DiscoveryMinEraTypeHash = GameCore::Utilities::MakeHash(discoveryMinEraType);
    } else {
        m_DiscoveryMinEraType.Clear();
        m_DiscoveryMinEraTypeHash = 0;
    }
}

void HeroClass::SetEpicGreatWorkType(const char * epicGreatWorkType) {
    if (epicGreatWorkType) {
        m_EpicGreatWorkType = epicGreatWorkType;
        m_EpicGreatWorkTypeHash = GameCore::Utilities::MakeHash(epicGreatWorkType);
    } else {
        m_EpicGreatWorkType.Clear();
        m_EpicGreatWorkTypeHash = 0;
    }
}

// Linux XP2 RVA 0x21fea00
GameCore::Definition::HeroClass * HeroClassCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2239920
    auto* row = new HeroClass();
    row->SetDatabaseRowId(query->GetInt(0));
    if (query->ColumnType(1) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetArtifactGreatWorkType(nullptr);
    } else {
        row->SetArtifactGreatWorkType(query->GetText(1));
    }
    row->SetCreationProjectType(query->GetText(2));
    row->SetDescription(query->GetText(3));
    if (query->ColumnType(4) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetDiscoveryMinEraType(nullptr);
    } else {
        row->SetDiscoveryMinEraType(query->GetText(4));
    }
    if (query->ColumnType(5) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetEpicGreatWorkType(nullptr);
    } else {
        row->SetEpicGreatWorkType(query->GetText(5));
    }
    row->SetHeroClassType(query->GetText(6));
    row->SetName(query->GetText(7));
    row->SetUnitType(query->GetText(8));
    return row;
}

// Linux XP2 RVA 0x21febf0
void ResolveReferences_HeroClassDiscoveryMinEraReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::HeroClassCollection & rows, const GameCore::Definition::EraCollection & targets) {
    HeroClassDiscoveryMinEraReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21fec00
void ResolveReferences_HeroClassUnitReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::HeroClassCollection & rows, const GameCore::Definition::UnitCollection & targets) {
    HeroClassUnitReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21fe800
void HeroClass::SetCreationProjectType(const char * creationProjectType) {
    if (creationProjectType) {
        m_CreationProjectType = creationProjectType;
        m_CreationProjectTypeHash = GameCore::Utilities::MakeHash(creationProjectType);
    } else {
        m_CreationProjectType.Empty();
        m_CreationProjectTypeHash = 0;
    }
}

// Linux XP2 RVA 0x21fe840
void HeroClass::SetDescription(const char * description) {
    if (description) m_Description = description;
    else m_Description.Empty();
}

// Linux XP2 RVA 0x21fe960
void HeroClass::SetHeroClassType(const char * heroClassType) {
    if (heroClassType) {
        m_HeroClassType = heroClassType;
        m_HeroClassTypeHash = GameCore::Utilities::MakeHash(heroClassType);
    } else {
        m_HeroClassType.Empty();
        m_HeroClassTypeHash = 0;
    }
}

// Linux XP2 RVA 0x21fe9a0
void HeroClass::SetName(const char * name) {
    if (name) m_Name = name;
    else m_Name.Empty();
}

// Linux XP2 RVA 0x21fe9c0
void HeroClass::SetUnitType(const char * unitType) {
    if (unitType) {
        m_UnitType = unitType;
        m_UnitTypeHash = GameCore::Utilities::MakeHash(unitType);
    } else {
        m_UnitType.Empty();
        m_UnitTypeHash = 0;
    }
}

// Linux XP2 RVA 0x21febd0
const char * HeroClassCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from HeroClasses";
}

// Linux XP2 RVA 0x21febe0
const char * HeroClassCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, ArtifactGreatWorkType, CreationProjectType, Description, DiscoveryMinEraType, "
           "EpicGreatWorkType, HeroClassType, Name, UnitType FROM HeroClasses ORDER BY rowid";
}

} // namespace GameCore::Definition
