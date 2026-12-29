#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project_BuildingCost.parts/ProjectBuildingCost.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project_BuildingCost.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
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

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project_BuildingCost.parts/Project_BuildingCost.auto.inl"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2206840
void Project_BuildingCost::SetConsumedBuildingType(const char * consumedBuildingType) {
    if (consumedBuildingType) {
        m_ConsumedBuildingType = consumedBuildingType;
        m_ConsumedBuildingTypeHash = GameCore::Utilities::MakeHash(consumedBuildingType);
    } else {
        m_ConsumedBuildingType.Empty();
        m_ConsumedBuildingTypeHash = 0;
    }
}

// Linux XP2 RVA 0x2206880
void Project_BuildingCost::SetProjectType(const char * projectType) {
    if (projectType) {
        m_ProjectType = projectType;
        m_ProjectTypeHash = GameCore::Utilities::MakeHash(projectType);
    } else {
        m_ProjectType.Empty();
        m_ProjectTypeHash = 0;
    }
}

// Linux XP2 RVA 0x2206960
const char * Project_BuildingCostCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Project_BuildingCosts";
}

// Linux XP2 RVA 0x2206970
const char * Project_BuildingCostCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, ConsumedBuildingType, ProjectType FROM Project_BuildingCosts ORDER BY rowid";
}

} // namespace GameCore::Definition
