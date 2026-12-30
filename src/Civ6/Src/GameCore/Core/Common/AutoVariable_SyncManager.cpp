#include "Civ6/Src/GameCore/Shared/ToString_Helpers.h"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_IUtility.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Continent.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Types.h"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"
#include "Civ6/Src/GameCore/Shared/Reflection_BaseInstance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Events.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Interfaces.h"

namespace AutoVariable {

// Linux XP2 RVA 0x2824770
FGameSyncInterface* GetSyncManager() {
    return GameCore::Context::Globals::GetEngineUtility()->GetGameSyncManager();
}

} // namespace AutoVariable
