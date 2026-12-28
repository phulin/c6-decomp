#pragma once
#include "GameCore/Scripting/Manager.hpp"
namespace GameCore::Scripting {
inline Manager::~Manager() { Uninitialize(); }
}
inline void GameCore::Scripting::Manager::StartupGame() {
}
