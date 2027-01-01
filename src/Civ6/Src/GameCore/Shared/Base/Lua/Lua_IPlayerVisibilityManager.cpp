#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_IUnit.h"
#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_IPlayerVisibility.h"
#include "Civ6/Src/GameCore/Shared/Lua_ScopedInstance.h"
#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_IPlayer.h"
#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_IPlayerVisibilityManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Manager.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_RandomEvents.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Continent.h"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Sight.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/Shared/Lua_MethodWrapper.h"
#include "Civ6/Src/GameCore/Shared/Lua_StaticInstance.h"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"
#include "CivTech/Libs/Types/Types_Array.h"
#include "CivTech/Libs/Types/Types_Vector.h"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2cdf280
void IPlayerVisibilityManager::RegisterMembers(lua_State * L) {
    RegisterMethod(L, lGetPlayerVisibility, "GetPlayerVisibility");
    RegisterMethod(L, lIsVisibleToNonOwner, "IsVisibleToNonOwner");
}

// Linux XP2 RVA 0x2cdf2b0
int32 IPlayerVisibilityManager::lGetPlayerVisibility(lua_State * L) {
    GameCore::Lua::IPlayerVisibility::Push(L, &GameCore::Lua::IPlayer::GetPlayerReference(GameCore::Lua::IPlayer::GetPlayerID(L, 1)));
    return 1;
}

// Linux XP2 RVA 0x2cdf2e0
int32 IPlayerVisibilityManager::lIsVisibleToNonOwner(lua_State * L) {
    auto* instance = GameCore::Lua::IUnit::GetInstance(L, 2, true);
    bool bVisible = true;
    if (instance) bVisible = GetInstance(L, 1)->IsVisibleToNonOwner(instance);
    lua_pushboolean(L, bVisible);
    return 1;
}

// Linux XP2 RVA 0x2cdf270
GameCore::Map::Player::Visibility::Manager * IPlayerVisibilityManager::GetInstance(lua_State * arg1, int arg2) {
    return &GameCore::Map::Player::Visibility::Manager::GetInstance();
}

} // namespace GameCore::Lua
