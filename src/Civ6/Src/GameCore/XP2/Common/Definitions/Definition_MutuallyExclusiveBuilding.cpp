#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_MutuallyExclusiveBuilding.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Reconstruction/inc/Libraries.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Reconstruction/inc/GameCore/Definition/Functions.hpp"
#include "Reconstruction/src/Database/IDatabaseConnection1.hpp"

namespace GameCore::Definition {

class MutuallyExclusiveBuildingBuildingReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::MutuallyExclusiveBuildingBuildingReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2299df0
    static const char * GetPropertySql();
    // XP2 declaration 0x2299e20
    static void AssignProperty(GameCore::Definition::MutuallyExclusiveBuilding * mutuallyExclusiveBuilding, const GameCore::Definition::Building * buildingReference);
};

inline const char * MutuallyExclusiveBuildingBuildingReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Buildings as T1 "
           "inner join MutuallyExclusiveBuildings as T2 on T2.Building = T1.BuildingType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void MutuallyExclusiveBuildingBuildingReferencePropertyBuilder::AssignProperty(GameCore::Definition::MutuallyExclusiveBuilding * row, const GameCore::Definition::Building * value) {
    row->SetBuildingReference(value);
}

class MutuallyExclusiveBuildingMutuallyExclusiveBuildingReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::MutuallyExclusiveBuildingMutuallyExclusiveBuildingReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2299e40
    static const char * GetPropertySql();
    // XP2 declaration 0x2299e50
    static void AssignProperty(GameCore::Definition::MutuallyExclusiveBuilding * mutuallyExclusiveBuilding, const GameCore::Definition::Building * mutuallyExclusiveBuildingReference);
};

inline const char * MutuallyExclusiveBuildingMutuallyExclusiveBuildingReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Buildings as T1 "
           "inner join MutuallyExclusiveBuildings as T2 on T2.MutuallyExclusiveBuilding = T1.BuildingType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void MutuallyExclusiveBuildingMutuallyExclusiveBuildingReferencePropertyBuilder::AssignProperty(GameCore::Definition::MutuallyExclusiveBuilding * row, const GameCore::Definition::Building * value) {
    row->SetMutuallyExclusiveBuildingReference(value);
}

// Linux XP2 RVA 0x2203540
GameCore::Definition::MutuallyExclusiveBuilding * MutuallyExclusiveBuildingCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x223f4f0
    auto* row = new MutuallyExclusiveBuilding();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetBuilding(query->GetText(1));
    row->SetMutuallyExclusiveBuilding(query->GetText(2));
    return row;
}

// Linux XP2 RVA 0x2203600
void ResolveReferences_MutuallyExclusiveBuildingBuildingReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::MutuallyExclusiveBuildingCollection & rows, const GameCore::Definition::BuildingCollection & targets) {
    MutuallyExclusiveBuildingBuildingReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2203610
void ResolveReferences_MutuallyExclusiveBuildingMutuallyExclusiveBuildingReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::MutuallyExclusiveBuildingCollection & rows, const GameCore::Definition::BuildingCollection & targets) {
    MutuallyExclusiveBuildingMutuallyExclusiveBuildingReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

} // namespace GameCore::Definition

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_MutuallyExclusiveBuilding.parts/MutuallyExclusiveBuilding.auto.inl"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2203500
void MutuallyExclusiveBuilding::SetBuilding(const char * building) {
    if (building) {
        m_Building = building;
    } else {
        m_Building.Empty();
    }
}

// Linux XP2 RVA 0x2203520
void MutuallyExclusiveBuilding::SetMutuallyExclusiveBuilding(const char * mutuallyExclusiveBuilding) {
    if (mutuallyExclusiveBuilding) {
        m_MutuallyExclusiveBuilding = mutuallyExclusiveBuilding;
    } else {
        m_MutuallyExclusiveBuilding.Empty();
    }
}

// Linux XP2 RVA 0x22035e0
const char * MutuallyExclusiveBuildingCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from MutuallyExclusiveBuildings";
}

// Linux XP2 RVA 0x22035f0
const char * MutuallyExclusiveBuildingCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, Building, MutuallyExclusiveBuilding FROM MutuallyExclusiveBuildings ORDER BY rowid";
}

} // namespace GameCore::Definition
