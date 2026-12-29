#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Reconstruction/inc/GameCore/Functions.hpp"
#include "Reconstruction/inc/GameCore/Lua/Utility/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_IPlayerEras.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Eras.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "Reconstruction/src/GameCore/Lua/API.hpp"
#include "Civ6/Src/GameCore/Shared/Lua_ScopedInstance.parts/ScopedInstance.inl"
#include "au/GameCore/Lua/IPlayerEras.cpp.h"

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

} // namespace GameCore::Lua

namespace GameCore::Lua {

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

} // namespace GameCore::Lua
