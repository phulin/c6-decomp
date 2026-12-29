#pragma once
#include "Civ6/Src/GameCore/Core/Common/Player_Operations_ExecuteScript.h"
namespace GameCore::Player::Operations {
inline ExecuteScript::ExecuteScript() {
    m_eOperationType = Types::TypeHash::EXECUTE_SCRIPT;
}
}
