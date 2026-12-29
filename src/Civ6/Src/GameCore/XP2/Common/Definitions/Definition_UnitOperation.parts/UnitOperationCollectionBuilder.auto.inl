#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitOperation.h"
namespace GameCore::Definition {
inline const char * UnitOperationCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from UnitOperations";
}
}
namespace GameCore::Definition {
inline const char * UnitOperationCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, BaseProbability, CategoryInUI, Description, DisabledHelp, EnemyLevelProbChange, "
           "EnemyProbChange, Help, HoldCycling, HotkeyId, Icon, InterfaceMode, LevelProbChange, Offensive, "
           "OperationType, PrereqCivic, PrereqTech, Sound, TargetDistrict, Turns, VisibleInUI FROM "
           "UnitOperations ORDER BY rowid";
}
}
