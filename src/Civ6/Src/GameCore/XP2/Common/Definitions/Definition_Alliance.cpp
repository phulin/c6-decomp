#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "Civ6/Src/GameCore/Shared/Optional.inl"
#include <utility>
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Alliance.parts/Alliance.inl"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Alliance.parts/Alliance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Alliance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticAction.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticAction.parts/DiplomaticAction.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticAction.parts/DiplomaticAction.auto.inl"
#include "Reconstruction/inc/Libraries.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
#include "Reconstruction/inc/GameCore/Definition/Functions.hpp"
#include "Reconstruction/src/Database/IDatabaseConnection1.hpp"

namespace GameCore::Definition {

class AllianceActionCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::AllianceActionCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::DiplomaticAction> > {
public:
    // XP2 declaration 0x2282fa0
    static const char * GetPropertySql();
    // XP2 declaration 0x2283000
    static void AssignProperty(GameCore::Definition::Alliance * alliance, GameCore::Definition::DiplomaticActionReferenceCollection && actionCollection);
};

inline const char * AllianceActionCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from DiplomaticActions as T1 "
           "inner join DiplomaticActions_XP1 as T2 on T2.DiplomaticActionType = T1.DiplomaticActionType "
           "inner join Alliances as T3 on T3.AllianceType = T2.AllianceType "
           "where T3.rowid = ? ORDER BY T1.rowid ASC";
}

inline void AllianceActionCollectionPropertyBuilder::AssignProperty(Alliance * alliance, DiplomaticActionReferenceCollection && actionCollection) {
    alliance->SetActionCollection(std::move(actionCollection));
}

// Linux XP2 RVA 0x21e8dd0
void Alliance::SetAllianceType(const char * allianceType) {
    if (allianceType) {
        m_AllianceType = allianceType;
        m_AllianceTypeHash = GameCore::Utilities::MakeHash(allianceType);
    } else {
        m_AllianceType.Clear();
        m_AllianceTypeHash = 0;
    }
}

// Linux XP2 RVA 0x21e8e90
GameCore::Definition::Alliance * AllianceCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2221860
    auto* row = new Alliance();
    row->SetDatabaseRowId(query->GetInt(0));
    if (query->ColumnType(1) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetAllianceType(nullptr);
    } else {
        row->SetAllianceType(query->GetText(1));
    }
    row->SetDescription(query->GetText(2));
    row->SetName(query->GetText(3));
    return row;
}

// Linux XP2 RVA 0x21e8fa0
void ResolveReferences_AllianceActionCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::AllianceCollection & rows, const GameCore::Definition::DiplomaticActionCollection & targets) {
    AllianceActionCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21e8e50
void Alliance::SetDescription(const char * description) {
    if (description) {
        m_Description = description;
    } else {
        m_Description.Empty();
    }
}

// Linux XP2 RVA 0x21e8e70
void Alliance::SetName(const char * name) {
    if (name) {
        m_Name = name;
    } else {
        m_Name.Empty();
    }
}

// Linux XP2 RVA 0x21e8f80
const char * AllianceCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Alliances";
}

// Linux XP2 RVA 0x21e8f90
const char * AllianceCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, AllianceType, Description, Name FROM Alliances ORDER BY rowid";
}

} // namespace GameCore::Definition
