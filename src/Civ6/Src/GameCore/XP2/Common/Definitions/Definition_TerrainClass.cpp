#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include <utility>
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_TerrainClass.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Terrain.h"
#include "Reconstruction/inc/Libraries.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
#include "Reconstruction/inc/GameCore/Definition/Functions.hpp"
#include "Reconstruction/src/Database/IDatabaseConnection1.hpp"

namespace GameCore::Definition {

class TerrainClassTerrainsPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::TerrainClassTerrainsPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Terrain> > {
public:
    // XP2 declaration 0x2323290
    static const char * GetPropertySql();
    // XP2 declaration 0x23232a0
    static void AssignProperty(GameCore::Definition::TerrainClass * terrainClass, GameCore::Definition::TerrainReferenceCollection && terrains);
};

inline const char * TerrainClassTerrainsPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Terrains as T1 "
           "inner join TerrainClass_Terrains as T2 on T2.TerrainType = T1.TerrainType "
           "inner join TerrainClasses as T3 on T3.TerrainClassType = T2.TerrainClassType "
           "where T3.rowid = ? ORDER BY T1.rowid ASC";
}

inline void TerrainClassTerrainsPropertyBuilder::AssignProperty(TerrainClass * terrainClass, TerrainReferenceCollection && terrains) {
    terrainClass->SetTerrains(std::move(terrains));
}

// Linux XP2 RVA 0x2219f10
GameCore::Definition::TerrainClass * TerrainClassCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2272630
    auto* row = new TerrainClass();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetName(query->GetText(1));
    row->SetTerrainClassType(query->GetText(2));
    return row;
}

// Linux XP2 RVA 0x2211dd0
void ResolveReferences_TerrainClassTerrains(::Database::IDatabaseConnection1 * db, GameCore::Definition::TerrainClassCollection & rows, const GameCore::Definition::TerrainCollection & targets) {
    TerrainClassTerrainsPropertyBuilder::ResolveReferences(db, rows, targets);
}

} // namespace GameCore::Definition

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_TerrainClass.parts/TerrainClass.auto.inl"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2219e90
void TerrainClass::SetName(const char * name) {
    if (name) {
        m_Name = name;
        m_NameHash = GameCore::Utilities::MakeHash(name);
    } else {
        m_Name.Empty();
        m_NameHash = 0;
    }
}

// Linux XP2 RVA 0x2219ed0
void TerrainClass::SetTerrainClassType(const char * terrainClassType) {
    if (terrainClassType) {
        m_TerrainClassType = terrainClassType;
        m_TerrainClassTypeHash = GameCore::Utilities::MakeHash(terrainClassType);
    } else {
        m_TerrainClassType.Empty();
        m_TerrainClassTypeHash = 0;
    }
}

// Linux XP2 RVA 0x2219fc0
const char * TerrainClassCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from TerrainClasses";
}

// Linux XP2 RVA 0x2219fd0
const char * TerrainClassCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, Name, TerrainClassType FROM TerrainClasses ORDER BY rowid";
}

} // namespace GameCore::Definition
