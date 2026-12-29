#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building_CitizenYieldChange.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWork_YieldChange.parts/GreatWork_YieldChange.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWork_YieldChange.parts/GreatWork_YieldChange.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include <utility>
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.parts/Yield.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature_YieldChange.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature_YieldChange.parts/Feature_YieldChange.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_BonusYieldChange.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_BonusYieldChange.parts/Improvement_BonusYieldChange.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource_YieldChange.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource_YieldChange.parts/Resource_YieldChange.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Terrain_YieldChange.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Terrain_YieldChange.parts/Terrain_YieldChange.auto.inl"
#include "Reconstruction/inc/Libraries.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
#include "Reconstruction/inc/GameCore/Definition/Functions.hpp"
#include "Reconstruction/src/Database/IDatabaseConnection1.hpp"

namespace GameCore::Definition {

class YieldFeatureChange_RefsPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::YieldFeatureChange_RefsPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Feature_YieldChange> > {
public:
    // XP2 declaration 0x2325810
    static const char * GetPropertySql();
    // XP2 declaration 0x2325820
    static void AssignProperty(GameCore::Definition::Yield * yield, GameCore::Definition::Feature_YieldChangeReferenceCollection && featureChange_Refs);
};

inline const char * YieldFeatureChange_RefsPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Feature_YieldChanges as T1 "
           "inner join Yields as T2 on T2.YieldType = T1.YieldType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}

inline void YieldFeatureChange_RefsPropertyBuilder::AssignProperty(Yield * yield, Feature_YieldChangeReferenceCollection && featureChange_Refs) {
    yield->SetFeatureChange_Refs(std::move(featureChange_Refs));
}

class YieldImprovementChange_RefsPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::YieldImprovementChange_RefsPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_BonusYieldChange> > {
public:
    // XP2 declaration 0x2325840
    static const char * GetPropertySql();
    // XP2 declaration 0x2325850
    static void AssignProperty(GameCore::Definition::Yield * yield, GameCore::Definition::Improvement_BonusYieldChangeReferenceCollection && improvementChange_Refs);
};

inline const char * YieldImprovementChange_RefsPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Improvement_BonusYieldChanges as T1 "
           "inner join Yields as T2 on T2.YieldType = T1.YieldType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}

inline void YieldImprovementChange_RefsPropertyBuilder::AssignProperty(Yield * yield, Improvement_BonusYieldChangeReferenceCollection && improvementChange_Refs) {
    yield->SetImprovementChange_Refs(std::move(improvementChange_Refs));
}

class YieldResourceChange_RefsPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::YieldResourceChange_RefsPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Resource_YieldChange> > {
public:
    // XP2 declaration 0x2325870
    static const char * GetPropertySql();
    // XP2 declaration 0x2325880
    static void AssignProperty(GameCore::Definition::Yield * yield, GameCore::Definition::Resource_YieldChangeReferenceCollection && resourceChange_Refs);
};

inline const char * YieldResourceChange_RefsPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Resource_YieldChanges as T1 "
           "inner join Yields as T2 on T2.YieldType = T1.YieldType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}

inline void YieldResourceChange_RefsPropertyBuilder::AssignProperty(Yield * yield, Resource_YieldChangeReferenceCollection && resourceChange_Refs) {
    yield->SetResourceChange_Refs(std::move(resourceChange_Refs));
}

class YieldTerrainChange_RefsPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::YieldTerrainChange_RefsPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Terrain_YieldChange> > {
public:
    // XP2 declaration 0x23258a0
    static const char * GetPropertySql();
    // XP2 declaration 0x2325930
    static void AssignProperty(GameCore::Definition::Yield * yield, GameCore::Definition::Terrain_YieldChangeReferenceCollection && terrainChange_Refs);
};

inline const char * YieldTerrainChange_RefsPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Terrain_YieldChanges as T1 "
           "inner join Yields as T2 on T2.YieldType = T1.YieldType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}

inline void YieldTerrainChange_RefsPropertyBuilder::AssignProperty(Yield * yield, Terrain_YieldChangeReferenceCollection && terrainChange_Refs) {
    yield->SetTerrainChange_Refs(std::move(terrainChange_Refs));
}

// Linux XP2 RVA 0x2281e60
// Linux XP2 RVA 0x2281ec0

// Linux XP2 RVA 0x221f850
GameCore::Definition::Yield * YieldCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2277a70
    auto* row = new Yield();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetDefaultValue(query->GetFloat(1));
    row->SetIconString(query->GetText(2));
    row->SetName(query->GetText(3));
    row->SetOccupiedCityChange(query->GetFloat(4));
    row->SetYieldType(query->GetText(5));
    return row;
}

// Linux XP2 RVA 0x22120d0
void ResolveReferences_YieldFeatureChange_Refs(::Database::IDatabaseConnection1 * db, GameCore::Definition::YieldCollection & rows, const GameCore::Definition::Feature_YieldChangeCollection & targets) {
    YieldFeatureChange_RefsPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x22120e0
void ResolveReferences_YieldImprovementChange_Refs(::Database::IDatabaseConnection1 * db, GameCore::Definition::YieldCollection & rows, const GameCore::Definition::Improvement_BonusYieldChangeCollection & targets) {
    YieldImprovementChange_RefsPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x22120f0
void ResolveReferences_YieldResourceChange_Refs(::Database::IDatabaseConnection1 * db, GameCore::Definition::YieldCollection & rows, const GameCore::Definition::Resource_YieldChangeCollection & targets) {
    YieldResourceChange_RefsPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2212100
void ResolveReferences_YieldTerrainChange_Refs(::Database::IDatabaseConnection1 * db, GameCore::Definition::YieldCollection & rows, const GameCore::Definition::Terrain_YieldChangeCollection & targets) {
    YieldTerrainChange_RefsPropertyBuilder::ResolveReferences(db, rows, targets);
}

} // namespace GameCore::Definition

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.parts/Yield.auto.inl"

namespace GameCore::Definition {

// Linux XP2 RVA 0x221f7d0
void Yield::SetIconString(const char * iconString) {
    if (iconString) {
        m_IconString = iconString;
    } else {
        m_IconString.Empty();
    }
}

// Linux XP2 RVA 0x221f7f0
void Yield::SetName(const char * name) {
    if (name) {
        m_Name = name;
    } else {
        m_Name.Empty();
    }
}

// Linux XP2 RVA 0x221f810
void Yield::SetYieldType(const char * yieldType) {
    if (yieldType) {
        m_YieldType = yieldType;
        m_YieldTypeHash = GameCore::Utilities::MakeHash(yieldType);
    } else {
        m_YieldType.Empty();
        m_YieldTypeHash = 0;
    }
}

// Linux XP2 RVA 0x221f960
const char * YieldCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Yields";
}

// Linux XP2 RVA 0x221f970
const char * YieldCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, DefaultValue, IconString, Name, OccupiedCityChange, YieldType FROM Yields ORDER BY "
           "rowid";
}

} // namespace GameCore::Definition
