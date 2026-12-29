#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "Civ6/Src/GameCore/Shared/Optional.inl"
#include <utility>
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatPersonIndividual.parts/GreatPersonIndividual.inl"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatPersonClass.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWorkObjectType.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatPersonIndividual.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWork.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWork.parts/GreatWorkHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWork.parts/GreatWorkIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWork.parts/GreatWork.auto.inl"
#include "Reconstruction/inc/Libraries.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
#include "Reconstruction/inc/GameCore/Definition/Functions.hpp"
#include "Reconstruction/src/Database/IDatabaseConnection1.hpp"

namespace GameCore::Definition {

class GreatPersonIndividualActionRequiresCityGreatWorkObjectTypeReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::GreatPersonIndividualActionRequiresCityGreatWorkObjectTypeReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2295f60
    static const char * GetPropertySql();
    // XP2 declaration 0x2295f90
    static void AssignProperty(GameCore::Definition::GreatPersonIndividual * greatPersonIndividual, const GameCore::Definition::GreatWorkObjectType * actionRequiresCityGreatWorkObjectTypeReference);
};

inline const char * GreatPersonIndividualActionRequiresCityGreatWorkObjectTypeReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from GreatWorkObjectTypes as T1 "
           "inner join GreatPersonIndividuals as T2 on T2.ActionRequiresCityGreatWorkObjectType = T1.GreatWorkObjectType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void GreatPersonIndividualActionRequiresCityGreatWorkObjectTypeReferencePropertyBuilder::AssignProperty(GameCore::Definition::GreatPersonIndividual * row, const GameCore::Definition::GreatWorkObjectType * value) {
    row->SetActionRequiresCityGreatWorkObjectTypeReference(value);
}

class GreatPersonIndividualActionRequiresCompletedDistrictReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::GreatPersonIndividualActionRequiresCompletedDistrictReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2295fb0
    static const char * GetPropertySql();
    // XP2 declaration 0x2295fc0
    static void AssignProperty(GameCore::Definition::GreatPersonIndividual * greatPersonIndividual, const GameCore::Definition::District * actionRequiresCompletedDistrictReference);
};

inline const char * GreatPersonIndividualActionRequiresCompletedDistrictReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Districts as T1 "
           "inner join GreatPersonIndividuals as T2 on T2.ActionRequiresCompletedDistrictType = T1.DistrictType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void GreatPersonIndividualActionRequiresCompletedDistrictReferencePropertyBuilder::AssignProperty(GameCore::Definition::GreatPersonIndividual * row, const GameCore::Definition::District * value) {
    row->SetActionRequiresCompletedDistrictReference(value);
}

class GreatPersonIndividualActionRequiresMissingBuildingTypeReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::GreatPersonIndividualActionRequiresMissingBuildingTypeReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2295fe0
    static const char * GetPropertySql();
    // XP2 declaration 0x2295ff0
    static void AssignProperty(GameCore::Definition::GreatPersonIndividual * greatPersonIndividual, const GameCore::Definition::Building * actionRequiresMissingBuildingTypeReference);
};

inline const char * GreatPersonIndividualActionRequiresMissingBuildingTypeReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Buildings as T1 "
           "inner join GreatPersonIndividuals as T2 on T2.ActionRequiresMissingBuildingType = T1.BuildingType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void GreatPersonIndividualActionRequiresMissingBuildingTypeReferencePropertyBuilder::AssignProperty(GameCore::Definition::GreatPersonIndividual * row, const GameCore::Definition::Building * value) {
    row->SetActionRequiresMissingBuildingTypeReference(value);
}

class GreatPersonIndividualActionRequiresOnOrAdjacentFeatureTypeReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::GreatPersonIndividualActionRequiresOnOrAdjacentFeatureTypeReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2296010
    static const char * GetPropertySql();
    // XP2 declaration 0x2296020
    static void AssignProperty(GameCore::Definition::GreatPersonIndividual * greatPersonIndividual, const GameCore::Definition::Feature * actionRequiresOnOrAdjacentFeatureTypeReference);
};

inline const char * GreatPersonIndividualActionRequiresOnOrAdjacentFeatureTypeReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Features as T1 "
           "inner join GreatPersonIndividuals as T2 on T2.ActionRequiresOnOrAdjacentFeatureType = T1.FeatureType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void GreatPersonIndividualActionRequiresOnOrAdjacentFeatureTypeReferencePropertyBuilder::AssignProperty(GameCore::Definition::GreatPersonIndividual * row, const GameCore::Definition::Feature * value) {
    row->SetActionRequiresOnOrAdjacentFeatureTypeReference(value);
}

class GreatPersonIndividualEraReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::GreatPersonIndividualEraReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2296040
    static const char * GetPropertySql();
    // XP2 declaration 0x2296050
    static void AssignProperty(GameCore::Definition::GreatPersonIndividual * greatPersonIndividual, const GameCore::Definition::Era * eraReference);
};

inline const char * GreatPersonIndividualEraReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Eras as T1 "
           "inner join GreatPersonIndividuals as T2 on T2.EraType = T1.EraType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void GreatPersonIndividualEraReferencePropertyBuilder::AssignProperty(GameCore::Definition::GreatPersonIndividual * row, const GameCore::Definition::Era * value) {
    row->SetEraReference(value);
}

class GreatPersonIndividualGreatPersonClassReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::GreatPersonIndividualGreatPersonClassReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2296070
    static const char * GetPropertySql();
    // XP2 declaration 0x2296080
    static void AssignProperty(GameCore::Definition::GreatPersonIndividual * greatPersonIndividual, const GameCore::Definition::GreatPersonClass * greatPersonClassReference);
};

inline const char * GreatPersonIndividualGreatPersonClassReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from GreatPersonClasses as T1 "
           "inner join GreatPersonIndividuals as T2 on T2.GreatPersonClassType = T1.GreatPersonClassType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void GreatPersonIndividualGreatPersonClassReferencePropertyBuilder::AssignProperty(GameCore::Definition::GreatPersonIndividual * row, const GameCore::Definition::GreatPersonClass * value) {
    row->SetGreatPersonClassReference(value);
}

class GreatPersonIndividualGreatWorkCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::GreatPersonIndividualGreatWorkCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::GreatWork> > {
public:
    // XP2 declaration 0x22960a0
    static const char * GetPropertySql();
    // XP2 declaration 0x2296130
    static void AssignProperty(GameCore::Definition::GreatPersonIndividual * greatPersonIndividual, GameCore::Definition::GreatWorkReferenceCollection && greatWorkCollection);
};

inline const char * GreatPersonIndividualGreatWorkCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from GreatWorks as T1 "
           "inner join GreatPersonIndividuals as T2 on T2.GreatPersonIndividualType = T1.GreatPersonIndividualType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}

inline void GreatPersonIndividualGreatWorkCollectionPropertyBuilder::AssignProperty(GreatPersonIndividual * greatPersonIndividual, GreatWorkReferenceCollection && greatWorkCollection) {
    greatPersonIndividual->SetGreatWorkCollection(std::move(greatWorkCollection));
}

// Linux XP2 RVA 0x21fc5d0
void GreatPersonIndividual::SetActionEffectTextOverride(const char * actionEffectTextOverride) {
    if (actionEffectTextOverride) {
        m_ActionEffectTextOverride = actionEffectTextOverride;
        m_ActionEffectTextOverrideHash = GameCore::Utilities::MakeHash(actionEffectTextOverride);
    } else {
        m_ActionEffectTextOverride.Clear();
        m_ActionEffectTextOverrideHash = 0;
    }
}

// Linux XP2 RVA 0x21fc650
void GreatPersonIndividual::SetActionNameTextOverride(const char * actionNameTextOverride) {
    if (actionNameTextOverride) {
        m_ActionNameTextOverride = actionNameTextOverride;
        m_ActionNameTextOverrideHash = GameCore::Utilities::MakeHash(actionNameTextOverride);
    } else {
        m_ActionNameTextOverride.Clear();
        m_ActionNameTextOverrideHash = 0;
    }
}

// Linux XP2 RVA 0x21fc6d0
void GreatPersonIndividual::SetActionRequiresCityGreatWorkObjectType(const char * actionRequiresCityGreatWorkObjectType) {
    if (actionRequiresCityGreatWorkObjectType) {
        m_ActionRequiresCityGreatWorkObjectType = actionRequiresCityGreatWorkObjectType;
        m_ActionRequiresCityGreatWorkObjectTypeHash = GameCore::Utilities::MakeHash(actionRequiresCityGreatWorkObjectType);
    } else {
        m_ActionRequiresCityGreatWorkObjectType.Clear();
        m_ActionRequiresCityGreatWorkObjectTypeHash = 0;
    }
}

// Linux XP2 RVA 0x21fc750
void GreatPersonIndividual::SetActionRequiresCompletedDistrictType(const char * actionRequiresCompletedDistrictType) {
    if (actionRequiresCompletedDistrictType) {
        m_ActionRequiresCompletedDistrictType = actionRequiresCompletedDistrictType;
        m_ActionRequiresCompletedDistrictTypeHash = GameCore::Utilities::MakeHash(actionRequiresCompletedDistrictType);
    } else {
        m_ActionRequiresCompletedDistrictType.Clear();
        m_ActionRequiresCompletedDistrictTypeHash = 0;
    }
}

// Linux XP2 RVA 0x21fc7d0
void GreatPersonIndividual::SetActionRequiresMilitaryUnitDomain(const char * actionRequiresMilitaryUnitDomain) {
    if (actionRequiresMilitaryUnitDomain) {
        m_ActionRequiresMilitaryUnitDomain = actionRequiresMilitaryUnitDomain;
        m_ActionRequiresMilitaryUnitDomainHash = GameCore::Utilities::MakeHash(actionRequiresMilitaryUnitDomain);
    } else {
        m_ActionRequiresMilitaryUnitDomain.Clear();
        m_ActionRequiresMilitaryUnitDomainHash = 0;
    }
}

// Linux XP2 RVA 0x21fc850
void GreatPersonIndividual::SetActionRequiresMissingBuildingType(const char * actionRequiresMissingBuildingType) {
    if (actionRequiresMissingBuildingType) {
        m_ActionRequiresMissingBuildingType = actionRequiresMissingBuildingType;
        m_ActionRequiresMissingBuildingTypeHash = GameCore::Utilities::MakeHash(actionRequiresMissingBuildingType);
    } else {
        m_ActionRequiresMissingBuildingType.Clear();
        m_ActionRequiresMissingBuildingTypeHash = 0;
    }
}

// Linux XP2 RVA 0x21fc8d0
void GreatPersonIndividual::SetActionRequiresNearbyUnitWithTagA(const char * actionRequiresNearbyUnitWithTagA) {
    if (actionRequiresNearbyUnitWithTagA) m_ActionRequiresNearbyUnitWithTagA = actionRequiresNearbyUnitWithTagA;
    else m_ActionRequiresNearbyUnitWithTagA.Clear();
}

// Linux XP2 RVA 0x21fc940
void GreatPersonIndividual::SetActionRequiresNearbyUnitWithTagB(const char * actionRequiresNearbyUnitWithTagB) {
    if (actionRequiresNearbyUnitWithTagB) m_ActionRequiresNearbyUnitWithTagB = actionRequiresNearbyUnitWithTagB;
    else m_ActionRequiresNearbyUnitWithTagB.Clear();
}

// Linux XP2 RVA 0x21fc9b0
void GreatPersonIndividual::SetActionRequiresOnOrAdjacentFeatureType(const char * actionRequiresOnOrAdjacentFeatureType) {
    if (actionRequiresOnOrAdjacentFeatureType) {
        m_ActionRequiresOnOrAdjacentFeatureType = actionRequiresOnOrAdjacentFeatureType;
        m_ActionRequiresOnOrAdjacentFeatureTypeHash = GameCore::Utilities::MakeHash(actionRequiresOnOrAdjacentFeatureType);
    } else {
        m_ActionRequiresOnOrAdjacentFeatureType.Clear();
        m_ActionRequiresOnOrAdjacentFeatureTypeHash = 0;
    }
}

// Linux XP2 RVA 0x21fca30
void GreatPersonIndividual::SetActionRequiresUnitMilitaryFormation(const char * actionRequiresUnitMilitaryFormation) {
    if (actionRequiresUnitMilitaryFormation) {
        m_ActionRequiresUnitMilitaryFormation = actionRequiresUnitMilitaryFormation;
        m_ActionRequiresUnitMilitaryFormationHash = GameCore::Utilities::MakeHash(actionRequiresUnitMilitaryFormation);
    } else {
        m_ActionRequiresUnitMilitaryFormation.Clear();
        m_ActionRequiresUnitMilitaryFormationHash = 0;
    }
}

// Linux XP2 RVA 0x21fcab0
void GreatPersonIndividual::SetBirthEffectTextOverride(const char * birthEffectTextOverride) {
    if (birthEffectTextOverride) {
        m_BirthEffectTextOverride = birthEffectTextOverride;
        m_BirthEffectTextOverrideHash = GameCore::Utilities::MakeHash(birthEffectTextOverride);
    } else {
        m_BirthEffectTextOverride.Clear();
        m_BirthEffectTextOverrideHash = 0;
    }
}

// Linux XP2 RVA 0x21fcb30
void GreatPersonIndividual::SetBirthNameTextOverride(const char * birthNameTextOverride) {
    if (birthNameTextOverride) {
        m_BirthNameTextOverride = birthNameTextOverride;
        m_BirthNameTextOverrideHash = GameCore::Utilities::MakeHash(birthNameTextOverride);
    } else {
        m_BirthNameTextOverride.Clear();
        m_BirthNameTextOverrideHash = 0;
    }
}

// Linux XP2 RVA 0x242fa20
const char * GreatPersonIndividual::GetActionRequiresMilitaryUnitDomain() const { return m_ActionRequiresMilitaryUnitDomain.IsValid() ? m_ActionRequiresMilitaryUnitDomain.Get().c_str() : nullptr; }

// Linux XP2 RVA 0x227cc60
// Linux XP2 RVA 0x227cd50

void GreatPersonIndividual::SetGreatPersonIndividualType(const char * greatPersonIndividualType) {
    if (greatPersonIndividualType) {
        m_GreatPersonIndividualType = greatPersonIndividualType;
        m_GreatPersonIndividualTypeHash = GameCore::Utilities::MakeHash(greatPersonIndividualType);
    } else {
        m_GreatPersonIndividualType.Empty();
        m_GreatPersonIndividualTypeHash = 0;
    }
}

// Linux XP2 RVA 0x21fcc90
GreatPersonIndividual * GreatPersonIndividualCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2237c20
    auto* row = new GreatPersonIndividual();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetActionCharges(query->GetInt(1));
    if (query->ColumnType(2) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetActionEffectTextOverride(nullptr);
    } else {
        row->SetActionEffectTextOverride(query->GetText(2));
    }
    row->SetIsActionEffectTileHighlighting(query->GetBool(3));
    if (query->ColumnType(4) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetActionNameTextOverride(nullptr);
    } else {
        row->SetActionNameTextOverride(query->GetText(4));
    }
    row->SetIsActionRequiresAdjacentBarbarianUnit(query->GetBool(5));
    row->SetIsActionRequiresAdjacentMountain(query->GetBool(6));
    row->SetIsActionRequiresAdjacentOwnedTile(query->GetBool(7));
    if (query->ColumnType(8) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetActionRequiresCityGreatWorkObjectType(nullptr);
    } else {
        row->SetActionRequiresCityGreatWorkObjectType(query->GetText(8));
    }
    row->SetIsActionRequiresCityStateTerritory(query->GetBool(9));
    if (query->ColumnType(10) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetActionRequiresCompletedDistrictType(nullptr);
    } else {
        row->SetActionRequiresCompletedDistrictType(query->GetText(10));
    }
    if (query->ColumnType(11) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetActionRequiresEnemyMilitaryUnitWithinXTiles(Optional<int>(nullptr));
    } else {
        row->SetActionRequiresEnemyMilitaryUnitWithinXTiles(Optional<int>(query->GetInt(11)));
    }
    row->SetIsActionRequiresEnemyTerritory(query->GetBool(12));
    if (query->ColumnType(13) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetActionRequiresGoldCost(Optional<int>(nullptr));
    } else {
        row->SetActionRequiresGoldCost(Optional<int>(query->GetInt(13)));
    }
    row->SetIsActionRequiresIncompleteSpaceRaceProject(query->GetBool(14));
    row->SetIsActionRequiresIncompleteWonder(query->GetBool(15));
    if (query->ColumnType(16) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetActionRequiresLandMilitaryUnitWithinXTiles(Optional<int>(nullptr));
    } else {
        row->SetActionRequiresLandMilitaryUnitWithinXTiles(Optional<int>(query->GetInt(16)));
    }
    if (query->ColumnType(17) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetActionRequiresMilitaryUnitDomain(nullptr);
    } else {
        row->SetActionRequiresMilitaryUnitDomain(query->GetText(17));
    }
    if (query->ColumnType(18) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetActionRequiresMissingBuildingType(nullptr);
    } else {
        row->SetActionRequiresMissingBuildingType(query->GetText(18));
    }
    if (query->ColumnType(19) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetActionRequiresNearbyUnitWithTagA(nullptr);
    } else {
        row->SetActionRequiresNearbyUnitWithTagA(query->GetText(19));
    }
    if (query->ColumnType(20) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetActionRequiresNearbyUnitWithTagB(nullptr);
    } else {
        row->SetActionRequiresNearbyUnitWithTagB(query->GetText(20));
    }
    row->SetIsActionRequiresNoMilitaryUnit(query->GetBool(21));
    row->SetIsActionRequiresNonHostileTerritory(query->GetBool(22));
    if (query->ColumnType(23) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetActionRequiresOnOrAdjacentFeatureType(nullptr);
    } else {
        row->SetActionRequiresOnOrAdjacentFeatureType(query->GetText(23));
    }
    row->SetIsActionRequiresOnOrAdjacentNaturalWonder(query->GetBool(24));
    row->SetIsActionRequiresOwnedTile(query->GetBool(25));
    row->SetIsActionRequiresPlayerRelicSlot(query->GetBool(26));
    row->SetIsActionRequiresSuzerainTerritory(query->GetBool(27));
    row->SetIsActionRequiresUnitCanGainExperience(query->GetBool(28));
    if (query->ColumnType(29) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetActionRequiresUnitMilitaryFormation(nullptr);
    } else {
        row->SetActionRequiresUnitMilitaryFormation(query->GetText(29));
    }
    row->SetIsActionRequiresUnownedTile(query->GetBool(30));
    row->SetIsActionRequiresVisibleLuxury(query->GetBool(31));
    if (query->ColumnType(32) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetAreaHighlightRadius(Optional<int>(nullptr));
    } else {
        row->SetAreaHighlightRadius(Optional<int>(query->GetInt(32)));
    }
    if (query->ColumnType(33) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetBirthEffectTextOverride(nullptr);
    } else {
        row->SetBirthEffectTextOverride(query->GetText(33));
    }
    if (query->ColumnType(34) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetBirthNameTextOverride(nullptr);
    } else {
        row->SetBirthNameTextOverride(query->GetText(34));
    }
    row->SetEraType(query->GetText(35));
    row->SetGender(query->GetText(36));
    row->SetGreatPersonClassType(query->GetText(37));
    row->SetGreatPersonIndividualType(query->GetText(38));
    row->SetName(query->GetText(39));
    return row;
}

// Linux XP2 RVA 0x21fd3d0
void ResolveReferences_GreatPersonIndividualActionRequiresCityGreatWorkObjectTypeReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::GreatPersonIndividualCollection & rows, const GameCore::Definition::GreatWorkObjectTypeCollection & targets) {
    GreatPersonIndividualActionRequiresCityGreatWorkObjectTypeReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21fd3e0
void ResolveReferences_GreatPersonIndividualActionRequiresCompletedDistrictReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::GreatPersonIndividualCollection & rows, const GameCore::Definition::DistrictCollection & targets) {
    GreatPersonIndividualActionRequiresCompletedDistrictReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21fd3f0
void ResolveReferences_GreatPersonIndividualActionRequiresMissingBuildingTypeReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::GreatPersonIndividualCollection & rows, const GameCore::Definition::BuildingCollection & targets) {
    GreatPersonIndividualActionRequiresMissingBuildingTypeReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21fd400
void ResolveReferences_GreatPersonIndividualActionRequiresOnOrAdjacentFeatureTypeReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::GreatPersonIndividualCollection & rows, const GameCore::Definition::FeatureCollection & targets) {
    GreatPersonIndividualActionRequiresOnOrAdjacentFeatureTypeReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21fd410
void ResolveReferences_GreatPersonIndividualEraReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::GreatPersonIndividualCollection & rows, const GameCore::Definition::EraCollection & targets) {
    GreatPersonIndividualEraReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21fd420
void ResolveReferences_GreatPersonIndividualGreatPersonClassReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::GreatPersonIndividualCollection & rows, const GameCore::Definition::GreatPersonClassCollection & targets) {
    GreatPersonIndividualGreatPersonClassReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21fd430
void ResolveReferences_GreatPersonIndividualGreatWorkCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::GreatPersonIndividualCollection & rows, const GameCore::Definition::GreatWorkCollection & targets) {
    GreatPersonIndividualGreatWorkCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}

} // namespace GameCore::Definition

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatPersonIndividual.parts/GreatPersonIndividual.auto.inl"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21fcbb0
void GreatPersonIndividual::SetEraType(const char * eraType) {
    if (eraType) m_EraType = eraType;
    else m_EraType.Empty();
}

// Linux XP2 RVA 0x21fcbd0
void GreatPersonIndividual::SetGender(const char * gender) {
    if (gender) {
        m_Gender = gender;
        m_GenderHash = GameCore::Utilities::MakeHash(gender);
    } else {
        m_Gender.Empty();
        m_GenderHash = 0;
    }
}

// Linux XP2 RVA 0x21fcc10
void GreatPersonIndividual::SetGreatPersonClassType(const char * greatPersonClassType) {
    if (greatPersonClassType) m_GreatPersonClassType = greatPersonClassType;
    else m_GreatPersonClassType.Empty();
}

// Linux XP2 RVA 0x21fcc70
void GreatPersonIndividual::SetName(const char * name) {
    if (name) m_Name = name;
    else m_Name.Empty();
}

// Linux XP2 RVA 0x21fd3b0
const char * GreatPersonIndividualCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from GreatPersonIndividuals";
}

// Linux XP2 RVA 0x21fd3c0
const char * GreatPersonIndividualCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, ActionCharges, ActionEffectTextOverride, ActionEffectTileHighlighting, "
           "ActionNameTextOverride, ActionRequiresAdjacentBarbarianUnit, ActionRequiresAdjacentMountain, "
           "ActionRequiresAdjacentOwnedTile, ActionRequiresCityGreatWorkObjectType, "
           "ActionRequiresCityStateTerritory, ActionRequiresCompletedDistrictType, "
           "ActionRequiresEnemyMilitaryUnitWithinXTiles, ActionRequiresEnemyTerritory, ActionRequiresGoldCost, "
           "ActionRequiresIncompleteSpaceRaceProject, ActionRequiresIncompleteWonder, "
           "ActionRequiresLandMilitaryUnitWithinXTiles, ActionRequiresMilitaryUnitDomain, "
           "ActionRequiresMissingBuildingType, ActionRequiresNearbyUnitWithTagA, "
           "ActionRequiresNearbyUnitWithTagB, ActionRequiresNoMilitaryUnit, ActionRequiresNonHostileTerritory, "
           "ActionRequiresOnOrAdjacentFeatureType, ActionRequiresOnOrAdjacentNaturalWonder, "
           "ActionRequiresOwnedTile, ActionRequiresPlayerRelicSlot, ActionRequiresSuzerainTerritory, "
           "ActionRequiresUnitCanGainExperience, ActionRequiresUnitMilitaryFormation, ActionRequiresUnownedTile,"
           " ActionRequiresVisibleLuxury, AreaHighlightRadius, BirthEffectTextOverride, BirthNameTextOverride, "
           "EraType, Gender, GreatPersonClassType, GreatPersonIndividualType, Name FROM GreatPersonIndividuals "
           "ORDER BY rowid";
}

} // namespace GameCore::Definition
