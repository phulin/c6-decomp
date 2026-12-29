#include "CivTech/Libs/Lua/Lua_Types.parts/Table.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_GameCulture_Reflection.h"
#include "Reconstruction/inc/GameCore/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.parts/GreatPersonIndividualReference.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.parts/Districts.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/CityOperations/City_Operations_Build.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Lua_IGameCulture.h"
#include "CivTech/Libs/Lua/Lua_Types.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "Reconstruction/src/GameCore/Lua/API.hpp"
#include "Civ6/Src/GameCore/Shared/Lua_ScopedInstance.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Culture.parts/Culture.auto.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Lua_IGameCulture.inl"

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x278b370
void IGameCulture::PushMethods(lua_State* L, int t) {
    hks_pushnamedcclosure(L, lGetActiveCivicNodes, 0, "lGetActiveCivicNodes", 0);
    lua_setfield(L, t, "GetActiveCivicNodes");
}

// Linux XP2 RVA 0x278b3b0
int32 IGameCulture::lGetActiveCivicNodes(lua_State * L) {
    auto create = ::Lua::Table::Create(L, 0, 0);
    auto& activeCivicNodes = GetInstance(L, 1, true)->GetActiveCivicNodes();
    int i2 = 1;
    for (auto& value : activeCivicNodes) {
        create[i2] = ExposeCivicNode(L, value);
        ++i2;
    }
    create.Push();
    return 1;
}

// Linux XP2 RVA 0x278b500
void IGameCulture::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

} // namespace GameCore::Cache::Lua
