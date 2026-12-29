#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "Civ6/Src/GameCore/Shared/Optional.inl"
#include <utility>
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Leader.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civilization.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AgendaPreferredLeader.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Trait.h"
#include "Reconstruction/inc/Libraries.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Reconstruction/inc/GameCore/Definition/Functions.hpp"
#include "Reconstruction/src/Database/IDatabaseConnection1.hpp"

namespace GameCore::Definition {

class LeaderCivilizationCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::LeaderCivilizationCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Civilization> > {
public:
    // XP2 declaration 0x2299040
    static const char * GetPropertySql();
    // XP2 declaration 0x22990f0
    static void AssignProperty(GameCore::Definition::Leader * leader, GameCore::Definition::CivilizationReferenceCollection && civilizationCollection);
};

inline const char * LeaderCivilizationCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Civilizations as T1 "
           "inner join CivilizationLeaders as T2 on T2.CivilizationType = T1.CivilizationType "
           "inner join Leaders as T3 on T3.LeaderType = T2.LeaderType "
           "where T3.rowid = ? ORDER BY T1.rowid ASC";
}

inline void LeaderCivilizationCollectionPropertyBuilder::AssignProperty(Leader * leader, CivilizationReferenceCollection && civilizationCollection) {
    leader->SetCivilizationCollection(std::move(civilizationCollection));
}

class LeaderInheritLeaderReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::LeaderInheritLeaderReferencePropertyBuilder> {
public:
    // XP2 declaration 0x22993d0
    static const char * GetPropertySql();
    // XP2 declaration 0x22993e0
    static void AssignProperty(GameCore::Definition::Leader * leader, const GameCore::Definition::Leader * inheritLeaderReference);
};

inline const char * LeaderInheritLeaderReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Leaders as T1 "
           "inner join Leaders as T2 on T2.InheritFrom = T1.LeaderType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void LeaderInheritLeaderReferencePropertyBuilder::AssignProperty(GameCore::Definition::Leader * row, const GameCore::Definition::Leader * value) {
    row->SetInheritLeaderReference(value);
}

class LeaderPreferredAgendaCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::LeaderPreferredAgendaCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::AgendaPreferredLeader> > {
public:
    // XP2 declaration 0x2299400
    static const char * GetPropertySql();
    // XP2 declaration 0x2299490
    static void AssignProperty(GameCore::Definition::Leader * leader, GameCore::Definition::AgendaPreferredLeaderReferenceCollection && preferredAgendaCollection);
};

inline const char * LeaderPreferredAgendaCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from AgendaPreferredLeaders as T1 "
           "inner join Leaders as T2 on T2.LeaderType = T1.LeaderType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}

inline void LeaderPreferredAgendaCollectionPropertyBuilder::AssignProperty(Leader * leader, AgendaPreferredLeaderReferenceCollection && preferredAgendaCollection) {
    leader->SetPreferredAgendaCollection(std::move(preferredAgendaCollection));
}

class LeaderReligionCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::LeaderReligionCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Religion> > {
public:
    // XP2 declaration 0x2299770
    static const char * GetPropertySql();
    // XP2 declaration 0x2299780
    static void AssignProperty(GameCore::Definition::Leader * leader, GameCore::Definition::ReligionReferenceCollection && religionCollection);
};

inline const char * LeaderReligionCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Religions as T1 "
           "inner join FavoredReligions as T2 on T2.ReligionType = T1.ReligionType "
           "inner join Leaders as T3 on T3.LeaderType = T2.LeaderType "
           "where T3.rowid = ? ORDER BY T1.rowid ASC";
}

inline void LeaderReligionCollectionPropertyBuilder::AssignProperty(Leader * leader, ReligionReferenceCollection && religionCollection) {
    leader->SetReligionCollection(std::move(religionCollection));
}

class LeaderTraitCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::LeaderTraitCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Trait> > {
public:
    // XP2 declaration 0x22997a0
    static const char * GetPropertySql();
    // XP2 declaration 0x22997b0
    static void AssignProperty(GameCore::Definition::Leader * leader, GameCore::Definition::TraitReferenceCollection && traitCollection);
};

inline const char * LeaderTraitCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Traits as T1 "
           "inner join LeaderTraits as T2 on T2.TraitType = T1.TraitType "
           "inner join Leaders as T3 on T3.LeaderType = T2.LeaderType "
           "where T3.rowid = ? ORDER BY T1.rowid ASC";
}

inline void LeaderTraitCollectionPropertyBuilder::AssignProperty(Leader * leader, TraitReferenceCollection && traitCollection) {
    leader->SetTraitCollection(std::move(traitCollection));
}

// Linux XP2 RVA 0x2201350
void Leader::SetInheritFrom(const char * inheritFrom) {
    if (inheritFrom) m_InheritFrom = inheritFrom;
    else m_InheritFrom.Clear();
}

// Linux XP2 RVA 0x2201410
void Leader::SetOperationList(const char * operationList) {
    if (operationList) m_OperationList = operationList;
    else m_OperationList.Clear();
}

// Linux XP2 RVA 0x227db30
// Linux XP2 RVA 0x227dbb0

// Linux XP2 RVA 0x2201490
GameCore::Definition::Leader * LeaderCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x223d960
    auto* row = new Leader();
    row->SetDatabaseRowId(query->GetInt(0));
    if (query->ColumnType(1) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetInheritFrom(nullptr);
    } else {
        row->SetInheritFrom(query->GetText(1));
    }
    row->SetIsIsBarbarianLeader(query->GetBool(2));
    row->SetLeaderType(query->GetText(3));
    row->SetName(query->GetText(4));
    if (query->ColumnType(5) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetOperationList(nullptr);
    } else {
        row->SetOperationList(query->GetText(5));
    }
    row->SetSameSexPercentage(query->GetInt(6));
    row->SetSceneLayers(query->GetInt(7));
    row->SetSex(query->GetText(8));
    return row;
}

// Linux XP2 RVA 0x2201660
void ResolveReferences_LeaderCivilizationCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::LeaderCollection & rows, const GameCore::Definition::CivilizationCollection & targets) {
    LeaderCivilizationCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2201670
void ResolveReferences_LeaderInheritLeaderReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::LeaderCollection & rows, const GameCore::Definition::LeaderCollection & targets) {
    LeaderInheritLeaderReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2201680
void ResolveReferences_LeaderPreferredAgendaCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::LeaderCollection & rows, const GameCore::Definition::AgendaPreferredLeaderCollection & targets) {
    LeaderPreferredAgendaCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2201690
void ResolveReferences_LeaderReligionCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::LeaderCollection & rows, const GameCore::Definition::ReligionCollection & targets) {
    LeaderReligionCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x22016a0
void ResolveReferences_LeaderTraitCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::LeaderCollection & rows, const GameCore::Definition::TraitCollection & targets) {
    LeaderTraitCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}

} // namespace GameCore::Definition

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Leader.parts/Leader.auto.inl"

namespace GameCore::Definition {

// Linux XP2 RVA 0x22013b0
void Leader::SetLeaderType(const char * leaderType) {
    if (leaderType) {
        m_LeaderType = leaderType;
        m_LeaderTypeHash = GameCore::Utilities::MakeHash(leaderType);
    } else {
        m_LeaderType.Empty();
        m_LeaderTypeHash = 0;
    }
}

// Linux XP2 RVA 0x22013f0
void Leader::SetName(const char * name) {
    if (name) m_Name = name;
    else m_Name.Empty();
}

// Linux XP2 RVA 0x2201470
void Leader::SetSex(const char * sex) {
    if (sex) m_Sex = sex;
    else m_Sex.Empty();
}

// Linux XP2 RVA 0x2201640
const char * LeaderCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Leaders";
}

// Linux XP2 RVA 0x2201650
const char * LeaderCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, InheritFrom, IsBarbarianLeader, LeaderType, Name, OperationList, SameSexPercentage, "
           "SceneLayers, Sex FROM Leaders ORDER BY rowid";
}

} // namespace GameCore::Definition
