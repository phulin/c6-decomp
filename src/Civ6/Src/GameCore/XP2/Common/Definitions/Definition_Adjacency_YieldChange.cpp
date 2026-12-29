#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/Shared/Optional.parts/Optional.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Adjacency_YieldChange.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Terrain.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"
#include "au/GameCore/Definition/Adjacency_YieldChange.cpp.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21e7550
void Adjacency_YieldChange::SetAdjacentDistrict(const char * adjacentDistrict) {
    if (adjacentDistrict) m_AdjacentDistrict = adjacentDistrict;
    else m_AdjacentDistrict.Clear();
}

// Linux XP2 RVA 0x21e75b0
void Adjacency_YieldChange::SetAdjacentFeature(const char * adjacentFeature) {
    if (adjacentFeature) m_AdjacentFeature = adjacentFeature;
    else m_AdjacentFeature.Clear();
}

// Linux XP2 RVA 0x21e7610
void Adjacency_YieldChange::SetAdjacentImprovement(const char * adjacentImprovement) {
    if (adjacentImprovement) m_AdjacentImprovement = adjacentImprovement;
    else m_AdjacentImprovement.Clear();
}

// Linux XP2 RVA 0x21e7690
void Adjacency_YieldChange::SetAdjacentTerrain(const char * adjacentTerrain) {
    if (adjacentTerrain) m_AdjacentTerrain = adjacentTerrain;
    else m_AdjacentTerrain.Clear();
}

// Linux XP2 RVA 0x21e7730
void Adjacency_YieldChange::SetObsoleteCivic(const char * obsoleteCivic) {
    if (obsoleteCivic) m_ObsoleteCivic = obsoleteCivic;
    else m_ObsoleteCivic.Clear();
}

// Linux XP2 RVA 0x21e7790
void Adjacency_YieldChange::SetObsoleteTech(const char * obsoleteTech) {
    if (obsoleteTech) m_ObsoleteTech = obsoleteTech;
    else m_ObsoleteTech.Clear();
}

// Linux XP2 RVA 0x21e7800
void Adjacency_YieldChange::SetPrereqCivic(const char * prereqCivic) {
    if (prereqCivic) m_PrereqCivic = prereqCivic;
    else m_PrereqCivic.Clear();
}

// Linux XP2 RVA 0x21e7870
void Adjacency_YieldChange::SetPrereqTech(const char * prereqTech) {
    if (prereqTech) m_PrereqTech = prereqTech;
    else m_PrereqTech.Clear();
}

// Linux XP2 RVA 0x2a41420
const char * Adjacency_YieldChange::GetDescription() const {
    return m_Description.c_str();
}

} // namespace GameCore::Definition

#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/Shared/Optional.parts/Optional.inl"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "au/GameCore/Definition/Adjacency_YieldChangeCollectionBuilder.cpp.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21e7900
GameCore::Definition::Adjacency_YieldChange * Adjacency_YieldChangeCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x221f9f0
    auto* row = new Adjacency_YieldChange();
    row->SetDatabaseRowId(query->GetInt(0));
    if (query->ColumnType(1) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetAdjacentDistrict(nullptr);
    } else {
        row->SetAdjacentDistrict(query->GetText(1));
    }
    if (query->ColumnType(2) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetAdjacentFeature(nullptr);
    } else {
        row->SetAdjacentFeature(query->GetText(2));
    }
    if (query->ColumnType(3) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetAdjacentImprovement(nullptr);
    } else {
        row->SetAdjacentImprovement(query->GetText(3));
    }
    row->SetIsAdjacentNaturalWonder(query->GetBool(4));
    row->SetIsAdjacentResource(query->GetBool(5));
    row->SetAdjacentResourceClass(query->GetText(6));
    row->SetIsAdjacentRiver(query->GetBool(7));
    row->SetIsAdjacentSeaResource(query->GetBool(8));
    if (query->ColumnType(9) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetAdjacentTerrain(nullptr);
    } else {
        row->SetAdjacentTerrain(query->GetText(9));
    }
    row->SetIsAdjacentWonder(query->GetBool(10));
    row->SetDescription(query->GetText(11));
    row->SetID(query->GetText(12));
    if (query->ColumnType(13) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetObsoleteCivic(nullptr);
    } else {
        row->SetObsoleteCivic(query->GetText(13));
    }
    if (query->ColumnType(14) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetObsoleteTech(nullptr);
    } else {
        row->SetObsoleteTech(query->GetText(14));
    }
    row->SetIsOtherDistrictAdjacent(query->GetBool(15));
    if (query->ColumnType(16) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetPrereqCivic(nullptr);
    } else {
        row->SetPrereqCivic(query->GetText(16));
    }
    if (query->ColumnType(17) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetPrereqTech(nullptr);
    } else {
        row->SetPrereqTech(query->GetText(17));
    }
    row->SetIsSelf(query->GetBool(18));
    row->SetTilesRequired(query->GetInt(19));
    row->SetYieldChange(query->GetInt(20));
    row->SetYieldType(query->GetText(21));
    return row;
}

} // namespace GameCore::Definition
