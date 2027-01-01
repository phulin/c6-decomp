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

#include "Civ6/Src/GameCore/Interfaces/GameCore_IScriptSystem.h"
#include "Civ6/Src/GameCore/Shared/Utilities.h"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "CivTech/Libs/Lua/Lua_DataVariantSupport.h"

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x277bc10
void ICityManager::Register(lua_State* L) {
    if (!ms_pkInitializer) {
        ms_pkInitializer.reset(new (Platform::GetMemBlockType(),
            C6_GAME_FILE(R"(Shared\Base\Cache\Cache_Lua_ICityManager.cpp)", "Shared/Base/Cache/Cache_Lua_ICityManager.cpp"),
            38, 51, 0) ICityManager());
    }
    RegisterMethods(L);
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

// Linux XP2 RVA 0x277c6f0
static GameCore::City::Operations::Types::TypeHash GetOperationType(lua_State* L, int iStackPosition) {
    auto eOperation = static_cast<GameCore::City::Operations::Types::TypeHash>(0);
    if (lua_isnumber(L, iStackPosition)) {
        eOperation = static_cast<GameCore::City::Operations::Types::TypeHash>(lua_tointeger(L, iStackPosition));
    } else {
        if (lua_isstring(L, iStackPosition)) {
            const char* szName = lua_tostring(L, iStackPosition);
            if (szName) eOperation = static_cast<GameCore::City::Operations::Types::TypeHash>(GameCore::Utilities::MakeHash(szName));
        }
    }
    return eOperation;
}

// Linux XP2 RVA 0x277c620
static GameCore::Player::ComponentID GetComponentID(lua_State* L, int iStackPosition) {
    const int count = lua_gettop(L);
    GameCore::Player::ComponentID id;
    if (count >= iStackPosition) {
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

// Linux XP2 RVA 0x277bd90
int32 ICityManager::lCanStartOperation(lua_State* L) {
    const auto kID = GetComponentID(L, 1);
    if (kID.IsValid()) {
        const auto eOperation = GetOperationType(L, 2);
        bool bIsExclusionTest = false;
        bool bReturnResults = false;
        ::Data::TypedVariantMap kParameters;
        const int t = lua_gettop(L);
        if (t >= 3) {
            if (lua_isboolean(L, 3)) {
                bIsExclusionTest = lua_toboolean(L, 3);
            } else {
                if (lua_istable(L, 3)) ::Lua::Details::TableToTypedVariantMap(L, 3, &kParameters);
            }
            if (t >= 4) {
                if (lua_isboolean(L, 4)) bReturnResults = lua_toboolean(L, 4);
            }
        }
        if (bReturnResults) {
            ::Data::TypedVariantMap kResults;
            lua_pushboolean(L, City::Manager::CanStartOperation(kID, eOperation, kParameters, bIsExclusionTest, &kResults));
            GameCore::Context::Globals::GetScriptSystem()->PushDataVariantMapOrNil(L, kResults, false);
            return 2;
        } else {
            lua_pushboolean(L, City::Manager::CanStartOperation(kID, eOperation, kParameters, bIsExclusionTest, nullptr));
            return 1;
        }
    }
    lua_pushboolean(L, false);
    return 1;
}

// Linux XP2 RVA 0x277bfe0
int32 ICityManager::lGetOperationTargets(lua_State* L) {
    const auto kID = GetComponentID(L, 1);
    if (kID.IsValid()) {
        const auto eOperation = GetOperationType(L, 2);
        ::Data::TypedVariantMap kParameters;
        const int t = lua_gettop(L);
        if (t >= 3) {
            if (lua_istable(L, 3)) ::Lua::Details::TableToTypedVariantMap(L, 3, &kParameters);
        }
        ::Data::TypedVariantMap kResults;
        City::Manager::CanStartOperation(kID, eOperation, kParameters, false, &kResults);
        GameCore::Context::Globals::GetScriptSystem()->PushDataVariantMap(L, kResults, false);
        return 1;
    }
    return 0;
}

// Linux XP2 RVA 0x277bf40
int32 ICityManager::lRequestOperation(lua_State* L) {
    const auto kID = GetComponentID(L, 1);
    if (kID.IsValid()) {
        const auto eOperation = GetOperationType(L, 2);
        ::Data::TypedVariantMap kParameters;
        const int t = lua_gettop(L);
        if (t >= 3) ::Lua::Details::TableToTypedVariantMap(L, 3, &kParameters);
        City::Manager::RequestOperation(kID, eOperation, kParameters);
    }
    return 0;
}

// Linux XP2 RVA 0x277c740
static GameCore::City::Commands::Types::TypeHash GetCommandType(lua_State* L, int iStackPosition) {
    auto eCommand = static_cast<GameCore::City::Commands::Types::TypeHash>(0);
    if (lua_isnumber(L, iStackPosition)) {
        eCommand = static_cast<GameCore::City::Commands::Types::TypeHash>(lua_tointeger(L, iStackPosition));
    } else {
        if (lua_isstring(L, iStackPosition)) {
            const char* szName = lua_tostring(L, iStackPosition);
            if (szName) eCommand = static_cast<GameCore::City::Commands::Types::TypeHash>(GameCore::Utilities::MakeHash(szName));
        }
    }
    return eCommand;
}

// Linux XP2 RVA 0x277c0e0
int32 ICityManager::lCanStartCommand(lua_State* L) {
    const auto kID = GetComponentID(L, 1);
    if (kID.IsValid()) {
        const auto eCommand = GetCommandType(L, 2);
        bool bIsExclusionTest = false;
        bool bReturnResults = false;
        ::Data::TypedVariantMap kParameters;
        const int t = lua_gettop(L);
        if (t >= 3) {
            int iNextParam = 3;
            if (lua_isboolean(L, iNextParam)) {
                bIsExclusionTest = lua_toboolean(L, iNextParam);
                ++iNextParam;
            }
            if (lua_istable(L, iNextParam)) {
                ::Lua::Details::TableToTypedVariantMap(L, iNextParam, &kParameters);
                ++iNextParam;
            }
            if (t >= iNextParam) {
                if (lua_isboolean(L, iNextParam)) bReturnResults = lua_toboolean(L, iNextParam);
            }
        }
        if (bReturnResults) {
            ::Data::TypedVariantMap kResults;
            lua_pushboolean(L, City::Manager::CanStartCommand(kID, eCommand, kParameters, bIsExclusionTest, &kResults));
            GameCore::Context::Globals::GetScriptSystem()->PushDataVariantMapOrNil(L, kResults, false);
            return 2;
        } else {
            lua_pushboolean(L, City::Manager::CanStartCommand(kID, eCommand, kParameters, bIsExclusionTest, nullptr));
            return 1;
        }
    }
    lua_pushboolean(L, false);
    return 1;
}

// Linux XP2 RVA 0x277c290
int32 ICityManager::lRequestCommand(lua_State* L) {
    const auto kID = GetComponentID(L, 1);
    if (kID.IsValid()) {
        const auto eCommand = GetCommandType(L, 2);
        ::Data::TypedVariantMap kParameters;
        const int t = lua_gettop(L);
        if (t >= 3) ::Lua::Details::TableToTypedVariantMap(L, 3, &kParameters);
        City::Manager::RequestCommand(kID, eCommand, kParameters);
    }
    return 0;
}

// Linux XP2 RVA 0x277c330
int32 ICityManager::lGetCommandTargets(lua_State* L) {
    const auto kID = GetComponentID(L, 1);
    if (kID.IsValid()) {
        const auto eCommand = GetCommandType(L, 2);
        ::Data::TypedVariantMap kParameters;
        const int t = lua_gettop(L);
        if (t >= 3) {
            if (lua_istable(L, 3)) ::Lua::Details::TableToTypedVariantMap(L, 3, &kParameters);
        }
        ::Data::TypedVariantMap kResults;
        City::Manager::CanStartCommand(kID, eCommand, kParameters, false, &kResults);
        GameCore::Context::Globals::GetScriptSystem()->PushDataVariantMap(L, kResults, false);
        return 1;
    }
    return 0;
}

// Linux XP2 RVA 0x277c430
int32 ICityManager::lGetCity(lua_State * L) {
    const int iParamCount = lua_gettop(L);
    if (iParamCount > 0) {
        GameCore::Player::ComponentID kID;
        if (!::Lua::Details::Get(L, &kID, 1)) {
            if (iParamCount == 2) {
                kID.SetPlayer(static_cast<GameCore::PlayerTypes>(lua_tointeger(L, 1)));
                kID.SetID(lua_tointeger(L, 2));
            }
        }
        if (kID.IsValid()) {
            const auto* pkCity = City::Manager::GetCity(kID);
            if (pkCity) {
                ICity::Push(L, const_cast<City::Instance*>(pkCity));
                return 1;
            }
        }
    }
    return 0;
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

// Linux XP2 RVA 0x277c5a0
int32 ICityManager::lIsCity(lua_State * L) {
    bool bResult = false;
    if (lua_gettop(L) >= 1) {
        bResult = GameCore::Lua::CheckScopedInstanceType(L, 1, ICity::GetTypeName());
    }
    lua_pushboolean(L, bResult);
    return 1;
}

// Linux XP2 RVA 0x277c5e0
int32 ICityManager::lIsDistrict(lua_State * L) {
    bool bResult = false;
    if (lua_gettop(L) >= 1) {
        bResult = GameCore::Lua::CheckScopedInstanceType(L, 1, IDistrict::GetTypeName());
    }
    lua_pushboolean(L, bResult);
    return 1;
}

} // namespace GameCore::Cache::Lua
