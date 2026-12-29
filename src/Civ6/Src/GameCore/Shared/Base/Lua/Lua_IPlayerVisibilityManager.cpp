#include "Reconstruction/inc/GameCore/Map/Player/Visibility/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_IUnit.h"
#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_IPlayerVisibility.h"
#include "Reconstruction/inc/GameCore/Lua/Functions.hpp"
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
#include "Civ6/Src/GameCore/Shared/Lua_MethodWrapper.inl"
#include "Civ6/Src/GameCore/Shared/Lua_StaticInstance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Manager.parts/VisibilityUpdates.inl"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.parts/StaticHeapAllocator.inl"
#include "CivTech/Libs/Types/Types_Array.parts/ArrayWrapper.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Default.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/LinearBlock.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorLifetime.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorAt.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorCapacity.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Manager.parts/Manager.auto.inl"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2cdf280
void IPlayerVisibilityManager::RegisterMembers(lua_State * L) {
    RegisterMethod(L, lGetPlayerVisibility, "GetPlayerVisibility");
    RegisterMethod(L, lIsVisibleToNonOwner, "IsVisibleToNonOwner");
}

} // namespace GameCore::Lua

namespace GameCore::Lua {

// Linux XP2 RVA 0x2cdf2b0
int32 IPlayerVisibilityManager::lGetPlayerVisibility(lua_State * L) {
    GameCore::Lua::IPlayerVisibility::Push(L, &GameCore::Lua::IPlayer::GetPlayerReference(GameCore::Lua::IPlayer::GetPlayerID(L, 1)));
    return 1;
}

} // namespace GameCore::Lua

namespace GameCore::Lua {

// Linux XP2 RVA 0x2cdf2e0
int32 IPlayerVisibilityManager::lIsVisibleToNonOwner(lua_State * L) {
    auto* instance = GameCore::Lua::IUnit::GetInstance(L, 2, true);
    lua_pushboolean(L, !instance || GetInstance(L, 1)->IsVisibleToNonOwner(instance));
    return 1;
}

} // namespace GameCore::Lua

namespace GameCore::Lua {

// Linux XP2 RVA 0x2cdf270
GameCore::Map::Player::Visibility::Manager * IPlayerVisibilityManager::GetInstance(lua_State * arg1, int arg2) {
    return &GameCore::Map::Player::Visibility::Manager::GetInstance();
}

} // namespace GameCore::Lua
