#include "String/BasicT.inl"
#include "GameCore/Definition/DefinitionReferenceCollection.inl"
#include "GameCore/Definition/TerrainClassCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/TerrainClass.hpp"
#include "au/GameCore/Definition/TerrainClassCollectionBuilder.cpp.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2219f10
GameCore::Definition::TerrainClass * TerrainClassCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2272630
    auto* row = new TerrainClass();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetName(query->GetText(1));
    row->SetTerrainClassType(query->GetText(2));
    return row;
}





} // namespace GameCore::Definition
