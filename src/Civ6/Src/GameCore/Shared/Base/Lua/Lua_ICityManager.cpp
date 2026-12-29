#include "Civ6/Src/GameCore/XP2/Common/AI/Governors.parts/Governors.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Boost_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/Shared/ScopedRandom.parts/ScopedRandom.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAccess.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/Manager.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Reconstruction/inc/GameCore/Player/Functions.hpp"
#include "Reconstruction/inc/GameCore/Lua/Functions.hpp"
#include "Reconstruction/inc/GameCore/City/Functions.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Reconstruction/inc/GameCore/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_ICityManager.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Manager.h"
#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_ICity.h"
#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_IDistrict.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "Reconstruction/src/GameCore/Lua/API.hpp"
#include "Civ6/Src/GameCore/Shared/Lua_StaticVirtualInstance.parts/StaticVirtualInstance.inl"
#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"
#include "Civ6/Src/GameCore/Shared/Lua_ScopedVirtualInstance.parts/ScopedVirtualInstance.inl"
#include "Reconstruction/inc/GameCore/Lua/Utility/Functions.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Reconstruction/inc/Lua/Details/Functions.hpp"
#include "au/GameCore/Lua/ICityManager.cpp.h"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2ca5860
void ICityManager::RegisterMembers(lua_State * L) {
    RegisterMethod(L, lGetCity, "GetCity");
    RegisterMethod(L, lGetCityAt, "GetCityAt");
    RegisterMethod(L, lDestroyCity, "DestroyCity");
    RegisterMethod(L, lTransferCity, "TransferCity");
    RegisterMethod(L, lTransferCityToFreeCities, "TransferCityToFreeCities");
    RegisterMethod(L, lSetAsCapital, "SetAsCapital");
    RegisterMethod(L, lSetAsOriginalCapital, "SetAsOriginalCapital");
    RegisterMethod(L, lGetDistrict, "GetDistrict");
    RegisterMethod(L, lGetDistrictAt, "GetDistrictAt");
    RegisterMethod(L, lDestroyDistrict, "DestroyDistrict");
}

// Linux XP2 RVA 0x2ca57e0
void ICityManager::Register(lua_State* L) {
    if (!ms_pkInitializer) {
        ms_pkInitializer.reset(new (Platform::GetMemBlockType(),
            C6_SRC_SHARED_BASE_LUA("Lua_ICityManager.cpp"),
            32, 51, 0) ICityManager());
    }
    RegisterMethods(L);
}

// Linux XP2 RVA 0x2ca5950
int32 ICityManager::lGetCity(lua_State* L) {
    int iParamCount = lua_gettop(L);
    if (iParamCount > 0) {
        Player::ComponentID kID;
        if (!::Lua::Details::Get(L, &kID, 1)) {
            if (iParamCount == 2) {
                kID.SetPlayer(PlayerTypes(lua_tointeger(L, 1)));
                kID.SetID(lua_tointeger(L, 2));
            }
        }
        if (kID.IsValid()) {
            auto* pkCity = City::CManager::EditCity(kID);
            if (pkCity) {
                ICity::Push(L, pkCity);
                return 1;
            }
        }
    }
    return 0;
}

// Linux XP2 RVA 0x2ca5a00
int32 ICityManager::lGetCityAt(lua_State* L) {
    PlotCoord location;
    if (Utility::GetPlotLocation(L, &location, 1, 0, nullptr)) {
        auto* instance = City::CManager::EditCityAt(location);
        if (!instance) return 0;
        ICity::Push(L, instance);
        return 1;
    }
    return 0;
}

// Linux XP2 RVA 0x2ca5c00
int32 ICityManager::lSetAsCapital(lua_State* L) {
    if (auto* city = ICity::GetInstance(L, 1, false)) city->SetAsCapital(true);
    return 0;
}

// Linux XP2 RVA 0x2ca5c30
int32 ICityManager::lSetAsOriginalCapital(lua_State* L) {
    if (auto* city = ICity::GetInstance(L, 1, false)) city->SetAsOriginalCapital(true);
    return 0;
}

// Linux XP2 RVA 0x2ca5c60
int32 ICityManager::lGetDistrict(lua_State* L) {
    int iParamCount = lua_gettop(L);
    if (iParamCount > 0) {
        Player::ComponentID kID;
        if (!::Lua::Details::Get(L, &kID, 1)) {
            if (iParamCount == 2) {
                kID.SetPlayer(PlayerTypes(lua_tointeger(L, 1)));
                kID.SetID(lua_tointeger(L, 2));
            }
        }
        if (kID.IsValid()) {
            auto* pkDistrict = City::CManager::EditDistrict(kID);
            if (pkDistrict) {
                IDistrict::Push(L, pkDistrict);
                return 1;
            }
        }
    }
    return 0;
}

// Linux XP2 RVA 0x2ca5d10
int32 ICityManager::lGetDistrictAt(lua_State* L) {
    PlotCoord location;
    if (Utility::GetPlotLocation(L, &location, 1, 0, nullptr)) {
        auto* instance = City::CManager::EditDistrictAt(location);
        if (!instance) return 0;
        IDistrict::Push(L, instance);
        return 1;
    }
    return 0;
}

} // namespace GameCore::Lua

namespace GameCore::Lua {

// Linux XP2 RVA 0x2ca5ba0
int32 ICityManager::lTransferCityToFreeCities(lua_State * L) {
    auto* instance = GameCore::Lua::ICity::GetInstance(L, 1, false);
    if (instance) {
        auto& aliveFreeCityIDs = GameCore::Player::Manager::GetInstance().GetAliveFreeCityIDs();
        auto* begin2 = aliveFreeCityIDs.begin();
        if (begin2 != aliveFreeCityIDs.end()) {
            if (*begin2 != static_cast<GameCore::PlayerTypes>(-1)) {
                GameCore::City::Manager::Transfer(instance, *begin2, static_cast<GameCore::CityTransferTypes>(-738490196));
                return 0;
            }
            return 0;
        }
        return 0;
    }
    return 0;
}

} // namespace GameCore::Lua

namespace GameCore::Lua {

// Linux XP2 RVA 0x2ca5b30
int32 ICityManager::lTransferCity(lua_State * L) {
    auto* instance = GameCore::Lua::ICity::GetInstance(L, 1, false);
    if (instance) {
        const auto value = lua_tointeger(L, 2);
        if (value != -1) {
            GameCore::City::Manager::Transfer(instance, static_cast<GameCore::PlayerTypes>(value), static_cast<GameCore::CityTransferTypes>((lua_isnil(L, 3) == 0 ? lua_tointeger(L, 3) : -1821839791)));
            return 0;
        }
        return 0;
    }
    return 0;
}

} // namespace GameCore::Lua

namespace GameCore::Lua {

// Linux XP2 RVA 0x2ca5a60
int32 ICityManager::lDestroyCity(lua_State * L) {
    const auto value = lua_gettop(L);
    if (value > 0) {
        auto* instance = GameCore::Lua::ICity::GetInstance(L, 1, false);
        if (instance) {
            GameCore::City::Manager::Destroy(instance, true);
            return 0;
        }
        GameCore::Player::ComponentID componentID;
        const auto value2 = ::Lua::Details::Get(L, &componentID, 1);
        if (value == 2 && !value2) {
            componentID.SetPlayer(static_cast<GameCore::PlayerTypes>(lua_tointeger(L, 1)));
            componentID.SetID(lua_tointeger(L, 2));
        }
        if (componentID.IsValid()) {
            auto* city = GameCore::City::CManager::EditCity(componentID);
            if (!city) return 0;
            GameCore::City::Manager::Destroy(city, true);
            return 0;
        }
        return 0;
    }
    return 0;
}

// Linux XP2 RVA 0x2ca5d70
int32 ICityManager::lDestroyDistrict(lua_State * L) {
    const auto value = lua_gettop(L);
    if (value > 0) {
        auto* instance = GameCore::Lua::IDistrict::GetInstance(L, 1, false);
        if (instance) {
            GameCore::City::Manager::Destroy(instance, true);
            return 0;
        }
        GameCore::Player::ComponentID componentID;
        const auto value2 = ::Lua::Details::Get(L, &componentID, 1);
        if (value == 2 && !value2) {
            componentID.SetPlayer(static_cast<GameCore::PlayerTypes>(lua_tointeger(L, 1)));
            componentID.SetID(lua_tointeger(L, 2));
        }
        if (componentID.IsValid()) {
            auto* district = GameCore::City::CManager::EditDistrict(componentID);
            if (!district) return 0;
            GameCore::City::Manager::Destroy(district, true);
            return 0;
        }
        return 0;
    }
    return 0;
}

} // namespace GameCore::Lua
