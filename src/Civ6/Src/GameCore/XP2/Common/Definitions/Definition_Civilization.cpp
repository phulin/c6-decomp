#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civilization.parts/CivilizationHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "Civ6/Src/GameCore/Shared/Optional.inl"
#include <utility>
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civilization.parts/CivilizationAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civilization.parts/Civilization.inl"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civilization.parts/CivilizationTraits.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civilization.parts/Civilization.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civilization.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_CivilizationCitizenName.h"
#include "Reconstruction/src/GameCore/Definition/CivilizationCitizenNames.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_CityName.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Religion.parts/Religion.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Religion.parts/Religion.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_StartBiasFeature.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_StartBiasResource.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_StartBiasRiver.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_StartBiasTerrain.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Trait.h"
#include "Reconstruction/inc/Libraries.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Reconstruction/inc/GameCore/Definition/Functions.hpp"
#include "Reconstruction/src/Database/IDatabaseConnection1.hpp"

namespace GameCore::Definition {

class CivilizationCitizenNameCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::CivilizationCitizenNameCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::CivilizationCitizenName> > {
public:
    // XP2 declaration 0x22896d0
    static const char * GetPropertySql();
    // XP2 declaration 0x2289790
    static void AssignProperty(GameCore::Definition::Civilization * civilization, GameCore::Definition::CivilizationCitizenNameReferenceCollection && citizenNameCollection);
};

inline const char * CivilizationCitizenNameCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from CivilizationCitizenNames as T1 "
           "inner join Civilizations as T2 on T2.CivilizationType = T1.CivilizationType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}

inline void CivilizationCitizenNameCollectionPropertyBuilder::AssignProperty(Civilization * civilization, CivilizationCitizenNameReferenceCollection && citizenNameCollection) {
    civilization->SetCitizenNameCollection(std::move(citizenNameCollection));
}

class CivilizationCityNameCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::CivilizationCityNameCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::CityName> > {
public:
    // XP2 declaration 0x2289a80
    static const char * GetPropertySql();
    // XP2 declaration 0x2289b10
    static void AssignProperty(GameCore::Definition::Civilization * civilization, GameCore::Definition::CityNameReferenceCollection && cityNameCollection);
};

inline const char * CivilizationCityNameCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from CityNames as T1 "
           "inner join Civilizations as T2 on T2.CivilizationType = T1.CivilizationType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}

inline void CivilizationCityNameCollectionPropertyBuilder::AssignProperty(Civilization * civilization, CityNameReferenceCollection && cityNameCollection) {
    civilization->SetCityNameCollection(std::move(cityNameCollection));
}

class CivilizationReligionCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::CivilizationReligionCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Religion> > {
public:
    // XP2 declaration 0x2289e00
    static const char * GetPropertySql();
    // XP2 declaration 0x2289e90
    static void AssignProperty(GameCore::Definition::Civilization * civilization, GameCore::Definition::ReligionReferenceCollection && religionCollection);
};

inline const char * CivilizationReligionCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Religions as T1 "
           "inner join FavoredReligions as T2 on T2.ReligionType = T1.ReligionType "
           "inner join Civilizations as T3 on T3.CivilizationType = T2.CivilizationType "
           "where T3.rowid = ? ORDER BY T1.rowid ASC";
}

inline void CivilizationReligionCollectionPropertyBuilder::AssignProperty(Civilization * civilization, ReligionReferenceCollection && religionCollection) {
    civilization->SetReligionCollection(std::move(religionCollection));
}

class CivilizationStartBiasFeatureCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::CivilizationStartBiasFeatureCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartBiasFeature> > {
public:
    // XP2 declaration 0x228a180
    static const char * GetPropertySql();
    // XP2 declaration 0x228a210
    static void AssignProperty(GameCore::Definition::Civilization * civilization, GameCore::Definition::StartBiasFeatureReferenceCollection && startBiasFeatureCollection);
};

inline const char * CivilizationStartBiasFeatureCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from StartBiasFeatures as T1 "
           "inner join Civilizations as T2 on T2.CivilizationType = T1.CivilizationType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}

inline void CivilizationStartBiasFeatureCollectionPropertyBuilder::AssignProperty(Civilization * civilization, StartBiasFeatureReferenceCollection && startBiasFeatureCollection) {
    civilization->SetStartBiasFeatureCollection(std::move(startBiasFeatureCollection));
}

class CivilizationStartBiasResourceCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::CivilizationStartBiasResourceCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartBiasResource> > {
public:
    // XP2 declaration 0x228a500
    static const char * GetPropertySql();
    // XP2 declaration 0x228a590
    static void AssignProperty(GameCore::Definition::Civilization * civilization, GameCore::Definition::StartBiasResourceReferenceCollection && startBiasResourceCollection);
};

inline const char * CivilizationStartBiasResourceCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from StartBiasResources as T1 "
           "inner join Civilizations as T2 on T2.CivilizationType = T1.CivilizationType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}

inline void CivilizationStartBiasResourceCollectionPropertyBuilder::AssignProperty(Civilization * civilization, StartBiasResourceReferenceCollection && startBiasResourceCollection) {
    civilization->SetStartBiasResourceCollection(std::move(startBiasResourceCollection));
}

class CivilizationStartBiasRiverCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::CivilizationStartBiasRiverCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartBiasRiver> > {
public:
    // XP2 declaration 0x228a880
    static const char * GetPropertySql();
    // XP2 declaration 0x228a910
    static void AssignProperty(GameCore::Definition::Civilization * civilization, GameCore::Definition::StartBiasRiverReferenceCollection && startBiasRiverCollection);
};

inline const char * CivilizationStartBiasRiverCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from StartBiasRivers as T1 "
           "inner join Civilizations as T2 on T2.CivilizationType = T1.CivilizationType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}

inline void CivilizationStartBiasRiverCollectionPropertyBuilder::AssignProperty(Civilization * civilization, StartBiasRiverReferenceCollection && startBiasRiverCollection) {
    civilization->SetStartBiasRiverCollection(std::move(startBiasRiverCollection));
}

class CivilizationStartBiasTerrainCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::CivilizationStartBiasTerrainCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartBiasTerrain> > {
public:
    // XP2 declaration 0x228ac00
    static const char * GetPropertySql();
    // XP2 declaration 0x228ac90
    static void AssignProperty(GameCore::Definition::Civilization * civilization, GameCore::Definition::StartBiasTerrainReferenceCollection && startBiasTerrainCollection);
};

inline const char * CivilizationStartBiasTerrainCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from StartBiasTerrains as T1 "
           "inner join Civilizations as T2 on T2.CivilizationType = T1.CivilizationType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}

inline void CivilizationStartBiasTerrainCollectionPropertyBuilder::AssignProperty(Civilization * civilization, StartBiasTerrainReferenceCollection && startBiasTerrainCollection) {
    civilization->SetStartBiasTerrainCollection(std::move(startBiasTerrainCollection));
}

class CivilizationTraitCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::CivilizationTraitCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Trait> > {
public:
    // XP2 declaration 0x228af80
    static const char * GetPropertySql();
    // XP2 declaration 0x228af90
    static void AssignProperty(GameCore::Definition::Civilization * civilization, GameCore::Definition::TraitReferenceCollection && traitCollection);
};

inline const char * CivilizationTraitCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Traits as T1 "
           "inner join CivilizationTraits as T2 on T2.TraitType = T1.TraitType "
           "inner join Civilizations as T3 on T3.CivilizationType = T2.CivilizationType "
           "where T3.rowid = ? ORDER BY T1.rowid ASC";
}

inline void CivilizationTraitCollectionPropertyBuilder::AssignProperty(Civilization * civilization, TraitReferenceCollection && traitCollection) {
    civilization->SetTraitCollection(std::move(traitCollection));
}

// Linux XP2 RVA 0x21ef990
void Civilization::SetDescription(const char * description) {
    if (description) m_Description = description;
    else m_Description.Clear();
}

// Linux XP2 RVA 0x21ef9f0
void Civilization::SetEthnicity(const char * ethnicity) {
    if (ethnicity) m_Ethnicity = ethnicity;
    else m_Ethnicity.Clear();
}

// Linux XP2 RVA 0x2279d90
// Linux XP2 RVA 0x2279e40

// Linux XP2 RVA 0x21efa90
GameCore::Definition::Civilization * CivilizationCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2229950
    auto* row = new Civilization();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetAdjective(query->GetText(1));
    row->SetCivilizationType(query->GetText(2));
    if (query->ColumnType(3) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetDescription(nullptr);
    } else {
        row->SetDescription(query->GetText(3));
    }
    if (query->ColumnType(4) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetEthnicity(nullptr);
    } else {
        row->SetEthnicity(query->GetText(4));
    }
    row->SetName(query->GetText(5));
    row->SetRandomCityNameDepth(query->GetInt(6));
    row->SetStartingCivilizationLevelType(query->GetText(7));
    return row;
}

// Linux XP2 RVA 0x21efc10
void ResolveReferences_CivilizationCitizenNameCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::CivilizationCollection & rows, const GameCore::Definition::CivilizationCitizenNameCollection & targets) {
    CivilizationCitizenNameCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21efc20
void ResolveReferences_CivilizationCityNameCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::CivilizationCollection & rows, const GameCore::Definition::CityNameCollection & targets) {
    CivilizationCityNameCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21efc30
void ResolveReferences_CivilizationReligionCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::CivilizationCollection & rows, const GameCore::Definition::ReligionCollection & targets) {
    CivilizationReligionCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21efc40
void ResolveReferences_CivilizationStartBiasFeatureCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::CivilizationCollection & rows, const GameCore::Definition::StartBiasFeatureCollection & targets) {
    CivilizationStartBiasFeatureCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21efc50
void ResolveReferences_CivilizationStartBiasResourceCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::CivilizationCollection & rows, const GameCore::Definition::StartBiasResourceCollection & targets) {
    CivilizationStartBiasResourceCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21efc60
void ResolveReferences_CivilizationStartBiasRiverCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::CivilizationCollection & rows, const GameCore::Definition::StartBiasRiverCollection & targets) {
    CivilizationStartBiasRiverCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21efc70
void ResolveReferences_CivilizationStartBiasTerrainCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::CivilizationCollection & rows, const GameCore::Definition::StartBiasTerrainCollection & targets) {
    CivilizationStartBiasTerrainCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21efc80
void ResolveReferences_CivilizationTraitCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::CivilizationCollection & rows, const GameCore::Definition::TraitCollection & targets) {
    CivilizationTraitCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21ef930
void Civilization::SetAdjective(const char * adjective) {
    if (adjective) {
        m_Adjective = adjective;
    } else {
        m_Adjective.Empty();
    }
}

// Linux XP2 RVA 0x21ef950
void Civilization::SetCivilizationType(const char * civilizationType) {
    if (civilizationType) {
        m_CivilizationType = civilizationType;
        m_CivilizationTypeHash = GameCore::Utilities::MakeHash(civilizationType);
    } else {
        m_CivilizationType.Empty();
        m_CivilizationTypeHash = 0;
    }
}

// Linux XP2 RVA 0x21efa50
void Civilization::SetName(const char * name) {
    if (name) {
        m_Name = name;
    } else {
        m_Name.Empty();
    }
}

// Linux XP2 RVA 0x21efa70
void Civilization::SetStartingCivilizationLevelType(const char * startingCivilizationLevelType) {
    if (startingCivilizationLevelType) {
        m_StartingCivilizationLevelType = startingCivilizationLevelType;
    } else {
        m_StartingCivilizationLevelType.Empty();
    }
}

// Linux XP2 RVA 0x21efbf0
const char * CivilizationCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Civilizations";
}

// Linux XP2 RVA 0x21efc00
const char * CivilizationCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, Adjective, CivilizationType, Description, Ethnicity, Name, RandomCityNameDepth, "
           "StartingCivilizationLevelType FROM Civilizations ORDER BY rowid";
}

} // namespace GameCore::Definition
