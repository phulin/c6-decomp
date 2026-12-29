#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/Shared/Optional.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticVisibilitySource.parts/DiplomaticVisibilitySource.inl"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatPersonIndividual.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Trait.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatPersonIndividual.parts/GreatPersonIndividualReferences.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatPersonIndividual.parts/GreatPersonIndividualDistrict.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatPersonIndividual.parts/GreatPersonIndividual.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticVisibilitySource.parts/DiplomaticVisibilitySource.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatPersonIndividual.parts/GreatPersonIndividual.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticVisibilitySource.h"
#include "Reconstruction/inc/Libraries.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Reconstruction/inc/GameCore/Definition/Functions.hpp"
#include "Reconstruction/src/Database/IDatabaseConnection1.hpp"

namespace GameCore::Definition {

class DiplomaticVisibilitySourceGreatPersonIndividualReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::DiplomaticVisibilitySourceGreatPersonIndividualReferencePropertyBuilder> {
public:
    // XP2 declaration 0x228cc40
    static const char * GetPropertySql();
    // XP2 declaration 0x228ccd0
    static void AssignProperty(GameCore::Definition::DiplomaticVisibilitySource * diplomaticVisibilitySource, const GameCore::Definition::GreatPersonIndividual * greatPersonIndividualReference);
};

inline const char * DiplomaticVisibilitySourceGreatPersonIndividualReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from GreatPersonIndividuals as T1 "
           "inner join DiplomaticVisibilitySources as T2 on T2.GreatPersonIndividualType = T1.GreatPersonIndividualType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void DiplomaticVisibilitySourceGreatPersonIndividualReferencePropertyBuilder::AssignProperty(GameCore::Definition::DiplomaticVisibilitySource * row, const GameCore::Definition::GreatPersonIndividual * value) {
    row->SetGreatPersonIndividualReference(value);
}

class DiplomaticVisibilitySourcePrereqTechReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::DiplomaticVisibilitySourcePrereqTechReferencePropertyBuilder> {
public:
    // XP2 declaration 0x228cd00
    static const char * GetPropertySql();
    // XP2 declaration 0x228cd10
    static void AssignProperty(GameCore::Definition::DiplomaticVisibilitySource * diplomaticVisibilitySource, const GameCore::Definition::Technology * prereqTechReference);
};

inline const char * DiplomaticVisibilitySourcePrereqTechReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Technologies as T1 "
           "inner join DiplomaticVisibilitySources as T2 on T2.PrereqTech = T1.TechnologyType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void DiplomaticVisibilitySourcePrereqTechReferencePropertyBuilder::AssignProperty(GameCore::Definition::DiplomaticVisibilitySource * row, const GameCore::Definition::Technology * value) {
    row->SetPrereqTechReference(value);
}

class DiplomaticVisibilitySourceTraitReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::DiplomaticVisibilitySourceTraitReferencePropertyBuilder> {
public:
    // XP2 declaration 0x228cd30
    static const char * GetPropertySql();
    // XP2 declaration 0x228cd40
    static void AssignProperty(GameCore::Definition::DiplomaticVisibilitySource * diplomaticVisibilitySource, const GameCore::Definition::Trait * traitReference);
};

inline const char * DiplomaticVisibilitySourceTraitReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Traits as T1 "
           "inner join DiplomaticVisibilitySources as T2 on T2.TraitType = T1.TraitType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void DiplomaticVisibilitySourceTraitReferencePropertyBuilder::AssignProperty(GameCore::Definition::DiplomaticVisibilitySource * row, const GameCore::Definition::Trait * value) {
    row->SetTraitReference(value);
}

// Linux XP2 RVA 0x21f4020
void DiplomaticVisibilitySource::SetGreatPersonIndividualType(const char * greatPersonIndividualType) {
    if (greatPersonIndividualType) m_GreatPersonIndividualType = greatPersonIndividualType;
    else m_GreatPersonIndividualType.Clear();
}

// Linux XP2 RVA 0x21f4080
void DiplomaticVisibilitySource::SetPrereqTech(const char * prereqTech) {
    if (prereqTech) m_PrereqTech = prereqTech;
    else m_PrereqTech.Clear();
}

// Linux XP2 RVA 0x21f40e0
void DiplomaticVisibilitySource::SetTraitType(const char * traitType) {
    if (traitType) m_TraitType = traitType;
    else m_TraitType.Clear();
}

// Linux XP2 RVA 0x231b9a0
const char * DiplomaticVisibilitySource::GetTypeName() const { return m_VisibilitySourceType.c_str(); }

// Linux XP2 RVA 0x21f4180
GameCore::Definition::DiplomaticVisibilitySource * DiplomaticVisibilitySourceCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x222db90
    auto* row = new DiplomaticVisibilitySource();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetActionDescription(query->GetText(1));
    row->SetIsAlly(query->GetBool(2));
    row->SetIsDelegate(query->GetBool(3));
    row->SetDescription(query->GetText(4));
    row->SetIsFromCitizen(query->GetBool(5));
    row->SetGossipString(query->GetText(6));
    if (query->ColumnType(7) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetGreatPersonIndividualType(nullptr);
    } else {
        row->SetGreatPersonIndividualType(query->GetText(7));
    }
    row->SetLevelRequired(query->GetInt(8));
    if (query->ColumnType(9) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetPrereqTech(nullptr);
    } else {
        row->SetPrereqTech(query->GetText(9));
    }
    row->SetIsSpy(query->GetBool(10));
    row->SetIsTrader(query->GetBool(11));
    if (query->ColumnType(12) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetTraitType(nullptr);
    } else {
        row->SetTraitType(query->GetText(12));
    }
    row->SetVisibilitySourceType(query->GetText(13));
    return row;
}

// Linux XP2 RVA 0x21f43f0
void ResolveReferences_DiplomaticVisibilitySourceGreatPersonIndividualReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::DiplomaticVisibilitySourceCollection & rows, const GameCore::Definition::GreatPersonIndividualCollection & targets) {
    DiplomaticVisibilitySourceGreatPersonIndividualReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21f4400
void ResolveReferences_DiplomaticVisibilitySourcePrereqTechReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::DiplomaticVisibilitySourceCollection & rows, const GameCore::Definition::TechnologyCollection & targets) {
    DiplomaticVisibilitySourcePrereqTechReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21f4410
void ResolveReferences_DiplomaticVisibilitySourceTraitReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::DiplomaticVisibilitySourceCollection & rows, const GameCore::Definition::TraitCollection & targets) {
    DiplomaticVisibilitySourceTraitReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21f3fc0
void DiplomaticVisibilitySource::SetActionDescription(const char * actionDescription) {
    if (actionDescription) {
        m_ActionDescription = actionDescription;
    } else {
        m_ActionDescription.Empty();
    }
}

// Linux XP2 RVA 0x21f3fe0
void DiplomaticVisibilitySource::SetDescription(const char * description) {
    if (description) {
        m_Description = description;
    } else {
        m_Description.Empty();
    }
}

// Linux XP2 RVA 0x21f4000
void DiplomaticVisibilitySource::SetGossipString(const char * gossipString) {
    if (gossipString) {
        m_GossipString = gossipString;
    } else {
        m_GossipString.Empty();
    }
}

// Linux XP2 RVA 0x21f4140
void DiplomaticVisibilitySource::SetVisibilitySourceType(const char * visibilitySourceType) {
    if (visibilitySourceType) {
        m_VisibilitySourceType = visibilitySourceType;
        m_VisibilitySourceTypeHash = GameCore::Utilities::MakeHash(visibilitySourceType);
    } else {
        m_VisibilitySourceType.Empty();
        m_VisibilitySourceTypeHash = 0;
    }
}

// Linux XP2 RVA 0x21f43d0
const char * DiplomaticVisibilitySourceCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from DiplomaticVisibilitySources";
}

// Linux XP2 RVA 0x21f43e0
const char * DiplomaticVisibilitySourceCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, ActionDescription, Ally, Delegate, Description, FromCitizen, GossipString, "
           "GreatPersonIndividualType, LevelRequired, PrereqTech, Spy, Trader, TraitType, VisibilitySourceType "
           "FROM DiplomaticVisibilitySources ORDER BY rowid";
}

} // namespace GameCore::Definition
