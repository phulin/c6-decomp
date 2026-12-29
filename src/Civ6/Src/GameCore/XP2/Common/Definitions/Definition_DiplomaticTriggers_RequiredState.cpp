#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticTriggers_RequiredState.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticState.h"
#include "au/GameCore/Definition/DiplomaticTriggers_RequiredState.cpp.h"
#include "au/GameCore/Definition/DiplomaticTriggers_RequiredStateCollectionBuilder.cpp.h"
#include "au/GameCore/Definition/DiplomaticTriggers_RequiredStateStateReferencePropertyBuilder.cpp.h"
#include "Reconstruction/inc/Libraries.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Reconstruction/inc/GameCore/Definition/Functions.hpp"
#include "Reconstruction/src/Database/IDatabaseConnection1.hpp"

namespace GameCore::Definition {

class DiplomaticTriggers_RequiredStateStateReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::DiplomaticTriggers_RequiredStateStateReferencePropertyBuilder> {
public:
    // XP2 declaration 0x228cbe0
    static const char * GetPropertySql();
    // XP2 declaration 0x228cc20
    static void AssignProperty(GameCore::Definition::DiplomaticTriggers_RequiredState * diplomaticTriggers_RequiredState, const GameCore::Definition::DiplomaticState * stateReference);
};

inline const char * DiplomaticTriggers_RequiredStateStateReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from DiplomaticStates as T1 "
           "inner join DiplomaticTriggers_RequiredStates as T2 on T2.RequiredState = T1.StateType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void DiplomaticTriggers_RequiredStateStateReferencePropertyBuilder::AssignProperty(GameCore::Definition::DiplomaticTriggers_RequiredState * row, const GameCore::Definition::DiplomaticState * value) {
    row->SetStateReference(value);
}

// Linux XP2 RVA 0x21f3ef0
GameCore::Definition::DiplomaticTriggers_RequiredState * DiplomaticTriggers_RequiredStateCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x222da20
    auto* row = new DiplomaticTriggers_RequiredState();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetRequiredState(query->GetText(1));
    row->SetTriggerType(query->GetText(2));
    return row;
}

// Linux XP2 RVA 0x21f3fb0
void ResolveReferences_DiplomaticTriggers_RequiredStateStateReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::DiplomaticTriggers_RequiredStateCollection & rows, const GameCore::Definition::DiplomaticStateCollection & targets) {
    DiplomaticTriggers_RequiredStateStateReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

} // namespace GameCore::Definition
