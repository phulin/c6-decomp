#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project_BuildingCost.parts/ProjectBuildingCost.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project_BuildingCost.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/Project_BuildingCost.cpp.h"
#include "au/GameCore/Definition/Project_BuildingCostCollectionBuilder.cpp.h"
#include "au/GameCore/Definition/Project_BuildingCostConsumedBuildingReferencePropertyBuilder.cpp.h"
#include "au/GameCore/Definition/Project_BuildingCostProjectReferencePropertyBuilder.cpp.h"
#include "Reconstruction/inc/Libraries.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Reconstruction/inc/GameCore/Definition/Functions.hpp"
#include "Reconstruction/src/Database/IDatabaseConnection1.hpp"

namespace GameCore::Definition {

class Project_BuildingCostConsumedBuildingReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Project_BuildingCostConsumedBuildingReferencePropertyBuilder> {
public:
    // XP2 declaration 0x229b850
    static const char * GetPropertySql();
    // XP2 declaration 0x229b890
    static void AssignProperty(GameCore::Definition::Project_BuildingCost * project_BuildingCost, const GameCore::Definition::Building * consumedBuildingReference);
};

inline const char * Project_BuildingCostConsumedBuildingReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Buildings as T1 "
           "inner join Project_BuildingCosts as T2 on T2.ConsumedBuildingType = T1.BuildingType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void Project_BuildingCostConsumedBuildingReferencePropertyBuilder::AssignProperty(GameCore::Definition::Project_BuildingCost * row, const GameCore::Definition::Building * value) {
    row->SetConsumedBuildingReference(value);
}

class Project_BuildingCostProjectReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Project_BuildingCostProjectReferencePropertyBuilder> {
public:
    // XP2 declaration 0x229b8b0
    static const char * GetPropertySql();
    // XP2 declaration 0x229b8c0
    static void AssignProperty(GameCore::Definition::Project_BuildingCost * project_BuildingCost, const GameCore::Definition::Project * projectReference);
};

inline const char * Project_BuildingCostProjectReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Projects as T1 "
           "inner join Project_BuildingCosts as T2 on T2.ProjectType = T1.ProjectType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void Project_BuildingCostProjectReferencePropertyBuilder::AssignProperty(GameCore::Definition::Project_BuildingCost * row, const GameCore::Definition::Project * value) {
    row->SetProjectReference(value);
}

// Linux XP2 RVA 0x22068c0
GameCore::Definition::Project_BuildingCost * Project_BuildingCostCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2242fe0
    auto* row = new Project_BuildingCost();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetConsumedBuildingType(query->GetText(1));
    row->SetProjectType(query->GetText(2));
    return row;
}

// Linux XP2 RVA 0x2206980
void ResolveReferences_Project_BuildingCostConsumedBuildingReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Project_BuildingCostCollection & rows, const GameCore::Definition::BuildingCollection & targets) {
    Project_BuildingCostConsumedBuildingReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2206990
void ResolveReferences_Project_BuildingCostProjectReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Project_BuildingCostCollection & rows, const GameCore::Definition::ProjectCollection & targets) {
    Project_BuildingCostProjectReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

} // namespace GameCore::Definition
