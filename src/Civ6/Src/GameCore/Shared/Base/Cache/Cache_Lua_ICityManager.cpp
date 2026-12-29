#include "Civ6/Src/GameCore/Shared/Lua_ScopedInstanceHelpers.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Governors.h"
#include "Civ6/Src/GameCore/XP2/Common/Boost_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Combat_Results.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ILogging.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Boost.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BoostName.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_ValidResource.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Government.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernmentTier.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Policy.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Techs.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Start_Positioner.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Utility.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/MapAnalysis.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.h"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Influence.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Treasury.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Units.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Builder.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/Shared/Utilities.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_RequirementSet.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Utilities.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_RequirementSystem.h"
#include "Civ6/Src/GameCore/Shared/Signals.h"
#include "CivTech/Libs/Platform/Common/Platform_Memory.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Player.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GameSpeed.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCoreTypes_Conversion.h"
#include "CivTech/Libs/Telemetry/src/Telemetry.h"
#include "Civ6/Src/GameCore/Shared/ScopedRandom.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_District_Instance.h"
#include "Civ6/Src/GameCore/Core/Lua/Lua_Utility.h"
#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_ICity.h"
#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IDefinitions.h"
#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IDistrict.h"
#include "Civ6/Src/GameCore/Shared/Lua_ScopedInstance.h"
#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_ICityManager.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Manager.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "CivTech/SDKSources/HavokScript/source/lua.h"
#include "Civ6/Src/GameCore/Shared/Lua_StaticVirtualInstance.h"

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x277c620
static GameCore::Player::ComponentID GetComponentID(lua_State* L, int iStackPosition) {
    const int count = lua_gettop(L);
    GameCore::Player::ComponentID id;
    if (count >= iStackPosition) {
        if (GameCore::Lua::CheckScopedInstanceType(L, iStackPosition, ICity::GetTypeName())) {
            const auto* city = ICity::GetInstance(L, iStackPosition, true);
            if (city) id = city->GetComponentID();
        } else if (GameCore::Lua::CheckScopedInstanceType(L, iStackPosition, IDistrict::GetTypeName())) {
            const auto* district = IDistrict::GetInstance(L, iStackPosition, true);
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
            C6_GAME_FILE(R"(Shared\Base\Cache\Cache_Lua_ICityManager.cpp)", "Shared/Base/Cache/Cache_Lua_ICityManager.cpp"),
            38, 51, 0) ICityManager());
    }
    RegisterMethods(L);
}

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
#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IUnitManager.h"

namespace GameCore::Cache::Lua {

int32 ICityManager::lCanStartCommand(lua_State* L) {
    const auto id = GetComponentID(L, 1);
    if (!id.IsValid()) return Action::Invalid(L);
    const auto type = Action::ReadType<GameCore::City::Commands::Types::TypeHash>(L);
    return Action::CanStart(L, 3, true, false, [&](const ::Data::TypedVariantMap& params, bool exclusion,
                                               ::Data::TypedVariantMap* results) {
        return City::Manager::CanStartCommand(id, type, params, exclusion, results);
    });
}

int32 ICityManager::lCanStartOperation(lua_State* L) {
    const auto id = GetComponentID(L, 1);
    if (!id.IsValid()) return Action::Invalid(L);
    const auto type = Action::ReadType<GameCore::City::Operations::Types::TypeHash>(L);
    return Action::CanStart(L, 3, false, false, [&](const ::Data::TypedVariantMap& params, bool exclusion,
                                               ::Data::TypedVariantMap* results) {
        return City::Manager::CanStartOperation(id, type, params, exclusion, results);
    });
}

int32 ICityManager::lGetCommandTargets(lua_State* L) {
    const auto id = GetComponentID(L, 1);
    if (!id.IsValid()) return 0;
    const auto type = Action::ReadType<GameCore::City::Commands::Types::TypeHash>(L);
    return Action::Targets(L, [&](const ::Data::TypedVariantMap& params, bool exclusion,
                                               ::Data::TypedVariantMap* results) {
        return City::Manager::CanStartCommand(id, type, params, exclusion, results);
    });
}

int32 ICityManager::lGetOperationTargets(lua_State* L) {
    const auto id = GetComponentID(L, 1);
    if (!id.IsValid()) return 0;
    const auto type = Action::ReadType<GameCore::City::Operations::Types::TypeHash>(L);
    return Action::Targets(L, [&](const ::Data::TypedVariantMap& params, bool exclusion,
                                               ::Data::TypedVariantMap* results) {
        return City::Manager::CanStartOperation(id, type, params, exclusion, results);
    });
}

int32 ICityManager::lRequestCommand(lua_State* L) {
    const auto id = GetComponentID(L, 1);
    if (!id.IsValid()) return 0;
    const auto type = Action::ReadType<GameCore::City::Commands::Types::TypeHash>(L);
    return Action::Request(L, [&](const ::Data::TypedVariantMap& params) {
        City::Manager::RequestCommand(id, type, params);
    });
}

int32 ICityManager::lRequestOperation(lua_State* L) {
    const auto id = GetComponentID(L, 1);
    if (!id.IsValid()) return 0;
    const auto type = Action::ReadType<GameCore::City::Operations::Types::TypeHash>(L);
    return Action::Request(L, [&](const ::Data::TypedVariantMap& params) {
        City::Manager::RequestOperation(id, type, params);
    });
}

} // namespace GameCore::Cache::Lua
#endif
