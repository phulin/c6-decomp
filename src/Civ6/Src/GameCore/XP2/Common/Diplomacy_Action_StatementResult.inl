#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Action_StatementResult.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
namespace GameCore::Diplomacy::Action {
inline StatementResult::StatementResult(Types::Type eType)
    : Instance(eType) {}
}
