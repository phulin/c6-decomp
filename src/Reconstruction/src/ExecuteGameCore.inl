#pragma once

#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Reconstruction/src/GameCore/Interfaces/IEngineUtility1.hpp"

// Linux XP2 template GameCore.ExecuteGameCore
template<class T>
void ExecuteGameCore(T func) {
    GameCore::Context::Globals::GetEngineUtility()->GetGameCoreLock();
    func();
    GameCore::Context::Globals::GetEngineUtility()->ReleaseGameCoreLock();
}
