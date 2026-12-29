#include <utility>
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWorkObjectType.h"
#include "au/GameCore/Definition/GreatWorkObjectTypeBuildingCollectionPropertyBuilder.cpp.h"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "au/GameCore/Definition/GreatWorkObjectTypeCollectionBuilder.cpp.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_PseudoYield.h"
#include "au/GameCore/Definition/GreatWorkObjectTypePseudoYieldReferencePropertyBuilder.cpp.h"
#include "Reconstruction/inc/Libraries.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Reconstruction/inc/GameCore/Definition/Functions.hpp"
#include "Reconstruction/src/Database/IDatabaseConnection1.hpp"

namespace GameCore::Definition {

class GreatWorkObjectTypeBuildingCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::GreatWorkObjectTypeBuildingCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building> > {
public:
    // XP2 declaration 0x2296880
    static const char * GetPropertySql();
    // XP2 declaration 0x22968b0
    static void AssignProperty(GameCore::Definition::GreatWorkObjectType * greatWorkObjectType, GameCore::Definition::BuildingReferenceCollection && buildingCollection);
};

inline const char * GreatWorkObjectTypeBuildingCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Buildings as T1 "
           "inner join Building_GreatWorks as T2 on T2.BuildingType = T1.BuildingType "
           "inner join GreatWorkSlotTypes as T3 on T3.GreatWorkSlotType = T2.GreatWorkSlotType "
           "inner join GreatWork_ValidSubTypes as T4 on T4.GreatWorkSlotType = T3.GreatWorkSlotType "
           "inner join GreatWorkObjectTypes as T5 on T5.GreatWorkObjectType = T4.GreatWorkObjectType "
           "where T5.rowid = ? ORDER BY T1.rowid ASC";
}

inline void GreatWorkObjectTypeBuildingCollectionPropertyBuilder::AssignProperty(GreatWorkObjectType * greatWorkObjectType, BuildingReferenceCollection && buildingCollection) {
    greatWorkObjectType->SetBuildingCollection(std::move(buildingCollection));
}

class GreatWorkObjectTypePseudoYieldReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::GreatWorkObjectTypePseudoYieldReferencePropertyBuilder> {
public:
    // XP2 declaration 0x22968d0
    static const char * GetPropertySql();
    // XP2 declaration 0x22968e0
    static void AssignProperty(GameCore::Definition::GreatWorkObjectType * greatWorkObjectType, const GameCore::Definition::PseudoYield * pseudoYieldReference);
};

inline const char * GreatWorkObjectTypePseudoYieldReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from PseudoYields as T1 "
           "inner join GreatWorkObjectTypes as T2 on T2.PseudoYieldType = T1.PseudoYieldType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void GreatWorkObjectTypePseudoYieldReferencePropertyBuilder::AssignProperty(GameCore::Definition::GreatWorkObjectType * row, const GameCore::Definition::PseudoYield * value) {
    row->SetPseudoYieldReference(value);
}

// Linux XP2 RVA 0x21fdb00
GameCore::Definition::GreatWorkObjectType * GreatWorkObjectTypeCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2238f90
    auto* row = new GreatWorkObjectType();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetGreatWorkObjectType(query->GetText(1));
    row->SetIconString(query->GetText(2));
    row->SetName(query->GetText(3));
    row->SetPseudoYieldType(query->GetText(4));
    row->SetValue(query->GetInt(5));
    return row;
}

// Linux XP2 RVA 0x21fdc20
void ResolveReferences_GreatWorkObjectTypeBuildingCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::GreatWorkObjectTypeCollection & rows, const GameCore::Definition::BuildingCollection & targets) {
    GreatWorkObjectTypeBuildingCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21fdc30
void ResolveReferences_GreatWorkObjectTypePseudoYieldReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::GreatWorkObjectTypeCollection & rows, const GameCore::Definition::PseudoYieldCollection & targets) {
    GreatWorkObjectTypePseudoYieldReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

} // namespace GameCore::Definition
