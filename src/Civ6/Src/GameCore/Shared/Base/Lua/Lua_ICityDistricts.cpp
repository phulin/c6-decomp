#include "Civ6/Src/GameCore/Shared/Lua_ScopedInstanceHelpers.h"

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

#include "Civ6/Src/GameCore/Core/Lua/Lua_Utility.h"

#include "Civ6/Src/GameCore/Core/Lua/Lua_DynamicPropertiesHelpers.h"

#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_IDistrict.h"

#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"

#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_ICityDistricts.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"

#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"

#include "CivTech/SDKSources/HavokScript/source/lua.h"

#include "Civ6/Src/GameCore/Shared/Lua_ScopedInstance.h"

#include "CivTech/Libs/Localization/include/Localization.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"

#include "CivTech/Libs/Types/Types_Vector.h"

namespace GameCore::Lua {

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

// Linux XP2 RVA 0x2ca4c90
void ICityDistricts::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

// Linux XP2 RVA 0x2ca4940
int32 ICityDistricts::lGetDistrictLocation(lua_State * L) {
    auto* instance = GetInstance(L, 1, true);
    const int iNumParams = lua_gettop(L);
    if (iNumParams >= 2) {
        const auto eDistrict = static_cast<GameCore::DistrictTypes>(GameCore::Lua::Utility::GetNumberOrHash(L, 2));
        int iIndex = 0;
        if (iNumParams >= 3) iIndex = lua_tointeger(L, 3);
        auto* next = instance->GetNext(eDistrict, iIndex);
        if (next) {
            lua_pushinteger(L, next->GetX());
            lua_pushinteger(L, next->GetY());
            return 2;
        }
        return 0;
    }
    return 0;
}

// Linux XP2 RVA 0x2ca4c10
int32 ICityDistricts::lSetDistrictPillaged(lua_State * L) {
    auto* instance = GetInstance(L, 1, true);
    if (GameCore::Lua::CheckScopedInstanceType(L, 2, GameCore::Lua::IDistrict::GetTypeName())) {
        auto* pkDistrict = GameCore::Lua::IDistrict::GetInstance(L, 2, true);
        instance->SetPillaged(pkDistrict, lua_toboolean(L, 3), static_cast<GameCore::PlayerTypes>(-1), static_cast<GameCore::CityTransferTypes>(-1));
        return 0;
    }
    return 0;
}

// Linux XP2 RVA 0x2ca4b90
int32 ICityDistricts::lRemoveDistrict(lua_State * L) {
    auto* instance = GetInstance(L, 1, true);
    if (GameCore::Lua::CheckScopedInstanceType(L, 2, GameCore::Lua::IDistrict::GetTypeName())) {
        instance->RemoveDistrict(GameCore::Lua::IDistrict::GetInstance(L, 2, true)->GetType());
    } else if (lua_isnumber(L, 2) != 0) {
        instance->RemoveDistrict(static_cast<GameCore::DistrictTypes>(lua_tointeger(L, 2)));
    }
    return 0;
}

// Linux XP2 RVA 0x2ca49e0
int32 ICityDistricts::lGetDistrict(lua_State * L) {
    return lGetDistrictByType(L);
}

// Linux XP2 RVA 0x2ca49f0
int32 ICityDistricts::lGetDistrictByType(lua_State * L) {
    auto* instance = GetInstance(L, 1, true);
    const int iNumParams = lua_gettop(L);
    if (iNumParams >= 2) {
        const auto eDistrict = static_cast<GameCore::DistrictTypes>(GameCore::Lua::Utility::GetNumberOrHash(L, 2));
        int iIndex = 0;
        if (iNumParams >= 3) iIndex = lua_tointeger(L, 3);
        auto* next = instance->EditNext(eDistrict, iIndex);
        if (next) {
            GameCore::Lua::IDistrict::Push(L, next);
            return 1;
        }
        return 0;
    }
    return 0;
}

// Linux XP2 RVA 0x2ca4a80
int32 ICityDistricts::lGetDistrictByIndex(lua_State * L) {
    auto* instance = GetInstance(L, 1, true);
    GameCore::Lua::IDistrict::Push(L, instance->EditDistrictByIndex(lua_tointeger(L, 2)));
    return 1;
}

// Linux XP2 RVA 0x2ca4ad0
int32 ICityDistricts::lGetDistrictByID(lua_State * L) {
    auto* instance = GetInstance(L, 1, true);
    GameCore::Lua::IDistrict::Push(L, instance->EditDistrictByID(lua_tointeger(L, 2)));
    return 1;
}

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

} // namespace GameCore::Lua
