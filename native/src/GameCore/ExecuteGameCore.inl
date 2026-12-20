#pragma once

#include "GameCore/Context/Globals.hpp"
#include "GameCore/Interfaces/IEngineUtility1.hpp"

namespace GameCore {

// Linux XP2 template GameCore.ExecuteGameCore
template<class T>
void ExecuteGameCore(T func) {
    Context::Globals::GetEngineUtility()->GetGameCoreLock();
    func();
    Context::Globals::GetEngineUtility()->ReleaseGameCoreLock();
}

} // namespace GameCore
