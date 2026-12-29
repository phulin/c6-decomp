#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_StartBiasTerrain.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civilization.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Terrain.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Reconstruction/inc/Libraries.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Reconstruction/inc/GameCore/Definition/Functions.hpp"
#include "Reconstruction/src/Database/IDatabaseConnection1.hpp"

namespace GameCore::Definition {

class StartBiasTerrainCivilizationReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::StartBiasTerrainCivilizationReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2321060
    static const char * GetPropertySql();
    // XP2 declaration 0x2321070
    static void AssignProperty(GameCore::Definition::StartBiasTerrain * startBiasTerrain, const GameCore::Definition::Civilization * civilizationReference);
};

inline const char * StartBiasTerrainCivilizationReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Civilizations as T1 "
           "inner join StartBiasTerrains as T2 on T2.CivilizationType = T1.CivilizationType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void StartBiasTerrainCivilizationReferencePropertyBuilder::AssignProperty(GameCore::Definition::StartBiasTerrain * row, const GameCore::Definition::Civilization * value) {
    row->SetCivilizationReference(value);
}

class StartBiasTerrainTerrainReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::StartBiasTerrainTerrainReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2321090
    static const char * GetPropertySql();
    // XP2 declaration 0x23210a0
    static void AssignProperty(GameCore::Definition::StartBiasTerrain * startBiasTerrain, const GameCore::Definition::Terrain * terrainReference);
};

inline const char * StartBiasTerrainTerrainReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Terrains as T1 "
           "inner join StartBiasTerrains as T2 on T2.TerrainType = T1.TerrainType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void StartBiasTerrainTerrainReferencePropertyBuilder::AssignProperty(GameCore::Definition::StartBiasTerrain * row, const GameCore::Definition::Terrain * value) {
    row->SetTerrainReference(value);
}

// Linux XP2 RVA 0x2217fe0
GameCore::Definition::StartBiasTerrain * StartBiasTerrainCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x226eb70
    auto* row = new StartBiasTerrain();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetCivilizationType(query->GetText(1));
    row->SetTerrainType(query->GetText(2));
    row->SetTier(query->GetInt(3));
    return row;
}

// Linux XP2 RVA 0x2211b10
void ResolveReferences_StartBiasTerrainCivilizationReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::StartBiasTerrainCollection & rows, const GameCore::Definition::CivilizationCollection & targets) {
    StartBiasTerrainCivilizationReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2211b20
void ResolveReferences_StartBiasTerrainTerrainReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::StartBiasTerrainCollection & rows, const GameCore::Definition::TerrainCollection & targets) {
    StartBiasTerrainTerrainReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2217f80
void StartBiasTerrain::SetCivilizationType(const char * civilizationType) {
    if (civilizationType) {
        m_CivilizationType = civilizationType;
        m_CivilizationTypeHash = GameCore::Utilities::MakeHash(civilizationType);
    } else {
        m_CivilizationType.Empty();
        m_CivilizationTypeHash = 0;
    }
}

// Linux XP2 RVA 0x2217fc0
void StartBiasTerrain::SetTerrainType(const char * terrainType) {
    if (terrainType) {
        m_TerrainType = terrainType;
    } else {
        m_TerrainType.Empty();
    }
}

// Linux XP2 RVA 0x22180a0
const char * StartBiasTerrainCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from StartBiasTerrains";
}

// Linux XP2 RVA 0x22180b0
const char * StartBiasTerrainCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, CivilizationType, TerrainType, Tier FROM StartBiasTerrains ORDER BY rowid";
}

} // namespace GameCore::Definition
