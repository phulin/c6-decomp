#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "Civ6/Src/GameCore/Shared/Optional.inl"
#include <utility>
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.parts/Era.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.parts/EraReferences.inl"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BonusMinorStartingUnit.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_MajorStartingUnit.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_StartingBuilding.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_StartingBoostedCivic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_StartingCivic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_StartEra.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_StartEra.parts/StartEra.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_StartingGovernment.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_StartingBoostedTechnology.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.h"
#include "Reconstruction/inc/Libraries.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Reconstruction/inc/GameCore/Definition/Functions.hpp"
#include "Reconstruction/src/Database/IDatabaseConnection1.hpp"

namespace GameCore::Definition {

class EraBonusMinorStartingUnitCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::EraBonusMinorStartingUnitCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::BonusMinorStartingUnit> > {
public:
    // XP2 declaration 0x2290c40
    static const char * GetPropertySql();
    // XP2 declaration 0x2290cf0
    static void AssignProperty(GameCore::Definition::Era * era, GameCore::Definition::BonusMinorStartingUnitReferenceCollection && bonusMinorStartingUnitCollection);
};

inline const char * EraBonusMinorStartingUnitCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from BonusMinorStartingUnits as T1 "
           "inner join Eras as T2 on T2.EraType = T1.Era "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}

inline void EraBonusMinorStartingUnitCollectionPropertyBuilder::AssignProperty(Era * era, BonusMinorStartingUnitReferenceCollection && bonusMinorStartingUnitCollection) {
    era->SetBonusMinorStartingUnitCollection(std::move(bonusMinorStartingUnitCollection));
}

class EraCivicCollectionReferencePropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::EraCivicCollectionReferencePropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Civic> > {
public:
    // XP2 declaration 0x2290fd0
    static const char * GetPropertySql();
    // XP2 declaration 0x2291010
    static void AssignProperty(GameCore::Definition::Era * era, GameCore::Definition::CivicReferenceCollection && civicCollectionReference);
};

inline const char * EraCivicCollectionReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Civics as T1 "
           "inner join Eras as T2 on T2.EraType = T1.EraType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}

inline void EraCivicCollectionReferencePropertyBuilder::AssignProperty(Era * era, CivicReferenceCollection && civicCollectionReference) {
    era->SetCivicCollectionReference(std::move(civicCollectionReference));
}

class EraMajorStartingUnitCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::EraMajorStartingUnitCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::MajorStartingUnit> > {
public:
    // XP2 declaration 0x22912f0
    static const char * GetPropertySql();
    // XP2 declaration 0x2291380
    static void AssignProperty(GameCore::Definition::Era * era, GameCore::Definition::MajorStartingUnitReferenceCollection && majorStartingUnitCollection);
};

inline const char * EraMajorStartingUnitCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from MajorStartingUnits as T1 "
           "inner join Eras as T2 on T2.EraType = T1.Era "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}

inline void EraMajorStartingUnitCollectionPropertyBuilder::AssignProperty(Era * era, MajorStartingUnitReferenceCollection && majorStartingUnitCollection) {
    era->SetMajorStartingUnitCollection(std::move(majorStartingUnitCollection));
}

class EraStartingBuildingCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::EraStartingBuildingCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartingBuilding> > {
public:
    // XP2 declaration 0x2291670
    static const char * GetPropertySql();
    // XP2 declaration 0x2291680
    static void AssignProperty(GameCore::Definition::Era * era, GameCore::Definition::StartingBuildingReferenceCollection && startingBuildingCollection);
};

inline const char * EraStartingBuildingCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from StartingBuildings as T1 "
           "inner join Eras as T2 on T2.EraType = T1.Era "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}

inline void EraStartingBuildingCollectionPropertyBuilder::AssignProperty(Era * era, StartingBuildingReferenceCollection && startingBuildingCollection) {
    era->SetStartingBuildingCollection(std::move(startingBuildingCollection));
}

class EraStartingCivicBoostedCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::EraStartingCivicBoostedCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartingBoostedCivic> > {
public:
    // XP2 declaration 0x22916a0
    static const char * GetPropertySql();
    // XP2 declaration 0x2291730
    static void AssignProperty(GameCore::Definition::Era * era, GameCore::Definition::StartingBoostedCivicReferenceCollection && startingCivicBoostedCollection);
};

inline const char * EraStartingCivicBoostedCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from StartingBoostedCivics as T1 "
           "inner join Eras as T2 on T2.EraType = T1.Era "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}

inline void EraStartingCivicBoostedCollectionPropertyBuilder::AssignProperty(Era * era, StartingBoostedCivicReferenceCollection && startingCivicBoostedCollection) {
    era->SetStartingCivicBoostedCollection(std::move(startingCivicBoostedCollection));
}

class EraStartingCivicCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::EraStartingCivicCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartingCivic> > {
public:
    // XP2 declaration 0x2291a20
    static const char * GetPropertySql();
    // XP2 declaration 0x2291a30
    static void AssignProperty(GameCore::Definition::Era * era, GameCore::Definition::StartingCivicReferenceCollection && startingCivicCollection);
};

inline const char * EraStartingCivicCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from StartingCivics as T1 "
           "inner join Eras as T2 on T2.EraType = T1.Era "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}

inline void EraStartingCivicCollectionPropertyBuilder::AssignProperty(Era * era, StartingCivicReferenceCollection && startingCivicCollection) {
    era->SetStartingCivicCollection(std::move(startingCivicCollection));
}

class EraStartingEraCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::EraStartingEraCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartEra> > {
public:
    // XP2 declaration 0x2291a50
    static const char * GetPropertySql();
    // XP2 declaration 0x2291ae0
    static void AssignProperty(GameCore::Definition::Era * era, GameCore::Definition::StartEraReferenceCollection && startingEraCollection);
};

inline const char * EraStartingEraCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from StartEras as T1 "
           "inner join Eras as T2 on T2.EraType = T1.EraType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}

inline void EraStartingEraCollectionPropertyBuilder::AssignProperty(Era * era, StartEraReferenceCollection && startingEraCollection) {
    era->SetStartingEraCollection(std::move(startingEraCollection));
}

class EraStartingGovernmentCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::EraStartingGovernmentCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartingGovernment> > {
public:
    // XP2 declaration 0x2291dd0
    static const char * GetPropertySql();
    // XP2 declaration 0x2291e60
    static void AssignProperty(GameCore::Definition::Era * era, GameCore::Definition::StartingGovernmentReferenceCollection && startingGovernmentCollection);
};

inline const char * EraStartingGovernmentCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from StartingGovernments as T1 "
           "inner join Eras as T2 on T2.EraType = T1.Era "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}

inline void EraStartingGovernmentCollectionPropertyBuilder::AssignProperty(Era * era, StartingGovernmentReferenceCollection && startingGovernmentCollection) {
    era->SetStartingGovernmentCollection(std::move(startingGovernmentCollection));
}

class EraStartingTechnologyBoostedCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::EraStartingTechnologyBoostedCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartingBoostedTechnology> > {
public:
    // XP2 declaration 0x2292150
    static const char * GetPropertySql();
    // XP2 declaration 0x22921e0
    static void AssignProperty(GameCore::Definition::Era * era, GameCore::Definition::StartingBoostedTechnologyReferenceCollection && startingTechnologyBoostedCollection);
};

inline const char * EraStartingTechnologyBoostedCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from StartingBoostedTechnologies as T1 "
           "inner join Eras as T2 on T2.EraType = T1.Era "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}

inline void EraStartingTechnologyBoostedCollectionPropertyBuilder::AssignProperty(Era * era, StartingBoostedTechnologyReferenceCollection && startingTechnologyBoostedCollection) {
    era->SetStartingTechnologyBoostedCollection(std::move(startingTechnologyBoostedCollection));
}

class EraTechCollectionReferencePropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::EraTechCollectionReferencePropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Technology> > {
public:
    // XP2 declaration 0x22924d0
    static const char * GetPropertySql();
    // XP2 declaration 0x2292510
    static void AssignProperty(GameCore::Definition::Era * era, GameCore::Definition::TechnologyReferenceCollection && techCollectionReference);
};

inline const char * EraTechCollectionReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Technologies as T1 "
           "inner join Eras as T2 on T2.EraType = T1.EraType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}

inline void EraTechCollectionReferencePropertyBuilder::AssignProperty(Era * era, TechnologyReferenceCollection && techCollectionReference) {
    era->SetTechCollectionReference(std::move(techCollectionReference));
}

// Linux XP2 RVA 0x21f7a10
void Era::SetDescription(const char * description) {
    if (description) m_Description = description;
    else m_Description.Clear();
}

// Linux XP2 RVA 0x21f7a70
void Era::SetEraCivicBackgroundTexture(const char * eraCivicBackgroundTexture) {
    if (eraCivicBackgroundTexture) m_EraCivicBackgroundTexture = eraCivicBackgroundTexture;
    else m_EraCivicBackgroundTexture.Clear();
}

// Linux XP2 RVA 0x21f7ad0
void Era::SetEraTechBackgroundTexture(const char * eraTechBackgroundTexture) {
    if (eraTechBackgroundTexture) m_EraTechBackgroundTexture = eraTechBackgroundTexture;
    else m_EraTechBackgroundTexture.Clear();
}

// Linux XP2 RVA 0x21f7b90
void Era::SetWarmongerLevelDescription(const char * warmongerLevelDescription) {
    if (warmongerLevelDescription) m_WarmongerLevelDescription = warmongerLevelDescription;
    else m_WarmongerLevelDescription.Clear();
}

// Linux XP2 RVA 0x227b7f0
// Linux XP2 RVA 0x227b8c0

// Linux XP2 RVA 0x21f7bf0
Era * EraCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x22320c0
    auto* row = new Era();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetChronologyIndex(query->GetInt(1));
    if (query->ColumnType(2) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetDescription(nullptr);
    } else {
        row->SetDescription(query->GetText(2));
    }
    row->SetEmbarkedUnitStrength(query->GetInt(3));
    if (query->ColumnType(4) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetEraCivicBackgroundTexture(nullptr);
    } else {
        row->SetEraCivicBackgroundTexture(query->GetText(4));
    }
    row->SetEraCivicBackgroundTextureOffsetX(query->GetInt(5));
    if (query->ColumnType(6) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetEraTechBackgroundTexture(nullptr);
    } else {
        row->SetEraTechBackgroundTexture(query->GetText(6));
    }
    row->SetEraTechBackgroundTextureOffsetX(query->GetInt(7));
    row->SetEraType(query->GetText(8));
    row->SetGreatPersonBaseCost(query->GetInt(9));
    row->SetName(query->GetText(10));
    if (query->ColumnType(11) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetTechTreeLayoutMethod(Optional<int>(nullptr));
    } else {
        row->SetTechTreeLayoutMethod(Optional<int>(query->GetInt(11)));
    }
    if (query->ColumnType(12) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetWarmongerLevelDescription(nullptr);
    } else {
        row->SetWarmongerLevelDescription(query->GetText(12));
    }
    row->SetWarmongerPoints(query->GetInt(13));
    return row;
}

// Linux XP2 RVA 0x21f7ea0
void ResolveReferences_EraBonusMinorStartingUnitCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::EraCollection & rows, const GameCore::Definition::BonusMinorStartingUnitCollection & targets) {
    EraBonusMinorStartingUnitCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21f7eb0
void ResolveReferences_EraCivicCollectionReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::EraCollection & rows, const GameCore::Definition::CivicCollection & targets) {
    EraCivicCollectionReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21f7ec0
void ResolveReferences_EraMajorStartingUnitCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::EraCollection & rows, const GameCore::Definition::MajorStartingUnitCollection & targets) {
    EraMajorStartingUnitCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21f7ed0
void ResolveReferences_EraStartingBuildingCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::EraCollection & rows, const GameCore::Definition::StartingBuildingCollection & targets) {
    EraStartingBuildingCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21f7ee0
void ResolveReferences_EraStartingCivicBoostedCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::EraCollection & rows, const GameCore::Definition::StartingBoostedCivicCollection & targets) {
    EraStartingCivicBoostedCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21f7ef0
void ResolveReferences_EraStartingCivicCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::EraCollection & rows, const GameCore::Definition::StartingCivicCollection & targets) {
    EraStartingCivicCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21f7f00
void ResolveReferences_EraStartingEraCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::EraCollection & rows, const GameCore::Definition::StartEraCollection & targets) {
    EraStartingEraCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21f7f10
void ResolveReferences_EraStartingGovernmentCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::EraCollection & rows, const GameCore::Definition::StartingGovernmentCollection & targets) {
    EraStartingGovernmentCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21f7f20
void ResolveReferences_EraStartingTechnologyBoostedCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::EraCollection & rows, const GameCore::Definition::StartingBoostedTechnologyCollection & targets) {
    EraStartingTechnologyBoostedCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21f7f30
void ResolveReferences_EraTechCollectionReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::EraCollection & rows, const GameCore::Definition::TechnologyCollection & targets) {
    EraTechCollectionReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

} // namespace GameCore::Definition

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.parts/Era.auto.inl"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f7b30
void Era::SetEraType(const char * eraType) {
    if (eraType) {
        m_EraType = eraType;
        m_EraTypeHash = GameCore::Utilities::MakeHash(eraType);
    } else {
        m_EraType.Empty();
        m_EraTypeHash = 0;
    }
}

// Linux XP2 RVA 0x21f7b70
void Era::SetName(const char * name) {
    if (name) m_Name = name;
    else m_Name.Empty();
}

// Linux XP2 RVA 0x21f7e80
const char * EraCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Eras";
}

// Linux XP2 RVA 0x21f7e90
const char * EraCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, ChronologyIndex, Description, EmbarkedUnitStrength, EraCivicBackgroundTexture, "
           "EraCivicBackgroundTextureOffsetX, EraTechBackgroundTexture, EraTechBackgroundTextureOffsetX, "
           "EraType, GreatPersonBaseCost, Name, TechTreeLayoutMethod, WarmongerLevelDescription, WarmongerPoints"
           " FROM Eras ORDER BY rowid";
}

} // namespace GameCore::Definition
