#include "Civ6/Src/GameCore/Shared/ToString_Helpers.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Core/Lua/Lua_Utility.h"
#include "Civ6/Src/GameCore/Core/Lua/Lua_DynamicPropertiesHelpers.h"
#include "Civ6/Src/GameCore/Core/Lua/Lua_IAutoplayManager.h"
#include "Civ6/Src/GameCore/Core/Common/Autoplay_Manager.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "Civ6/Src/GameCore/Shared/Lua_MethodWrapper.h"
#include "Civ6/Src/GameCore/Shared/Lua_StaticInstance.h"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2ca0510
void IAutoplayManager::RegisterMembers(lua_State * L) {
    RegisterMethod(L, lSetTurns, "SetTurns");
    RegisterMethod(L, lGetTurns, "GetTurns");
    RegisterMethod(L, lSetReturnAsPlayer, "SetReturnAsPlayer");
    RegisterMethod(L, lGetReturnAsPlayer, "GetReturnAsPlayer");
    RegisterMethod(L, lSetObserveAsPlayer, "SetObserveAsPlayer");
    RegisterMethod(L, lGetObserveAsPlayer, "GetObserveAsPlayer");
    RegisterMethod(L, lSetDisableAssertsForAutoplay, "SetDisableAssertsForAutoplay");
    RegisterMethod(L, lGetDisableAssertsForAutoplay, "GetDisableAssertsForAutoplay");
    RegisterMethod(L, lSetActive, "SetActive");
    RegisterMethod(L, lIsActive, "IsActive");
}

// Linux XP2 RVA 0x2ca0710
int32 IAutoplayManager::lGetDisableAssertsForAutoplay(lua_State * L) {
    lua_pushboolean(L, GameCore::Game::Autoplay::Manager::GetDisableAssertsForAutoplay());
    return 1;
}

// Linux XP2 RVA 0x2ca0610
int32 IAutoplayManager::lGetTurns(lua_State * L) {
    lua_pushinteger(L, GameCore::Game::Autoplay::Manager::GetTurns());
    return 1;
}

// Linux XP2 RVA 0x2ca0750
int32 IAutoplayManager::lIsActive(lua_State * L) {
    lua_pushboolean(L, GameCore::Game::Autoplay::Manager::IsActive());
    return 1;
}

// Linux XP2 RVA 0x2ca0730
int32 IAutoplayManager::lSetActive(lua_State * L) {
    GameCore::Game::Autoplay::Manager::SetActive(lua_toboolean(L, 1));
    return 0;
}

// Linux XP2 RVA 0x2ca06f0
int32 IAutoplayManager::lSetDisableAssertsForAutoplay(lua_State * L) {
    GameCore::Game::Autoplay::Manager::SetDisableAssertsForAutoplay(lua_toboolean(L, 1));
    return 0;
}

// Linux XP2 RVA 0x2ca05f0
int32 IAutoplayManager::lSetTurns(lua_State * L) {
    GameCore::Game::Autoplay::Manager::SetTurns(lua_tointeger(L, 1));
    return 0;
}

// Linux XP2 RVA 0x2ca06d0
int32 IAutoplayManager::lGetObserveAsPlayer(lua_State * L) {
    lua_pushinteger(L, static_cast<int>(GameCore::Game::Autoplay::Manager::GetObserveAsPlayer()));
    return 1;
}

// Linux XP2 RVA 0x2ca0660
int32 IAutoplayManager::lGetReturnAsPlayer(lua_State * L) {
    lua_pushinteger(L, static_cast<int>(GameCore::Game::Autoplay::Manager::GetReturnAsPlayer()));
    return 1;
}

// Linux XP2 RVA 0x2ca0630
int32 IAutoplayManager::lSetReturnAsPlayer(lua_State * L) {
    auto* playerInstance = GameCore::Lua::Utility::GetPlayerInstance(L, 1);
    GameCore::Game::Autoplay::Manager::SetReturnAsPlayer((playerInstance ? playerInstance->GetID() : static_cast<GameCore::PlayerTypes>(-1)));
    return 0;
}

// Linux XP2 RVA 0x2ca0680
int32 IAutoplayManager::lSetObserveAsPlayer(lua_State * L) {
    auto* playerInstance = GameCore::Lua::Utility::GetPlayerInstance(L, 1);
    if (playerInstance) {
        GameCore::Game::Autoplay::Manager::SetObserveAsPlayer(playerInstance->GetID());
    } else if (lua_tointeger(L, 1) == 1000) {
        GameCore::Game::Autoplay::Manager::SetObserveAsPlayer(static_cast<GameCore::PlayerTypes>(1000));
    } else {
        GameCore::Game::Autoplay::Manager::SetObserveAsPlayer(static_cast<GameCore::PlayerTypes>(-1));
    }
    return 0;
}

} // namespace GameCore::Lua
