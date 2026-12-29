#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BarbarianTribe.parts/BarbarianTribe.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "Civ6/Src/GameCore/Shared/Optional.inl"
#include <utility>
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BarbarianTribe.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Reconstruction/src/GameCore/Definition/TechGoalPrerequisites.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.parts/Resource.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.parts/ResourceDistrictValue.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BarbarianTribe.parts/BarbarianTribe.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.parts/Resource.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BarbarianAttackForce.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BarbarianTribeName.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BarbarianTribeName.parts/BarbarianTribeName.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BarbarianTribeName.parts/BarbarianTribeName.auto.inl"
#include "Reconstruction/inc/Libraries.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Reconstruction/inc/GameCore/Definition/Functions.hpp"
#include "Reconstruction/src/Database/IDatabaseConnection1.hpp"

namespace GameCore::Definition {

class BarbarianTribeAttackCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::BarbarianTribeAttackCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::BarbarianAttackForce> > {
public:
    // XP2 declaration 0x2283370
    static const char * GetPropertySql();
    // XP2 declaration 0x2283430
    static void AssignProperty(GameCore::Definition::BarbarianTribe * barbarianTribe, GameCore::Definition::BarbarianAttackForceReferenceCollection && attackCollection);
};

inline const char * BarbarianTribeAttackCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from BarbarianAttackForces as T1 "
           "inner join BarbarianTribeForces as T2 on T2.AttackForceType = T1.AttackForceType "
           "inner join BarbarianTribes as T3 on T3.TribeType = T2.TribeType "
           "where T3.rowid = ? ORDER BY T1.rowid ASC";
}

inline void BarbarianTribeAttackCollectionPropertyBuilder::AssignProperty(BarbarianTribe * barbarianTribe, BarbarianAttackForceReferenceCollection && attackCollection) {
    barbarianTribe->SetAttackCollection(std::move(attackCollection));
}

class BarbarianTribeRequiredResourceReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::BarbarianTribeRequiredResourceReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2283710
    static const char * GetPropertySql();
    // XP2 declaration 0x2283770
    static void AssignProperty(GameCore::Definition::BarbarianTribe * barbarianTribe, const GameCore::Definition::Resource * requiredResourceReference);
};

inline const char * BarbarianTribeRequiredResourceReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Resources as T1 "
           "inner join BarbarianTribes as T2 on T2.RequiredResource = T1.ResourceType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void BarbarianTribeRequiredResourceReferencePropertyBuilder::AssignProperty(GameCore::Definition::BarbarianTribe * row, const GameCore::Definition::Resource * value) {
    row->SetRequiredResourceReference(value);
}

class BarbarianTribeTribeNamesPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::BarbarianTribeTribeNamesPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::BarbarianTribeName> > {
public:
    // XP2 declaration 0x22837a0
    static const char * GetPropertySql();
    // XP2 declaration 0x2283830
    static void AssignProperty(GameCore::Definition::BarbarianTribe * barbarianTribe, GameCore::Definition::BarbarianTribeNameReferenceCollection && tribeNames);
};

inline const char * BarbarianTribeTribeNamesPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from BarbarianTribeNames as T1 "
           "inner join BarbarianTribes as T2 on T2.TribeType = T1.TribeType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}

inline void BarbarianTribeTribeNamesPropertyBuilder::AssignProperty(BarbarianTribe * barbarianTribe, BarbarianTribeNameReferenceCollection && tribeNames) {
    barbarianTribe->SetTribeNames(std::move(tribeNames));
}

// Linux XP2 RVA 0x21e9a90
void BarbarianTribe::SetRequiredResource(const char * requiredResource) {
    if (requiredResource) m_RequiredResource = requiredResource;
    else m_RequiredResource.Clear();
}

// Linux XP2 RVA 0x21e9b60
void BarbarianTribe::SetSupportTag(const char * supportTag) {
    if (supportTag) m_SupportTag = supportTag;
    else m_SupportTag.Clear();
}

// Linux XP2 RVA 0x231ad30
const char * BarbarianTribe::GetTypeName() const {
    return m_TribeType.c_str();
}

// Linux XP2 RVA 0x2278790
// Linux XP2 RVA 0x2278840

// Linux XP2 RVA 0x21e9c10
GameCore::Definition::BarbarianTribe * BarbarianTribeCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2221f40
    auto* row = new BarbarianTribe();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetCityAttackBoldness(query->GetInt(1));
    row->SetCityAttackOperation(query->GetText(2));
    row->SetDefenderTag(query->GetText(3));
    row->SetIsIsCoastal(query->GetBool(4));
    row->SetMeleeTag(query->GetText(5));
    if (query->ColumnType(6) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetName(nullptr);
    } else {
        row->SetName(query->GetText(6));
    }
    row->SetPercentRangedUnits(query->GetInt(7));
    row->SetRaidingBehaviorTree(query->GetText(8));
    row->SetRaidingBoldness(query->GetInt(9));
    row->SetRangedTag(query->GetText(10));
    if (query->ColumnType(11) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetRequiredResource(nullptr);
    } else {
        row->SetRequiredResource(query->GetText(11));
    }
    row->SetResourceRange(query->GetInt(12));
    row->SetScoutingBehaviorTree(query->GetText(13));
    row->SetScoutTag(query->GetText(14));
    row->SetSiegeTag(query->GetText(15));
    if (query->ColumnType(16) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetSupportTag(nullptr);
    } else {
        row->SetSupportTag(query->GetText(16));
    }
    row->SetTribeType(query->GetText(17));
    row->SetTurnsToWarriorSpawn(query->GetInt(18));
    return row;
}

// Linux XP2 RVA 0x21e9f40
void ResolveReferences_BarbarianTribeAttackCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::BarbarianTribeCollection & rows, const GameCore::Definition::BarbarianAttackForceCollection & targets) {
    BarbarianTribeAttackCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21e9f50
void ResolveReferences_BarbarianTribeRequiredResourceReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::BarbarianTribeCollection & rows, const GameCore::Definition::ResourceCollection & targets) {
    BarbarianTribeRequiredResourceReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21e9f60
void ResolveReferences_BarbarianTribeTribeNames(::Database::IDatabaseConnection1 * db, GameCore::Definition::BarbarianTribeCollection & rows, const GameCore::Definition::BarbarianTribeNameCollection & targets) {
    BarbarianTribeTribeNamesPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21e9990
void BarbarianTribe::SetCityAttackOperation(const char * cityAttackOperation) {
    if (cityAttackOperation) m_CityAttackOperation = cityAttackOperation;
    else m_CityAttackOperation.Empty();
}

// Linux XP2 RVA 0x21e99b0
void BarbarianTribe::SetDefenderTag(const char * defenderTag) {
    if (defenderTag) m_DefenderTag = defenderTag;
    else m_DefenderTag.Empty();
}

// Linux XP2 RVA 0x21e99d0
void BarbarianTribe::SetMeleeTag(const char * meleeTag) {
    if (meleeTag) m_MeleeTag = meleeTag;
    else m_MeleeTag.Empty();
}

// Linux XP2 RVA 0x21e99f0
void BarbarianTribe::SetName(const char * name) {
    if (name) m_Name = name;
    else m_Name.Clear();
}

// Linux XP2 RVA 0x21e9a50
void BarbarianTribe::SetRaidingBehaviorTree(const char * raidingBehaviorTree) {
    if (raidingBehaviorTree) m_RaidingBehaviorTree = raidingBehaviorTree;
    else m_RaidingBehaviorTree.Empty();
}

// Linux XP2 RVA 0x21e9a70
void BarbarianTribe::SetRangedTag(const char * rangedTag) {
    if (rangedTag) m_RangedTag = rangedTag;
    else m_RangedTag.Empty();
}

// Linux XP2 RVA 0x21e9b00
void BarbarianTribe::SetScoutingBehaviorTree(const char * scoutingBehaviorTree) {
    if (scoutingBehaviorTree) m_ScoutingBehaviorTree = scoutingBehaviorTree;
    else m_ScoutingBehaviorTree.Empty();
}

// Linux XP2 RVA 0x21e9b20
void BarbarianTribe::SetScoutTag(const char * scoutTag) {
    if (scoutTag) m_ScoutTag = scoutTag;
    else m_ScoutTag.Empty();
}

// Linux XP2 RVA 0x21e9b40
void BarbarianTribe::SetSiegeTag(const char * siegeTag) {
    if (siegeTag) m_SiegeTag = siegeTag;
    else m_SiegeTag.Empty();
}

// Linux XP2 RVA 0x21e9bd0
void BarbarianTribe::SetTribeType(const char * tribeType) {
    if (tribeType) {
        m_TribeType = tribeType;
        m_TribeTypeHash = GameCore::Utilities::MakeHash(tribeType);
    } else {
        m_TribeType.Empty();
        m_TribeTypeHash = 0;
    }
}

// Linux XP2 RVA 0x21e9f20
const char * BarbarianTribeCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from BarbarianTribes";
}

// Linux XP2 RVA 0x21e9f30
const char * BarbarianTribeCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, CityAttackBoldness, CityAttackOperation, DefenderTag, IsCoastal, MeleeTag, Name, "
           "PercentRangedUnits, RaidingBehaviorTree, RaidingBoldness, RangedTag, RequiredResource, "
           "ResourceRange, ScoutingBehaviorTree, ScoutTag, SiegeTag, SupportTag, TribeType, TurnsToWarriorSpawn "
           "FROM BarbarianTribes ORDER BY rowid";
}

} // namespace GameCore::Definition
