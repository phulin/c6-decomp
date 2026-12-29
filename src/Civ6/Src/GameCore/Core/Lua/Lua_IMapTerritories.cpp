#include "Reconstruction/inc/GameCore/Map/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Territory_Container.inl"
#include "Civ6/Src/GameCore/Core/Lua/Lua_IMapTerritory.h"
#include "Reconstruction/inc/GameCore/Lua/Functions.hpp"
#include "Reconstruction/inc/GameCore/Lua/Utility/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Lua/Lua_IMapTerritories.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Territory_Container.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.inl"
#include "Civ6/Src/GameCore/Shared/Lua_MethodWrapper.inl"
#include "Civ6/Src/GameCore/Shared/Lua_StaticInstance.inl"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2ccead0
void IMapTerritories::RegisterMembers(lua_State * L) {
    RegisterMethod(L, lMembers, "Members");
    RegisterMethod(L, lMembersAux, "MembersAux");
    RegisterMethod(L, lGetTerritory, "GetTerritory");
    RegisterMethod(L, lGetTerritoryAt, "GetTerritoryAt");
    RegisterMethod(L, lGetCount, "GetCount");
}

} // namespace GameCore::Lua

namespace GameCore::Lua {

// Linux XP2 RVA 0x2cceca0
int32 IMapTerritories::lGetCount(lua_State * L) {
    lua_pushinteger(L, GetInstance(L, 1)->GetCount());
    return 1;
}

// Linux XP2 RVA 0x2cceb40
int32 IMapTerritories::lMembers(lua_State * L) {
    hks_pushnamedcclosure(L, GameCore::Lua::IMapTerritories::lMembersAux, 0, "IMapTerritories::lMembersAux", 0);
    return 1;
}

} // namespace GameCore::Lua

namespace GameCore::Lua {

// Linux XP2 RVA 0x2ccebf0
int32 IMapTerritories::lGetTerritory(lua_State * L) {
    const auto value = lua_tointeger(L, 1);
    auto* instance = GetInstance(L, 1);
    auto* value2 = instance->Get(value);
    if (value2) {
        GameCore::Lua::IMapTerritory::Push(L, value2);
        return 1;
    }
    return 0;
}

} // namespace GameCore::Lua

namespace GameCore::Lua {

// Linux XP2 RVA 0x2ccec40
int32 IMapTerritories::lGetTerritoryAt(lua_State * L) {
    int intValue;
    if (GameCore::Lua::Utility::GetPlotIndex(L, &intValue, 1, 0, nullptr)) {
        auto* instance = GetInstance(L, 1);
        auto* atPlot = instance->GetAtPlot(intValue);
        if (atPlot) {
            GameCore::Lua::IMapTerritory::Push(L, const_cast<GameCore::Map::Territory::Instance *>(atPlot));
            return 1;
        }
        return 0;
    }
    return 0;
}

} // namespace GameCore::Lua

namespace GameCore::Lua {

// Linux XP2 RVA 0x2cceac0
GameCore::Map::Territory::Container * IMapTerritories::GetInstance(lua_State * arg1, int arg2) {
    return &GameCore::Map::Territory::Container::Edit();
}

} // namespace GameCore::Lua

#ifdef _MSC_VER

namespace GameCore::Lua {

int32 IMapTerritories::lMembersAux(lua_State* L) {
    const bool next = lua_type(L, 2) > 0;
    int index = next ? lua_tointeger(L, 2) : 0;
    auto& collection = *GetInstance(L, 1);
    auto* member = next ? collection.Next(&index, false) : collection.First(&index, false);
    if (!member) return 0;
    lua_pushinteger(L, index);
    IMapTerritory::Push(L, const_cast<Map::Territory::Instance*>(member));
    return 2;
}

} // namespace GameCore::Lua
#endif
