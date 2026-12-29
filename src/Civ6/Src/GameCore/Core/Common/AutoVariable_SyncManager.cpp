#include "Reconstruction/inc/AutoVariable/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Reconstruction/src/GameCore/Interfaces/IEngineUtility1.hpp"
#include "au/AutoVariable/Functions.cpp.h"

namespace AutoVariable {

// Linux XP2 RVA 0x2824770
FGameSyncInterface* GetSyncManager() {
    return GameCore::Context::Globals::GetEngineUtility()->GetGameSyncManager();
}

} // namespace AutoVariable
