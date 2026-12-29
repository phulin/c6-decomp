#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_ICityCitizens.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Citizens.h"
#include "Civ6/Src/GameCore/Core/Common/CityCommands/City_Commands_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "Reconstruction/src/GameCore/Lua/API.hpp"
#include "Civ6/Src/GameCore/Shared/Lua_ScopedInstance.parts/ScopedInstance.inl"
#include "au/GameCore/Lua/ICityCitizens.cpp.h"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2ca4430
void ICityCitizens::PushMethods(lua_State* L, int t) {
    hks_pushnamedcclosure(L, lIsYieldFavored, 0, "lIsYieldFavored", 0);
    lua_setfield(L, t, "IsYieldFavored");
    hks_pushnamedcclosure(L, lIsYieldDisfavored, 0, "lIsYieldDisfavored", 0);
    lua_setfield(L, t, "IsYieldDisfavored");
    hks_pushnamedcclosure(L, lSetFavoredYield, 0, "lSetFavoredYield", 0);
    lua_setfield(L, t, "SetFavoredYield");
    hks_pushnamedcclosure(L, lSetDisfavoredYield, 0, "lSetDisfavoredYield", 0);
    lua_setfield(L, t, "SetDisfavoredYield");
}

} // namespace GameCore::Lua
