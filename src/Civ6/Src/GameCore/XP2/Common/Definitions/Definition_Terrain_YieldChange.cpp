#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Terrain_YieldChange.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/Terrain_YieldChange.cpp.h"
#include "au/GameCore/Definition/Terrain_YieldChangeCollectionBuilder.cpp.h"
#include "au/GameCore/Definition/Terrain_YieldChangeYieldReferencePropertyBuilder.cpp.h"
#include "Reconstruction/inc/Libraries.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Reconstruction/inc/GameCore/Definition/Functions.hpp"
#include "Reconstruction/src/Database/IDatabaseConnection1.hpp"

namespace GameCore::Definition {

class Terrain_YieldChangeYieldReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Terrain_YieldChangeYieldReferencePropertyBuilder> {
public:
    // XP2 declaration 0x23232c0
    static const char * GetPropertySql();
    // XP2 declaration 0x23232e0
    static void AssignProperty(GameCore::Definition::Terrain_YieldChange * terrain_YieldChange, const GameCore::Definition::Yield * yieldReference);
};

inline const char * Terrain_YieldChangeYieldReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Yields as T1 "
           "inner join Terrain_YieldChanges as T2 on T2.YieldType = T1.YieldType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void Terrain_YieldChangeYieldReferencePropertyBuilder::AssignProperty(GameCore::Definition::Terrain_YieldChange * row, const GameCore::Definition::Yield * value) {
    row->SetYieldReference(value);
}

// Linux XP2 RVA 0x221a060
GameCore::Definition::Terrain_YieldChange * Terrain_YieldChangeCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x22727e0
    auto* row = new Terrain_YieldChange();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetTerrainType(query->GetText(1));
    row->SetYieldChange(query->GetInt(2));
    row->SetYieldType(query->GetText(3));
    return row;
}

// Linux XP2 RVA 0x2211dc0
void ResolveReferences_Terrain_YieldChangeYieldReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Terrain_YieldChangeCollection & rows, const GameCore::Definition::YieldCollection & targets) {
    Terrain_YieldChangeYieldReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

} // namespace GameCore::Definition
