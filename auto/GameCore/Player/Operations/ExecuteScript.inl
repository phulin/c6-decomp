#pragma once
#include "GameCore/Player/Operations/ExecuteScript.hpp"
namespace GameCore::Player::Operations {
inline ExecuteScript::ExecuteScript() {
    m_eOperationType = Types::TypeHash::EXECUTE_SCRIPT;
}
}
