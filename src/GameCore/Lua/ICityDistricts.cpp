#include "GameCore/PlotCoordDefault.inl"
#include "GameCore/PlotCoordXY.inl"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Functions.hpp"
#include "GameCore/Lua/Utility/Functions.hpp"
#include "GameCore/Lua/IDistrict.hpp"
#include "GameCore/Lua/Functions.hpp"
#include "GameCore/DistrictTypes.hpp"
#include "auto/GameCore/District/Instance.inl"
#include "auto/GameCore/Lua/IDistrict.inl"
#include "GameCore/PlayerTypes.hpp"
#include "GameCore/CityTransferTypes.hpp"
#include "GameCore/Lua/ICityDistricts.hpp"
#include "GameCore/City/Districts.hpp"
#include "lua_State.hpp"
#include "GameCore/Lua/API.hpp"
#include "GameCore/Lua/ScopedInstance.inl"
#include "au/GameCore/Lua/ICityDistricts.cpp.h"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2ca30b0
const char * ICityDistricts::GetTypeName() { return "CityDistricts"; }

// Linux XP2 RVA 0x2ca4c90
void ICityDistricts::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

// Linux XP2 RVA 0x2ca4720
void ICityDistricts::PushMethods(lua_State* L, int t) {
    hks_pushnamedcclosure(L, lGetPrereqDistrictPlotID, 0, "lGetPrereqDistrictPlotID", 0);
    lua_setfield(L, t, "GetPrereqDistrictPlotID");
    hks_pushnamedcclosure(L, lGetDistrictLocation, 0, "lGetDistrictLocation", 0);
    lua_setfield(L, t, "GetDistrictLocation");
    hks_pushnamedcclosure(L, lGetNumDistricts, 0, "lGetNumDistricts", 0);
    lua_setfield(L, t, "GetNumDistricts");
    hks_pushnamedcclosure(L, lGetNumDistrictsOfType, 0, "lGetNumDistrictsOfType", 0);
    lua_setfield(L, t, "GetNumDistrictsOfType");
    hks_pushnamedcclosure(L, lHasDistrict, 0, "lHasDistrict", 0);
    lua_setfield(L, t, "HasDistrict");
    hks_pushnamedcclosure(L, lGetDistrict, 0, "lGetDistrict", 0);
    lua_setfield(L, t, "GetDistrict");
    hks_pushnamedcclosure(L, lGetDistrictByType, 0, "lGetDistrictByType", 0);
    lua_setfield(L, t, "GetDistrictByType");
    hks_pushnamedcclosure(L, lGetDistrictByIndex, 0, "lGetDistrictByIndex", 0);
    lua_setfield(L, t, "GetDistrictByIndex");
    hks_pushnamedcclosure(L, lGetDistrictByID, 0, "lGetDistrictByID", 0);
    lua_setfield(L, t, "GetDistrictByID");
    hks_pushnamedcclosure(L, lGetDistrictAtLocation, 0, "lGetDistrictAtLocation", 0);
    lua_setfield(L, t, "GetDistrictAtLocation");
    hks_pushnamedcclosure(L, lRemoveDistrict, 0, "lRemoveDistrict", 0);
    lua_setfield(L, t, "RemoveDistrict");
    hks_pushnamedcclosure(L, lSetDistrictPillaged, 0, "lSetDistrictPillaged", 0);
    lua_setfield(L, t, "SetDistrictPillaged");
}

} // namespace GameCore::Lua

namespace GameCore::Lua {

// Linux XP2 RVA 0x2ca4cb0
int32 ICityDistricts::lGetNumDistricts(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::City::Districts::GetNumDistricts);
}

// Linux XP2 RVA 0x2ca4cc0
int32 ICityDistricts::lGetNumDistrictsOfType(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::City::Districts::GetNumDistrictsOfType);
}

// Linux XP2 RVA 0x2ca4ca0
int32 ICityDistricts::lGetPrereqDistrictPlotID(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::City::Districts::GetPrereqDistrictPlotID);
}

// Linux XP2 RVA 0x2ca4cd0
int32 ICityDistricts::lHasDistrict(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::City::Districts::HasDistrict);
}

} // namespace GameCore::Lua

namespace GameCore::Lua {

// Linux XP2 RVA 0x2ca49e0
int32 ICityDistricts::lGetDistrict(lua_State * L) {
    return lGetDistrictByType(L);
}

} // namespace GameCore::Lua

namespace GameCore::Lua {

// Linux XP2 RVA 0x2ca4ad0
int32 ICityDistricts::lGetDistrictByID(lua_State * L) {
    auto* instance = GetInstance(L, 1, true);
    GameCore::Lua::IDistrict::Push(L, instance->EditDistrictByID(lua_tointeger(L, 2)));
    return 1;
}

// Linux XP2 RVA 0x2ca4a80
int32 ICityDistricts::lGetDistrictByIndex(lua_State * L) {
    auto* instance = GetInstance(L, 1, true);
    GameCore::Lua::IDistrict::Push(L, instance->EditDistrictByIndex(lua_tointeger(L, 2)));
    return 1;
}

} // namespace GameCore::Lua

namespace GameCore::Lua {

// Linux XP2 RVA 0x2ca4b20
int32 ICityDistricts::lGetDistrictAtLocation(lua_State * L) {
    auto* instance = GetInstance(L, 1, true);
    GameCore::PlotCoord plotCoord;
    if (GameCore::Lua::Utility::GetPlotLocation(L, &plotCoord, 2, 0, nullptr)) {
        GameCore::Lua::IDistrict::Push(L, instance->EditDistrictAt(plotCoord));
        return 1;
    }
    return 1;
}

// Linux XP2 RVA 0x2ca49f0
int32 ICityDistricts::lGetDistrictByType(lua_State * L) {
    auto* instance = GetInstance(L, 1, true);
    const auto value = lua_gettop(L);
    if (value >= 2) {
        auto* next = instance->EditNext(static_cast<GameCore::DistrictTypes>(GameCore::Lua::Utility::GetNumberOrHash(L, 2)), (value != 2 ? lua_tointeger(L, 3) : 0));
        if (next) {
            GameCore::Lua::IDistrict::Push(L, next);
            return 1;
        }
        return 0;
    }
    return 0;
}

// Linux XP2 RVA 0x2ca4940
int32 ICityDistricts::lGetDistrictLocation(lua_State * L) {
    auto* instance = GetInstance(L, 1, true);
    const auto value = lua_gettop(L);
    if (value >= 2) {
        auto* next = instance->GetNext(static_cast<GameCore::DistrictTypes>(GameCore::Lua::Utility::GetNumberOrHash(L, 2)), (value != 2 ? lua_tointeger(L, 3) : 0));
        if (next) {
            lua_pushinteger(L, next->GetX());
            lua_pushinteger(L, next->GetY());
            return 2;
        }
        return 0;
    }
    return 0;
}

// Linux XP2 RVA 0x2ca4b90
int32 ICityDistricts::lRemoveDistrict(lua_State * L) {
    auto* instance = GetInstance(L, 1, true);
    if (GameCore::Lua::CheckScopedInstanceType(L, 2, GameCore::Lua::IDistrict::GetTypeName())) {
        instance->RemoveDistrict(GameCore::Lua::IDistrict::GetInstance(L, 2, true)->GetType());
        return 0;
    }
    if (lua_isnumber(L, 2) != 0) {
        instance->RemoveDistrict(static_cast<GameCore::DistrictTypes>(lua_tointeger(L, 2)));
        return 0;
    }
    return 0;
}

// Linux XP2 RVA 0x2ca4c10
int32 ICityDistricts::lSetDistrictPillaged(lua_State * L) {
    auto* instance = GetInstance(L, 1, true);
    if (GameCore::Lua::CheckScopedInstanceType(L, 2, GameCore::Lua::IDistrict::GetTypeName())) {
        instance->SetPillaged(GameCore::Lua::IDistrict::GetInstance(L, 2, true), lua_toboolean(L, 3), static_cast<GameCore::PlayerTypes>(-1), static_cast<GameCore::CityTransferTypes>(-1));
        return 0;
    }
    return 0;
}

} // namespace GameCore::Lua
