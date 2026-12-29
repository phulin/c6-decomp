#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Core/Lua/Lua_Utility.h"
#include "Civ6/Src/GameCore/Core/Lua/Lua_DynamicPropertiesHelpers.h"
#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_IPlayerEras.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Eras.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "CivTech/SDKSources/HavokScript/source/lua.h"
#include "Civ6/Src/GameCore/Shared/Lua_ScopedInstance.h"
#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_History_Moment.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.h"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"
#include "CivTech/Libs/Types/Types_FastDelegate.h"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"
#include "CivTech/Libs/Types/Types_Array.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Types/Types_Pair.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2cd9b20
void IPlayerEras::PushMethods(lua_State* L, int t) {
    hks_pushnamedcclosure(L, lGetEra, 0, "lGetEra", 0);
    lua_setfield(L, t, "GetEra");
    hks_pushnamedcclosure(L, lSetEra, 0, "lSetEra", 0);
    lua_setfield(L, t, "SetEra");
    hks_pushnamedcclosure(L, lSetStartingEra, 0, "lSetStartingEra", 0);
    lua_setfield(L, t, "SetStartingEra");
}

// Linux XP2 RVA 0x2cd9bb0
int32 IPlayerEras::lSetEra(lua_State * L) {
    auto* instance = GetInstance(L, 1, true);
    instance->SetEra(static_cast<GameCore::EraTypes>(GameCore::Lua::Utility::GetNumberOrHash(L, 2)));
    return 0;
}

// Linux XP2 RVA 0x2cd9bf0
int32 IPlayerEras::lSetStartingEra(lua_State * L) {
    auto* instance = GetInstance(L, 1, true);
    instance->SetStartingEra(static_cast<GameCore::EraTypes>(GameCore::Lua::Utility::GetNumberOrHash(L, 2)));
    return 0;
}

// Linux XP2 RVA 0x2cd9c30
void IPlayerEras::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

} // namespace GameCore::Lua
