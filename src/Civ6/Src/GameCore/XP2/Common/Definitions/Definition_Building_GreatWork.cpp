#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "Civ6/Src/GameCore/Shared/Optional.inl"
#include <utility>
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building_GreatWork.parts/Building_GreatWork.inl"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building_GreatWork.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWorkObjectType.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWorkObjectType.parts/GreatWorkObjectType.auto.inl"
#include "Reconstruction/inc/Libraries.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
#include "Reconstruction/inc/GameCore/Definition/Functions.hpp"
#include "Reconstruction/src/Database/IDatabaseConnection1.hpp"

namespace GameCore::Definition {

class Building_GreatWorkValidObjectTypesPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::Building_GreatWorkValidObjectTypesPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::GreatWorkObjectType> > {
public:
    // XP2 declaration 0x22876b0
    static const char * GetPropertySql();
    // XP2 declaration 0x2287760
    static void AssignProperty(GameCore::Definition::Building_GreatWork * building_GreatWork, GameCore::Definition::GreatWorkObjectTypeReferenceCollection && validObjectTypes);
};

inline const char * Building_GreatWorkValidObjectTypesPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from GreatWorkObjectTypes as T1 "
           "inner join GreatWork_ValidSubTypes as T2 on T2.GreatWorkObjectType = T1.GreatWorkObjectType "
           "inner join GreatWorkSlotTypes as T3 on T3.GreatWorkSlotType = T2.GreatWorkSlotType "
           "inner join Building_GreatWorks as T4 on T4.GreatWorkSlotType = T3.GreatWorkSlotType "
           "where T4.rowid = ? ORDER BY T1.rowid ASC";
}

inline void Building_GreatWorkValidObjectTypesPropertyBuilder::AssignProperty(Building_GreatWork * building_GreatWork, GreatWorkObjectTypeReferenceCollection && validObjectTypes) {
    building_GreatWork->SetValidObjectTypes(std::move(validObjectTypes));
}

// Linux XP2 RVA 0x21ede90
void Building_GreatWork::SetThemingBonusDescription(const char * themingBonusDescription) {
    if (themingBonusDescription) m_ThemingBonusDescription = themingBonusDescription;
    else m_ThemingBonusDescription.Clear();
}

// Linux XP2 RVA 0x21edef0
GameCore::Definition::Building_GreatWork * Building_GreatWorkCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2227330
    auto* row = new Building_GreatWork();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetBuildingType(query->GetText(1));
    row->SetGreatWorkSlotType(query->GetText(2));
    row->SetNonUniquePersonTourism(query->GetInt(3));
    row->SetNonUniquePersonYield(query->GetInt(4));
    row->SetNumSlots(query->GetInt(5));
    if (query->ColumnType(6) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetThemingBonusDescription(nullptr);
    } else {
        row->SetThemingBonusDescription(query->GetText(6));
    }
    row->SetIsThemingSameEras(query->GetBool(7));
    row->SetIsThemingSameObjectType(query->GetBool(8));
    row->SetThemingTourismMultiplier(query->GetInt(9));
    row->SetIsThemingUniqueCivs(query->GetBool(10));
    row->SetIsThemingUniquePerson(query->GetBool(11));
    row->SetThemingYieldMultiplier(query->GetInt(12));
    return row;
}

// Linux XP2 RVA 0x21ee0f0
void ResolveReferences_Building_GreatWorkValidObjectTypes(::Database::IDatabaseConnection1 * db, GameCore::Definition::Building_GreatWorkCollection & rows, const GameCore::Definition::GreatWorkObjectTypeCollection & targets) {
    Building_GreatWorkValidObjectTypesPropertyBuilder::ResolveReferences(db, rows, targets);
}

} // namespace GameCore::Definition

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building_GreatWork.parts/Building_GreatWork.auto.inl"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21ede30
void Building_GreatWork::SetBuildingType(const char * buildingType) {
    if (buildingType) {
        m_BuildingType = buildingType;
    } else {
        m_BuildingType.Empty();
    }
}

// Linux XP2 RVA 0x21ede50
void Building_GreatWork::SetGreatWorkSlotType(const char * greatWorkSlotType) {
    if (greatWorkSlotType) {
        m_GreatWorkSlotType = greatWorkSlotType;
        m_GreatWorkSlotTypeHash = GameCore::Utilities::MakeHash(greatWorkSlotType);
    } else {
        m_GreatWorkSlotType.Empty();
        m_GreatWorkSlotTypeHash = 0;
    }
}

// Linux XP2 RVA 0x21ee0d0
const char * Building_GreatWorkCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Building_GreatWorks";
}

// Linux XP2 RVA 0x21ee0e0
const char * Building_GreatWorkCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, BuildingType, GreatWorkSlotType, NonUniquePersonTourism, NonUniquePersonYield, "
           "NumSlots, ThemingBonusDescription, ThemingSameEras, ThemingSameObjectType, ThemingTourismMultiplier,"
           " ThemingUniqueCivs, ThemingUniquePerson, ThemingYieldMultiplier FROM Building_GreatWorks ORDER BY "
           "rowid";
}

} // namespace GameCore::Definition
