#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/ImprovementBuild.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/ImprovementDefense.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "Civ6/Src/GameCore/Shared/Optional.inl"
#include <utility>
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/Improvement.inl"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Trait.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_Adjacency.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_BonusYieldChange.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_InvalidAdjacentFeature.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_InvalidAdjacentFeature.parts/Improvement_InvalidAdjacentFeature.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_Tourism.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_ValidAdjacentResource.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_ValidAdjacentResource.parts/Improvement_ValidAdjacentResource.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_ValidAdjacentTerrain.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_ValidAdjacentTerrain.parts/Improvement_ValidAdjacentTerrain.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_ValidBuildUnit.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_ValidResource.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Terrain.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_YieldChange.h"
#include "Reconstruction/inc/Libraries.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
#include "Reconstruction/inc/GameCore/Definition/Functions.hpp"
#include "Reconstruction/src/Database/IDatabaseConnection1.hpp"

namespace GameCore::Definition {

class ImprovementAdjacencyYieldChangesPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::ImprovementAdjacencyYieldChangesPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_Adjacency> > {
public:
    // XP2 declaration 0x2296c70
    static const char * GetPropertySql();
    // XP2 declaration 0x2296d20
    static void AssignProperty(GameCore::Definition::Improvement * improvement, GameCore::Definition::Improvement_AdjacencyReferenceCollection && adjacencyYieldChanges);
};

inline const char * ImprovementAdjacencyYieldChangesPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Improvement_Adjacencies as T1 "
           "inner join Improvements as T2 on T2.ImprovementType = T1.ImprovementType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}

inline void ImprovementAdjacencyYieldChangesPropertyBuilder::AssignProperty(Improvement * improvement, Improvement_AdjacencyReferenceCollection && adjacencyYieldChanges) {
    improvement->SetAdjacencyYieldChanges(std::move(adjacencyYieldChanges));
}

class ImprovementBonusYieldChangesPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::ImprovementBonusYieldChangesPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_BonusYieldChange> > {
public:
    // XP2 declaration 0x2297010
    static const char * GetPropertySql();
    // XP2 declaration 0x22970a0
    static void AssignProperty(GameCore::Definition::Improvement * improvement, GameCore::Definition::Improvement_BonusYieldChangeReferenceCollection && bonusYieldChanges);
};

inline const char * ImprovementBonusYieldChangesPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Improvement_BonusYieldChanges as T1 "
           "inner join Improvements as T2 on T2.ImprovementType = T1.ImprovementType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}

inline void ImprovementBonusYieldChangesPropertyBuilder::AssignProperty(Improvement * improvement, Improvement_BonusYieldChangeReferenceCollection && bonusYieldChanges) {
    improvement->SetBonusYieldChanges(std::move(bonusYieldChanges));
}

class ImprovementInvalidAdjacentFeaturePropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::ImprovementInvalidAdjacentFeaturePropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_InvalidAdjacentFeature> > {
public:
    // XP2 declaration 0x2297390
    static const char * GetPropertySql();
    // XP2 declaration 0x2297420
    static void AssignProperty(GameCore::Definition::Improvement * improvement, GameCore::Definition::Improvement_InvalidAdjacentFeatureReferenceCollection && invalidAdjacentFeature);
};

inline const char * ImprovementInvalidAdjacentFeaturePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Improvement_InvalidAdjacentFeatures as T1 "
           "inner join Improvements as T2 on T2.ImprovementType = T1.ImprovementType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}

inline void ImprovementInvalidAdjacentFeaturePropertyBuilder::AssignProperty(Improvement * improvement, Improvement_InvalidAdjacentFeatureReferenceCollection && invalidAdjacentFeature) {
    improvement->SetInvalidAdjacentFeature(std::move(invalidAdjacentFeature));
}

class ImprovementPrereqCivicReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::ImprovementPrereqCivicReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2297710
    static const char * GetPropertySql();
    // XP2 declaration 0x2297720
    static void AssignProperty(GameCore::Definition::Improvement * improvement, const GameCore::Definition::Civic * prereqCivicReference);
};

inline const char * ImprovementPrereqCivicReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Civics as T1 "
           "inner join Improvements as T2 on T2.PrereqCivic = T1.CivicType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void ImprovementPrereqCivicReferencePropertyBuilder::AssignProperty(GameCore::Definition::Improvement * row, const GameCore::Definition::Civic * value) {
    row->SetPrereqCivicReference(value);
}

class ImprovementPrereqTechReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::ImprovementPrereqTechReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2297740
    static const char * GetPropertySql();
    // XP2 declaration 0x2297750
    static void AssignProperty(GameCore::Definition::Improvement * improvement, const GameCore::Definition::Technology * prereqTechReference);
};

inline const char * ImprovementPrereqTechReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Technologies as T1 "
           "inner join Improvements as T2 on T2.PrereqTech = T1.TechnologyType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void ImprovementPrereqTechReferencePropertyBuilder::AssignProperty(GameCore::Definition::Improvement * row, const GameCore::Definition::Technology * value) {
    row->SetPrereqTechReference(value);
}

class ImprovementTourismCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::ImprovementTourismCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_Tourism> > {
public:
    // XP2 declaration 0x2297770
    static const char * GetPropertySql();
    // XP2 declaration 0x2297780
    static void AssignProperty(GameCore::Definition::Improvement * improvement, GameCore::Definition::Improvement_TourismReferenceCollection && tourismCollection);
};

inline const char * ImprovementTourismCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Improvement_Tourism as T1 "
           "inner join Improvements as T2 on T2.ImprovementType = T1.ImprovementType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}

inline void ImprovementTourismCollectionPropertyBuilder::AssignProperty(Improvement * improvement, Improvement_TourismReferenceCollection && tourismCollection) {
    improvement->SetTourismCollection(std::move(tourismCollection));
}

class ImprovementTraitReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::ImprovementTraitReferencePropertyBuilder> {
public:
    // XP2 declaration 0x22977a0
    static const char * GetPropertySql();
    // XP2 declaration 0x22977b0
    static void AssignProperty(GameCore::Definition::Improvement * improvement, const GameCore::Definition::Trait * traitReference);
};

inline const char * ImprovementTraitReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Traits as T1 "
           "inner join Improvements as T2 on T2.TraitType = T1.TraitType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void ImprovementTraitReferencePropertyBuilder::AssignProperty(GameCore::Definition::Improvement * row, const GameCore::Definition::Trait * value) {
    row->SetTraitReference(value);
}

class ImprovementValidAdjacentResourcesPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::ImprovementValidAdjacentResourcesPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_ValidAdjacentResource> > {
public:
    // XP2 declaration 0x22977d0
    static const char * GetPropertySql();
    // XP2 declaration 0x2297860
    static void AssignProperty(GameCore::Definition::Improvement * improvement, GameCore::Definition::Improvement_ValidAdjacentResourceReferenceCollection && validAdjacentResources);
};

inline const char * ImprovementValidAdjacentResourcesPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Improvement_ValidAdjacentResources as T1 "
           "inner join Improvements as T2 on T2.ImprovementType = T1.ImprovementType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}

inline void ImprovementValidAdjacentResourcesPropertyBuilder::AssignProperty(Improvement * improvement, Improvement_ValidAdjacentResourceReferenceCollection && validAdjacentResources) {
    improvement->SetValidAdjacentResources(std::move(validAdjacentResources));
}

class ImprovementValidAdjacentTerrainsPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::ImprovementValidAdjacentTerrainsPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_ValidAdjacentTerrain> > {
public:
    // XP2 declaration 0x2297b50
    static const char * GetPropertySql();
    // XP2 declaration 0x2297be0
    static void AssignProperty(GameCore::Definition::Improvement * improvement, GameCore::Definition::Improvement_ValidAdjacentTerrainReferenceCollection && validAdjacentTerrains);
};

inline const char * ImprovementValidAdjacentTerrainsPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Improvement_ValidAdjacentTerrains as T1 "
           "inner join Improvements as T2 on T2.ImprovementType = T1.ImprovementType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}

inline void ImprovementValidAdjacentTerrainsPropertyBuilder::AssignProperty(Improvement * improvement, Improvement_ValidAdjacentTerrainReferenceCollection && validAdjacentTerrains) {
    improvement->SetValidAdjacentTerrains(std::move(validAdjacentTerrains));
}

class ImprovementValidBuildUnitsPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::ImprovementValidBuildUnitsPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_ValidBuildUnit> > {
public:
    // XP2 declaration 0x2297ed0
    static const char * GetPropertySql();
    // XP2 declaration 0x2297f60
    static void AssignProperty(GameCore::Definition::Improvement * improvement, GameCore::Definition::Improvement_ValidBuildUnitReferenceCollection && validBuildUnits);
};

inline const char * ImprovementValidBuildUnitsPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Improvement_ValidBuildUnits as T1 "
           "inner join Improvements as T2 on T2.ImprovementType = T1.ImprovementType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}

inline void ImprovementValidBuildUnitsPropertyBuilder::AssignProperty(Improvement * improvement, Improvement_ValidBuildUnitReferenceCollection && validBuildUnits) {
    improvement->SetValidBuildUnits(std::move(validBuildUnits));
}

class ImprovementValidFeaturesPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::ImprovementValidFeaturesPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Feature> > {
public:
    // XP2 declaration 0x2298250
    static const char * GetPropertySql();
    // XP2 declaration 0x2298260
    static void AssignProperty(GameCore::Definition::Improvement * improvement, GameCore::Definition::FeatureReferenceCollection && validFeatures);
};

inline const char * ImprovementValidFeaturesPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Features as T1 "
           "inner join Improvement_ValidFeatures as T2 on T2.FeatureType = T1.FeatureType "
           "inner join Improvements as T3 on T3.ImprovementType = T2.ImprovementType "
           "where T3.rowid = ? ORDER BY T1.rowid ASC";
}

inline void ImprovementValidFeaturesPropertyBuilder::AssignProperty(Improvement * improvement, FeatureReferenceCollection && validFeatures) {
    improvement->SetValidFeatures(std::move(validFeatures));
}

class ImprovementValidResourcesPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::ImprovementValidResourcesPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_ValidResource> > {
public:
    // XP2 declaration 0x2298280
    static const char * GetPropertySql();
    // XP2 declaration 0x2298310
    static void AssignProperty(GameCore::Definition::Improvement * improvement, GameCore::Definition::Improvement_ValidResourceReferenceCollection && validResources);
};

inline const char * ImprovementValidResourcesPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Improvement_ValidResources as T1 "
           "inner join Improvements as T2 on T2.ImprovementType = T1.ImprovementType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}

inline void ImprovementValidResourcesPropertyBuilder::AssignProperty(Improvement * improvement, Improvement_ValidResourceReferenceCollection && validResources) {
    improvement->SetValidResources(std::move(validResources));
}

class ImprovementValidTerrainsPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::ImprovementValidTerrainsPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Terrain> > {
public:
    // XP2 declaration 0x2298600
    static const char * GetPropertySql();
    // XP2 declaration 0x2298610
    static void AssignProperty(GameCore::Definition::Improvement * improvement, GameCore::Definition::TerrainReferenceCollection && validTerrains);
};

inline const char * ImprovementValidTerrainsPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Terrains as T1 "
           "inner join Improvement_ValidTerrains as T2 on T2.TerrainType = T1.TerrainType "
           "inner join Improvements as T3 on T3.ImprovementType = T2.ImprovementType "
           "where T3.rowid = ? ORDER BY T1.rowid ASC";
}

inline void ImprovementValidTerrainsPropertyBuilder::AssignProperty(Improvement * improvement, TerrainReferenceCollection && validTerrains) {
    improvement->SetValidTerrains(std::move(validTerrains));
}

class ImprovementYieldChangesPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::ImprovementYieldChangesPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_YieldChange> > {
public:
    // XP2 declaration 0x2298630
    static const char * GetPropertySql();
    // XP2 declaration 0x22986c0
    static void AssignProperty(GameCore::Definition::Improvement * improvement, GameCore::Definition::Improvement_YieldChangeReferenceCollection && yieldChanges);
};

inline const char * ImprovementYieldChangesPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Improvement_YieldChanges as T1 "
           "inner join Improvements as T2 on T2.ImprovementType = T1.ImprovementType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}

inline void ImprovementYieldChangesPropertyBuilder::AssignProperty(Improvement * improvement, Improvement_YieldChangeReferenceCollection && yieldChanges) {
    improvement->SetYieldChanges(std::move(yieldChanges));
}

class ImprovementYieldFromAppealReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::ImprovementYieldFromAppealReferencePropertyBuilder> {
public:
    // XP2 declaration 0x22989b0
    static const char * GetPropertySql();
    // XP2 declaration 0x22989c0
    static void AssignProperty(GameCore::Definition::Improvement * improvement, const GameCore::Definition::Yield * yieldFromAppealReference);
};

inline const char * ImprovementYieldFromAppealReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Yields as T1 "
           "inner join Improvements as T2 on T2.YieldFromAppeal = T1.YieldType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void ImprovementYieldFromAppealReferencePropertyBuilder::AssignProperty(GameCore::Definition::Improvement * row, const GameCore::Definition::Yield * value) {
    row->SetYieldFromAppealReference(value);
}

// Linux XP2 RVA 0x21ff060
void Improvement::SetDescription(const char * description) {
    if (description) m_Description = description;
    else m_Description.Clear();
}

// Linux XP2 RVA 0x21ff130
void Improvement::SetImprovementOnRemove(const char * improvementOnRemove) {
    if (improvementOnRemove) {
        m_ImprovementOnRemove = improvementOnRemove;
        m_ImprovementOnRemoveHash = GameCore::Utilities::MakeHash(improvementOnRemove);
    } else {
        m_ImprovementOnRemove.Clear();
        m_ImprovementOnRemoveHash = 0;
    }
}

// Linux XP2 RVA 0x21ff210
void Improvement::SetPlunderType(const char * plunderType) {
    if (plunderType) {
        m_PlunderType = plunderType;
        m_PlunderTypeHash = GameCore::Utilities::MakeHash(plunderType);
    } else {
        m_PlunderType.Empty();
        m_PlunderTypeHash = 0;
    }
}

// Linux XP2 RVA 0x21ff250
void Improvement::SetPrereqCivic(const char * prereqCivic) {
    if (prereqCivic) m_PrereqCivic = prereqCivic;
    else m_PrereqCivic.Clear();
}

// Linux XP2 RVA 0x21ff2c0
void Improvement::SetPrereqTech(const char * prereqTech) {
    if (prereqTech) m_PrereqTech = prereqTech;
    else m_PrereqTech.Clear();
}

// Linux XP2 RVA 0x21ff330
void Improvement::SetTraitType(const char * traitType) {
    if (traitType) m_TraitType = traitType;
    else m_TraitType.Clear();
}

// Linux XP2 RVA 0x21ff3a0
void Improvement::SetYieldFromAppeal(const char * yieldFromAppeal) {
    if (yieldFromAppeal) {
        m_YieldFromAppeal = yieldFromAppeal;
        m_YieldFromAppealHash = GameCore::Utilities::MakeHash(yieldFromAppeal);
    } else {
        m_YieldFromAppeal.Clear();
        m_YieldFromAppealHash = 0;
    }
}

// Linux XP2 RVA 0x227d350
// Linux XP2 RVA 0x227d480

void Improvement::SetImprovementType(const char * improvementType) {
    if (improvementType) {
        m_ImprovementType = improvementType;
        m_ImprovementTypeHash = GameCore::Utilities::MakeHash(improvementType);
    } else {
        m_ImprovementType.Empty();
        m_ImprovementTypeHash = 0;
    }
}

// Linux XP2 RVA 0x21ff420
Improvement * ImprovementCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x223a0a0
    auto* row = new Improvement();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetIsAdjacentSeaResource(query->GetBool(1));
    row->SetIsAdjacentToLand(query->GetBool(2));
    row->SetAirSlots(query->GetInt(3));
    row->SetAppeal(query->GetInt(4));
    row->SetIsBarbarianCamp(query->GetBool(5));
    row->SetIsBuildable(query->GetBool(6));
    row->SetIsBuildInLine(query->GetBool(7));
    row->SetIsBuildOnFrontier(query->GetBool(8));
    row->SetIsCanBuildOutsideTerritory(query->GetBool(9));
    row->SetIsCapturable(query->GetBool(10));
    row->SetIsCoast(query->GetBool(11));
    row->SetDefenseModifier(query->GetInt(12));
    if (query->ColumnType(13) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetDescription(nullptr);
    } else {
        row->SetDescription(query->GetText(13));
    }
    row->SetDispersalGold(query->GetInt(14));
    row->SetDomain(query->GetText(15));
    row->SetIsEnforceTerrain(query->GetBool(16));
    row->SetIsGoody(query->GetBool(17));
    row->SetIsGoodyNotify(query->GetBool(18));
    if (query->ColumnType(19) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetGoodyRange(Optional<int>(nullptr));
    } else {
        row->SetGoodyRange(Optional<int>(query->GetInt(19)));
    }
    row->SetGrantFortification(query->GetInt(20));
    row->SetHousing(query->GetInt(21));
    row->SetIcon(query->GetText(22));
    if (query->ColumnType(23) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetImprovementOnRemove(nullptr);
    } else {
        row->SetImprovementOnRemove(query->GetText(23));
    }
    row->SetImprovementType(query->GetText(24));
    if (query->ColumnType(25) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetMinimumAppeal(Optional<int>(nullptr));
    } else {
        row->SetMinimumAppeal(Optional<int>(query->GetInt(25)));
    }
    row->SetMovementChange(query->GetInt(26));
    row->SetName(query->GetText(27));
    row->SetIsNoAdjacentSpecialtyDistrict(query->GetBool(28));
    row->SetIsOnePerCity(query->GetBool(29));
    row->SetIsOnlyOpenBorders(query->GetBool(30));
    row->SetPlunderAmount(query->GetInt(31));
    row->SetPlunderType(query->GetText(32));
    if (query->ColumnType(33) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetPrereqCivic(nullptr);
    } else {
        row->SetPrereqCivic(query->GetText(33));
    }
    if (query->ColumnType(34) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetPrereqTech(nullptr);
    } else {
        row->SetPrereqTech(query->GetText(34));
    }
    row->SetReligiousUnitHealRate(query->GetInt(35));
    row->SetIsRemovable(query->GetBool(36));
    row->SetIsRemoveOnEntry(query->GetBool(37));
    row->SetIsRequiresAdjacentBonusOrLuxury(query->GetBool(38));
    row->SetIsRequiresAdjacentLuxury(query->GetBool(39));
    row->SetRequiresRiver(query->GetInt(40));
    row->SetIsSameAdjacentValid(query->GetBool(41));
    if (query->ColumnType(42) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetTilesPerGoody(Optional<int>(nullptr));
    } else {
        row->SetTilesPerGoody(Optional<int>(query->GetInt(42)));
    }
    row->SetTilesRequired(query->GetInt(43));
    if (query->ColumnType(44) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetTraitType(nullptr);
    } else {
        row->SetTraitType(query->GetText(44));
    }
    row->SetValidAdjacentTerrainAmount(query->GetInt(45));
    row->SetWeaponSlots(query->GetInt(46));
    row->SetIsWorkable(query->GetBool(47));
    if (query->ColumnType(48) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetYieldFromAppeal(nullptr);
    } else {
        row->SetYieldFromAppeal(query->GetText(48));
    }
    row->SetYieldFromAppealPercent(query->GetInt(49));
    return row;
}

// Linux XP2 RVA 0x21ffb70
void ResolveReferences_ImprovementAdjacencyYieldChanges(::Database::IDatabaseConnection1 * db, GameCore::Definition::ImprovementCollection & rows, const GameCore::Definition::Improvement_AdjacencyCollection & targets) {
    ImprovementAdjacencyYieldChangesPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21ffb80
void ResolveReferences_ImprovementBonusYieldChanges(::Database::IDatabaseConnection1 * db, GameCore::Definition::ImprovementCollection & rows, const GameCore::Definition::Improvement_BonusYieldChangeCollection & targets) {
    ImprovementBonusYieldChangesPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21ffb90
void ResolveReferences_ImprovementInvalidAdjacentFeature(::Database::IDatabaseConnection1 * db, GameCore::Definition::ImprovementCollection & rows, const GameCore::Definition::Improvement_InvalidAdjacentFeatureCollection & targets) {
    ImprovementInvalidAdjacentFeaturePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21ffba0
void ResolveReferences_ImprovementPrereqCivicReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::ImprovementCollection & rows, const GameCore::Definition::CivicCollection & targets) {
    ImprovementPrereqCivicReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21ffbb0
void ResolveReferences_ImprovementPrereqTechReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::ImprovementCollection & rows, const GameCore::Definition::TechnologyCollection & targets) {
    ImprovementPrereqTechReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21ffbc0
void ResolveReferences_ImprovementTourismCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::ImprovementCollection & rows, const GameCore::Definition::Improvement_TourismCollection & targets) {
    ImprovementTourismCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21ffbd0
void ResolveReferences_ImprovementTraitReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::ImprovementCollection & rows, const GameCore::Definition::TraitCollection & targets) {
    ImprovementTraitReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21ffbe0
void ResolveReferences_ImprovementValidAdjacentResources(::Database::IDatabaseConnection1 * db, GameCore::Definition::ImprovementCollection & rows, const GameCore::Definition::Improvement_ValidAdjacentResourceCollection & targets) {
    ImprovementValidAdjacentResourcesPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21ffbf0
void ResolveReferences_ImprovementValidAdjacentTerrains(::Database::IDatabaseConnection1 * db, GameCore::Definition::ImprovementCollection & rows, const GameCore::Definition::Improvement_ValidAdjacentTerrainCollection & targets) {
    ImprovementValidAdjacentTerrainsPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21ffc00
void ResolveReferences_ImprovementValidBuildUnits(::Database::IDatabaseConnection1 * db, GameCore::Definition::ImprovementCollection & rows, const GameCore::Definition::Improvement_ValidBuildUnitCollection & targets) {
    ImprovementValidBuildUnitsPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21ffc10
void ResolveReferences_ImprovementValidFeatures(::Database::IDatabaseConnection1 * db, GameCore::Definition::ImprovementCollection & rows, const GameCore::Definition::FeatureCollection & targets) {
    ImprovementValidFeaturesPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21ffc20
void ResolveReferences_ImprovementValidResources(::Database::IDatabaseConnection1 * db, GameCore::Definition::ImprovementCollection & rows, const GameCore::Definition::Improvement_ValidResourceCollection & targets) {
    ImprovementValidResourcesPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21ffc30
void ResolveReferences_ImprovementValidTerrains(::Database::IDatabaseConnection1 * db, GameCore::Definition::ImprovementCollection & rows, const GameCore::Definition::TerrainCollection & targets) {
    ImprovementValidTerrainsPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21ffc40
void ResolveReferences_ImprovementYieldChanges(::Database::IDatabaseConnection1 * db, GameCore::Definition::ImprovementCollection & rows, const GameCore::Definition::Improvement_YieldChangeCollection & targets) {
    ImprovementYieldChangesPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21ffc50
void ResolveReferences_ImprovementYieldFromAppealReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::ImprovementCollection & rows, const GameCore::Definition::YieldCollection & targets) {
    ImprovementYieldFromAppealReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

} // namespace GameCore::Definition

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/Improvement.auto.inl"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21ff0d0
void Improvement::SetDomain(const char * domain) {
    if (domain) {
        m_Domain = domain;
        m_DomainHash = GameCore::Utilities::MakeHash(domain);
    } else {
        m_Domain.Empty();
        m_DomainHash = 0;
    }
}

// Linux XP2 RVA 0x21ff110
void Improvement::SetIcon(const char * icon) {
    if (icon) m_Icon = icon;
    else m_Icon.Empty();
}

// Linux XP2 RVA 0x21ff1f0
void Improvement::SetName(const char * name) {
    if (name) m_Name = name;
    else m_Name.Empty();
}

// Linux XP2 RVA 0x21ffb50
const char * ImprovementCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Improvements";
}

// Linux XP2 RVA 0x21ffb60
const char * ImprovementCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, AdjacentSeaResource, AdjacentToLand, AirSlots, Appeal, BarbarianCamp, Buildable, "
           "BuildInLine, BuildOnFrontier, CanBuildOutsideTerritory, Capturable, Coast, DefenseModifier, "
           "Description, DispersalGold, Domain, EnforceTerrain, Goody, GoodyNotify, GoodyRange, "
           "GrantFortification, Housing, Icon, ImprovementOnRemove, ImprovementType, MinimumAppeal, "
           "MovementChange, Name, NoAdjacentSpecialtyDistrict, OnePerCity, OnlyOpenBorders, PlunderAmount, "
           "PlunderType, PrereqCivic, PrereqTech, ReligiousUnitHealRate, Removable, RemoveOnEntry, "
           "RequiresAdjacentBonusOrLuxury, RequiresAdjacentLuxury, RequiresRiver, SameAdjacentValid, "
           "TilesPerGoody, TilesRequired, TraitType, ValidAdjacentTerrainAmount, WeaponSlots, Workable, "
           "YieldFromAppeal, YieldFromAppealPercent FROM Improvements ORDER BY rowid";
}

} // namespace GameCore::Definition
