#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building_TourismBomb_XP2.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Reconstruction/inc/Libraries.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Reconstruction/inc/GameCore/Definition/Functions.hpp"
#include "Reconstruction/src/Database/IDatabaseConnection1.hpp"

namespace GameCore::Definition {

class Building_TourismBomb_XP2BuildingReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Building_TourismBomb_XP2BuildingReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2287ae0
    static const char * GetPropertySql();
    // XP2 declaration 0x2287b20
    static void AssignProperty(GameCore::Definition::Building_TourismBomb_XP2 * building_TourismBomb_XP2, const GameCore::Definition::Building * buildingReference);
};

inline const char * Building_TourismBomb_XP2BuildingReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Buildings as T1 "
           "inner join Building_TourismBombs_XP2 as T2 on T2.BuildingType = T1.BuildingType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void Building_TourismBomb_XP2BuildingReferencePropertyBuilder::AssignProperty(GameCore::Definition::Building_TourismBomb_XP2 * row, const GameCore::Definition::Building * value) {
    row->SetBuildingReference(value);
}

// Linux XP2 RVA 0x231b070
const char * Building_TourismBomb_XP2::GetTypeName() const {
    return m_BuildingType.c_str();
}

// Linux XP2 RVA 0x21ee2a0
GameCore::Definition::Building_TourismBomb_XP2 * Building_TourismBomb_XP2CollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2227820
    auto* row = new Building_TourismBomb_XP2();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetBuildingType(query->GetText(1));
    row->SetTourismBombValue(query->GetInt(2));
    return row;
}

// Linux XP2 RVA 0x21ee360
void ResolveReferences_Building_TourismBomb_XP2BuildingReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Building_TourismBomb_XP2Collection & rows, const GameCore::Definition::BuildingCollection & targets) {
    Building_TourismBomb_XP2BuildingReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21ee260
void Building_TourismBomb_XP2::SetBuildingType(const char * buildingType) {
    if (buildingType) {
        m_BuildingType = buildingType;
        m_BuildingTypeHash = GameCore::Utilities::MakeHash(buildingType);
    } else {
        m_BuildingType.Empty();
        m_BuildingTypeHash = 0;
    }
}

// Linux XP2 RVA 0x21ee340
const char * Building_TourismBomb_XP2CollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Building_TourismBombs_XP2";
}

// Linux XP2 RVA 0x21ee350
const char * Building_TourismBomb_XP2CollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, BuildingType, TourismBombValue FROM Building_TourismBombs_XP2 ORDER BY rowid";
}

} // namespace GameCore::Definition
