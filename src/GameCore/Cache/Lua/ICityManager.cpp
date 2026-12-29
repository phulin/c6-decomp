#include "auto/GameCore/AI/Governors.inl"
#include "auto/GameCore/Boost/Manager.inl"
#include "auto/GameCore/ScopedRandom.inl"
#include "GameCore/Player/DistrictID.hpp"
#include "GameCore/Cache/District/Instance.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/Player/ComponentIDAccess.inl"
#include "auto/GameCore/Player/ComponentID.inl"
#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/Player/Functions.hpp"
#include "Lua/Details/Functions.hpp"
#include "GameCore/PlayerTypes.hpp"
#include "GameCore/Functions.hpp"
#include "GameCore/Cache/Lua/ICity.hpp"
#include "GameCore/Cache/Lua/Functions.hpp"
#include "GameCore/PlotCoordDefault.inl"
#include "GameCore/PlotCoordXY.inl"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Cache/Lua/Utility/Functions.hpp"
#include "GameCore/Cache/Lua/IDistrict.hpp"
#include "auto/GameCore/Cache/Lua/ICity.inl"
#include "GameCore/Lua/Functions.hpp"
#include "auto/GameCore/Cache/Lua/IDistrict.inl"
#include "GameCore/Cache/Lua/ICityManager.hpp"
#include "Platform/Memory.hpp"
#include "GameCore/Cache/City/Manager.hpp"
#include "lua_State.hpp"
#include "GameCore/Lua/API.hpp"
#include "GameCore/Lua/StaticVirtualInstance.inl"
#include "au/GameCore/Cache/Lua/ICityManager.cpp.h"


namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x277c620
static GameCore::Player::ComponentID GetTargetID(lua_State * L) {
    const int count = lua_gettop(L);
    GameCore::Player::ComponentID id;
    if (count > 0) {
        if (GameCore::Lua::CheckScopedInstanceType(L, 1, ICity::GetTypeName())) {
            const auto* city = ICity::GetInstance(L, 1, true);
            if (city) id = city->GetComponentID();
        } else if (GameCore::Lua::CheckScopedInstanceType(L, 1, IDistrict::GetTypeName())) {
            const auto* district = IDistrict::GetInstance(L, 1, true);
            if (district) id = district->GetComponentID();
        }
    }
    return id;
}


// Linux XP2 RVA 0x277bc90
void ICityManager::RegisterMembers(lua_State * L) {
    RegisterMethod(L, lCanStartOperation, "CanStartOperation");
    RegisterMethod(L, lRequestOperation, "RequestOperation");
    RegisterMethod(L, lGetOperationTargets, "GetOperationTargets");
    RegisterMethod(L, lCanStartCommand, "CanStartCommand");
    RegisterMethod(L, lRequestCommand, "RequestCommand");
    RegisterMethod(L, lGetCommandTargets, "GetCommandTargets");
    RegisterMethod(L, lGetCity, "GetCity");
    RegisterMethod(L, lGetCityAt, "GetCityAt");
    RegisterMethod(L, lGetDistrictAt, "GetDistrictAt");
    RegisterMethod(L, lIsCity, "IsCity");
    RegisterMethod(L, lIsDistrict, "IsDistrict");
}

// Linux XP2 RVA 0x277bc10
void ICityManager::Register(lua_State* L) {
    if (!ms_pkInitializer) {
        ms_pkInitializer.reset(new (Platform::GetMemBlockType(),
            C6_SRC_SHARED_BASE_CACHE("Cache_Lua_ICityManager.cpp"),
            38, 51, 0) ICityManager());
    }
    RegisterMethods(L);
}

} // namespace GameCore::Cache::Lua

namespace GameCore::Cache::Lua {

} // namespace GameCore::Cache::Lua

namespace GameCore::Cache::Lua {

} // namespace GameCore::Cache::Lua

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x277c5a0
int32 ICityManager::lIsCity(lua_State * L) {
    lua_pushboolean(L, lua_gettop(L) > 0 && GameCore::Lua::CheckScopedInstanceType(L, 1, GameCore::Cache::Lua::ICity::GetTypeName()));
    return 1;
}

// Linux XP2 RVA 0x277c5e0
int32 ICityManager::lIsDistrict(lua_State * L) {
    lua_pushboolean(L, lua_gettop(L) > 0 && GameCore::Lua::CheckScopedInstanceType(L, 1, GameCore::Cache::Lua::IDistrict::GetTypeName()));
    return 1;
}

} // namespace GameCore::Cache::Lua

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x277c4e0
int32 ICityManager::lGetCityAt(lua_State * L) {
    GameCore::PlotCoord plotCoord;
    if (GameCore::Cache::Lua::Utility::GetPlotLocation(L, &plotCoord, 1, 0, nullptr)) {
        auto* cityAt = GameCore::Cache::City::Manager::GetCityAt(plotCoord);
        if (cityAt) {
            GameCore::Cache::Lua::ICity::Push(L, const_cast<GameCore::Cache::City::Instance *>(cityAt));
            return 1;
        }
        return 0;
    }
    return 0;
}

// Linux XP2 RVA 0x277c540
int32 ICityManager::lGetDistrictAt(lua_State * L) {
    GameCore::PlotCoord plotCoord;
    if (GameCore::Cache::Lua::Utility::GetPlotLocation(L, &plotCoord, 1, 0, nullptr)) {
        auto* districtAt = GameCore::Cache::City::Manager::GetDistrictAt(plotCoord);
        if (districtAt) {
            GameCore::Cache::Lua::IDistrict::Push(L, const_cast<GameCore::Cache::District::Instance *>(districtAt));
            return 1;
        }
        return 0;
    }
    return 0;
}

} // namespace GameCore::Cache::Lua

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x277c430
int32 ICityManager::lGetCity(lua_State * L) {
    const auto value = lua_gettop(L);
    if (value > 0) {
        GameCore::Player::ComponentID componentID;
        const auto value2 = ::Lua::Details::Get(L, &componentID, 1);
        if (value == 2 && !value2) {
            componentID.SetPlayer(static_cast<GameCore::PlayerTypes>(lua_tointeger(L, 1)));
            componentID.SetID(lua_tointeger(L, 2));
        }
        if (componentID.IsValid()) {
            auto* city = GameCore::Cache::City::Manager::GetCity(componentID);
            if (city) {
                GameCore::Cache::Lua::ICity::Push(L, const_cast<GameCore::Cache::City::Instance *>(city));
                return 1;
            }
            return 0;
        }
        return 0;
    }
    return 0;
}

} // namespace GameCore::Cache::Lua

#ifdef _MSC_VER
#include "Host/Windows/Actions.inl"
#include "GameCore/Player/ComponentIDAccess.inl"

namespace GameCore::Cache::Lua {

int32 ICityManager::lCanStartCommand(lua_State* L) {
    const auto id = GetTargetID(L);
    if (!id.IsValid()) return Action::Invalid(L);
    const auto type = Action::ReadType<GameCore::City::Commands::Types::TypeHash>(L);
    return Action::CanStart(L, 3, true, false, [&](const ::Data::TypedVariantMap& params, bool exclusion,
                                               ::Data::TypedVariantMap* results) {
        return City::Manager::CanStartCommand(id, type, params, exclusion, results);
    });
}

int32 ICityManager::lCanStartOperation(lua_State* L) {
    const auto id = GetTargetID(L);
    if (!id.IsValid()) return Action::Invalid(L);
    const auto type = Action::ReadType<GameCore::City::Operations::Types::TypeHash>(L);
    return Action::CanStart(L, 3, false, false, [&](const ::Data::TypedVariantMap& params, bool exclusion,
                                               ::Data::TypedVariantMap* results) {
        return City::Manager::CanStartOperation(id, type, params, exclusion, results);
    });
}

int32 ICityManager::lGetCommandTargets(lua_State* L) {
    const auto id = GetTargetID(L);
    if (!id.IsValid()) return 0;
    const auto type = Action::ReadType<GameCore::City::Commands::Types::TypeHash>(L);
    return Action::Targets(L, [&](const ::Data::TypedVariantMap& params, bool exclusion,
                                               ::Data::TypedVariantMap* results) {
        return City::Manager::CanStartCommand(id, type, params, exclusion, results);
    });
}

int32 ICityManager::lGetOperationTargets(lua_State* L) {
    const auto id = GetTargetID(L);
    if (!id.IsValid()) return 0;
    const auto type = Action::ReadType<GameCore::City::Operations::Types::TypeHash>(L);
    return Action::Targets(L, [&](const ::Data::TypedVariantMap& params, bool exclusion,
                                               ::Data::TypedVariantMap* results) {
        return City::Manager::CanStartOperation(id, type, params, exclusion, results);
    });
}

int32 ICityManager::lRequestCommand(lua_State* L) {
    const auto id = GetTargetID(L);
    if (!id.IsValid()) return 0;
    const auto type = Action::ReadType<GameCore::City::Commands::Types::TypeHash>(L);
    return Action::Request(L, [&](const ::Data::TypedVariantMap& params) {
        City::Manager::RequestCommand(id, type, params);
    });
}

int32 ICityManager::lRequestOperation(lua_State* L) {
    const auto id = GetTargetID(L);
    if (!id.IsValid()) return 0;
    const auto type = Action::ReadType<GameCore::City::Operations::Types::TypeHash>(L);
    return Action::Request(L, [&](const ::Data::TypedVariantMap& params) {
        City::Manager::RequestOperation(id, type, params);
    });
}

} // namespace GameCore::Cache::Lua
#endif
