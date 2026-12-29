#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include <utility>
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticTrigger.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticTrigger.parts/DiplomaticTrigger.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticState.h"
#include "Reconstruction/inc/Libraries.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
#include "Reconstruction/inc/GameCore/Definition/Functions.hpp"
#include "Reconstruction/src/Database/IDatabaseConnection1.hpp"

namespace GameCore::Definition {

class DiplomaticTriggerRequiredStateCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::DiplomaticTriggerRequiredStateCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::DiplomaticState> > {
public:
    // XP2 declaration 0x228ca40
    static const char * GetPropertySql();
    // XP2 declaration 0x228ca80
    static void AssignProperty(GameCore::Definition::DiplomaticTrigger * diplomaticTrigger, GameCore::Definition::DiplomaticStateReferenceCollection && requiredStateCollection);
};

inline const char * DiplomaticTriggerRequiredStateCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from DiplomaticStates as T1 "
           "inner join DiplomaticTriggers_RequiredStates as T2 on T2.RequiredState = T1.StateType "
           "inner join DiplomaticTriggers as T3 on T3.TriggerType = T2.TriggerType "
           "where T3.rowid = ? ORDER BY T1.rowid ASC";
}

inline void DiplomaticTriggerRequiredStateCollectionPropertyBuilder::AssignProperty(DiplomaticTrigger * diplomaticTrigger, DiplomaticStateReferenceCollection && requiredStateCollection) {
    diplomaticTrigger->SetRequiredStateCollection(std::move(requiredStateCollection));
}

// Linux XP2 RVA 0x231b940
const char * DiplomaticTrigger::GetTypeName() const {
    return m_TriggerType.c_str();
}

// Linux XP2 RVA 0x21f3c40
GameCore::Definition::DiplomaticTrigger * DiplomaticTriggerCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x222d3f0
    auto* row = new DiplomaticTrigger();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetTriggerType(query->GetText(1));
    return row;
}

// Linux XP2 RVA 0x21f3ce0
void ResolveReferences_DiplomaticTriggerRequiredStateCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::DiplomaticTriggerCollection & rows, const GameCore::Definition::DiplomaticStateCollection & targets) {
    DiplomaticTriggerRequiredStateCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21f3c00
void DiplomaticTrigger::SetTriggerType(const char * triggerType) {
    if (triggerType) {
        m_TriggerType = triggerType;
        m_TriggerTypeHash = GameCore::Utilities::MakeHash(triggerType);
    } else {
        m_TriggerType.Empty();
        m_TriggerTypeHash = 0;
    }
}

// Linux XP2 RVA 0x21f3cc0
const char * DiplomaticTriggerCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from DiplomaticTriggers";
}

// Linux XP2 RVA 0x21f3cd0
const char * DiplomaticTriggerCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, TriggerType FROM DiplomaticTriggers ORDER BY rowid";
}

} // namespace GameCore::Definition
