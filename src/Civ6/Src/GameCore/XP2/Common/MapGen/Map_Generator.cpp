#include "Civ6/Src/GameCore/XP2/Common/MapGen/Map_Generator.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/ScriptSystem.inl"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Map.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Initializer.h"
#include "Reconstruction/src/GameCore/Interfaces/IScriptSystem1.hpp"
#include "Reconstruction/src/GameCore/Lua/API.hpp"

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Game { class InitialItemsOverrides; }
namespace GameCore::Interfaces { class IScriptSystem1; }

namespace GameCore::Map {

struct GetGameInitialItemsOverridesArgs {
    GameCore::Interfaces::IScriptSystem1 * pkScriptSystem;
    GameCore::Game::InitialItemsOverrides * pkOverrides;
    bool bSuccess;
};

} // namespace GameCore::Map

namespace GameCore::Interfaces { class IScriptSystem1; }
namespace GameCore::Map { class InitializationParameters; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::Map {

struct GetMapInitDataArgs {
    GameCore::Interfaces::IScriptSystem1 * pkScriptSystem;
    GameCore::Map::InitializationParameters * pkMapInitData;
    GameCore::MapSizeTypes eMapSize;
    bool bSuccess;
};

} // namespace GameCore::Map

#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Shared/Random.h"
#include "Reconstruction/inc/Platform/Functions.hpp"
#include "Reconstruction/src/String/Buffer.inl"
#ifdef C6_NATIVE_SCRIPTS
#include "Host/Scripting/Maps/Pangaea.hpp"
#include "Civ6/Src/GameCore/Shared/Reflection_BaseInstance.h"
#include "Civ6/Src/GameCore/Shared/Reflection_BaseInstance.h"
#include "Civ6/Src/GameCore/Shared/Reflection_BaseInstance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Parameters.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Configuration.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/EngineUtilityAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Logging.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/EditGame.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollection.inl"
#include "Reconstruction/src/GameCore/Definition/DefinitionCollectionWithTypeIndexIterators.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitAiInfoCollection.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.parts/InitializationParameters.inl"
#include "Civ6/Src/GameCore/Shared/Optional.inl"
#include "Civ6/Src/GameCore/Shared/Random.inl"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.parts/StaticHeapAllocator.inl"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/FastDelegate2.inl"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/ClosurePtr.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Reconstruction/src/String/TempT.inl"
#include "CivTech/Libs/Types/Types_Array.parts/ArrayWrapper.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Default.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/DefaultStatic.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/LinearBlock.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorLifetime.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorAt.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorCapacity.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Globals.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.hpp"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.parts/PropertyManagerAccessor.hpp"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Map.parts/Map.auto.inl"
#include "Reconstruction/auto/GameCore/Definitions/Functions.inl"
#include "Civ6/Src/GameCore/Shared/Random.inl"
#include "Reconstruction/auto/Platform/Functions.inl"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/DelegateMemento.auto.inl"
#endif

namespace GameCore::Map {

#ifdef C6_NATIVE_SCRIPTS
// Stands in for the Lua thread of a script that has a C++ version, so the
// class keeps its layout.
static char s_kNativeScript;
static lua_State * NativeScript() { return reinterpret_cast<lua_State *>(&s_kNativeScript); }
#endif

// Linux XP2 RVA 0x2d018a0
Generator::Generator(const ::Types::IOPath * szMapScriptName) {
    m_pkLuaState = nullptr;
#ifdef C6_NATIVE_SCRIPTS
    if (Host::Scripting::Maps::IsPangaea(szMapScriptName)) {
        m_pkLuaState = NativeScript();
        return;
    }
#endif
    auto * pkScriptSystem = GameCore::Context::Globals::GetScriptSystem();
    m_pkLuaState = pkScriptSystem->CreateLuaThread("Map Script", false);
    if (!pkScriptSystem->LoadFile(m_pkLuaState, szMapScriptName)) {
        pkScriptSystem->FreeLuaThread(m_pkLuaState);
        m_pkLuaState = nullptr;
    }
}

// Linux XP2 RVA 0x2d01900
Generator::~Generator() {
#ifdef C6_NATIVE_SCRIPTS
    if (m_pkLuaState == NativeScript()) return;
#endif
    auto * pkScriptSystem = GameCore::Context::Globals::GetScriptSystem();
    if (m_pkLuaState) pkScriptSystem->FreeLuaThread(m_pkLuaState);
}

// Linux XP2 RVA 0x2d01930
bool Generator::IsValid() {
    return m_pkLuaState != nullptr;
}

// Linux XP2 RVA 0x2d01a00
static int pGetMapInitData(lua_State * L) {
    auto * pkArgs = static_cast<GetMapInitDataArgs *>(lua_touserdata(L, 1));
    pkArgs->bSuccess = false;
    lua_getglobal(L, "GetMapInitData");
    if (!lua_isfunction(L, -1)) return 0;

    const auto * pkMap = GameCore::Definitions::GetMapDefinitions().Find(
        static_cast<unsigned int>(pkArgs->eMapSize));
    lua_pushinteger(L, pkMap->GetTypeHash());
    pkArgs->pkScriptSystem->CallFunction(L, 1, 1);
    const int iResult = lua_gettop(L);
    if (!lua_istable(L, iResult)) return 0;

    lua_getfield(L, iResult, "Width");
    if (lua_type(L, -1) > 0)
        pkArgs->pkMapInitData->m_iGridWidth = static_cast<int>(lua_tointeger(L, -1));
    lua_pop(L, 1);
    lua_getfield(L, iResult, "Height");
    if (lua_type(L, -1) > 0)
        pkArgs->pkMapInitData->m_iGridHeight = static_cast<int>(lua_tointeger(L, -1));
    lua_pop(L, 1);
    lua_getfield(L, iResult, "WrapX");
    if (lua_type(L, -1) > 0)
        pkArgs->pkMapInitData->m_bWrapX = lua_toboolean(L, -1);
    lua_pop(L, 1);
    lua_getfield(L, iResult, "WrapY");
    if (lua_type(L, -1) > 0)
        pkArgs->pkMapInitData->m_bWrapY = lua_toboolean(L, -1);
    lua_pop(L, 1);
    lua_getfield(L, iResult, "TopLatitude");
    if (lua_type(L, -1) > 0)
        pkArgs->pkMapInitData->m_iTopLatitude = static_cast<int>(lua_tointeger(L, -1));
    lua_pop(L, 1);
    lua_getfield(L, iResult, "BottomLatitude");
    if (lua_type(L, -1) > 0)
        pkArgs->pkMapInitData->m_iBottomLatitude = static_cast<int>(lua_tointeger(L, -1));
    lua_pop(L, 1);
    pkArgs->bSuccess = true;
    return 0;
}

// Linux XP2 RVA 0x2d01940
bool Generator::GetMapInitData(GameCore::Map::InitializationParameters & kData,
                               GameCore::MapSizeTypes eMapSize) {
    if (m_pkLuaState) {
        const auto * pkMap = GameCore::Definitions::GetMapDefinitions().Find(
            static_cast<unsigned int>(eMapSize));
        GetMapInitDataArgs kArgs;
        if (pkMap) {
            kData.m_iGridHeight = pkMap->GetGridHeight();
            kData.m_iGridWidth = pkMap->GetGridWidth();
            kData.m_eMapSize = static_cast<GameCore::MapSizeTypes>(pkMap->GetCollectionIndex());
            kArgs.eMapSize = static_cast<GameCore::MapSizeTypes>(pkMap->GetCollectionIndex());
        } else {
            kData.m_iGridHeight = 32;
            kData.m_iGridWidth = 64;
            kData.m_eMapSize = GameCore::MapSizeTypes::NO_MAPSIZE;
            kArgs.eMapSize = GameCore::MapSizeTypes::NO_MAPSIZE;
        }

    #ifdef C6_NATIVE_SCRIPTS
        // Pangaea.lua has no GetMapInitData.
        if (m_pkLuaState == NativeScript()) return false;
    #endif
        auto * pkScriptSystem = GameCore::Context::Globals::GetScriptSystem();
        kArgs.pkScriptSystem = pkScriptSystem;
        kArgs.pkMapInitData = &kData;
        kArgs.bSuccess = false;
        pkScriptSystem->CallCFunction(m_pkLuaState, pGetMapInitData, &kArgs);
        return kArgs.bSuccess;
    }
    return false;
}

// Linux XP2 RVA 0x2d01d30
static int pGenerateRandomMap(lua_State * L) {
    auto * pkScriptSystem = static_cast<GameCore::Interfaces::IScriptSystem1 *>(
        lua_touserdata(L, 1));
    lua_getglobal(L, "GenerateMap");
    if (lua_isnil(L, -1)) {
        luaL_error(L, "Cannot find map script entry point GenerateMap()");
    } else if (!pkScriptSystem->CallFunction(L, 0, 0)) {
        luaL_error(L, "Call to GenerateMap() had errors");
    }
    return 0;
}

// Linux XP2 RVA 0x2d01c30
bool Generator::GenerateRandomMap() {
#ifdef C6_NATIVE_SCRIPTS
    if (m_pkLuaState == NativeScript()) {
        Platform::dprintf("GenerateRandomMap: Map Seed = %d\n", GetRandom().GetSeed());
        return Host::Scripting::Maps::GenerateNativePangaea();
    }
#endif
    auto * pkScriptSystem = GameCore::Context::Globals::GetScriptSystem();
    if (!pkScriptSystem || !m_pkLuaState) return false;

    String::Buffer<256, String::ASCII> kSeedLog;
    kSeedLog.Format("GenerateRandomMap: Map Seed = %d", GetRandom().GetSeed());
    Platform::dprintf("%s\n", kSeedLog.c_str());
    pkScriptSystem->Log(kSeedLog.c_str());
    const bool bResult = pkScriptSystem->CallCFunction(m_pkLuaState, pGenerateRandomMap,
                                                       pkScriptSystem);
    pkScriptSystem->LockAccess();
    lua_gc(m_pkLuaState, 2, 0);
    pkScriptSystem->UnlockAccess();
    return bResult;
}

// Linux XP2 RVA 0x2d01ea0
static int pSetDefaultAssignedStartingPlots(lua_State * L) {
    auto * pkScriptSystem = static_cast<GameCore::Interfaces::IScriptSystem1 *>(
        lua_touserdata(L, 1));
    lua_getglobal(L, "SetDefaultAssignedStartingPlots");
    if (lua_isnil(L, -1)) {
        luaL_error(L, "Cannot find map script entry point SetDefaultAssignedStartingPlots()");
    } else if (!pkScriptSystem->CallFunction(L, 0, 0)) {
        luaL_error(L, "SetDefaultAssignedStartingPlots() had errors");
    }
    return 0;
}

// Linux XP2 RVA 0x2d01da0
bool Generator::AssignStartingPositions() {
#ifdef C6_NATIVE_SCRIPTS
    // Pangaea.lua has no SetDefaultAssignedStartingPlots, which is an error.
    if (m_pkLuaState == NativeScript()) return false;
#endif
    auto * pkScriptSystem = GameCore::Context::Globals::GetScriptSystem();
    if (!pkScriptSystem || !m_pkLuaState) return false;

    String::Buffer<256, String::ASCII> kSeedLog;
    kSeedLog.Format("SetDefaultAssignedStartingPlots: Map Seed = %d", GetRandom().GetSeed());
    Platform::dprintf("%s\n", kSeedLog.c_str());
    pkScriptSystem->Log(kSeedLog.c_str());
    const bool bResult = pkScriptSystem->CallCFunction(m_pkLuaState,
        pSetDefaultAssignedStartingPlots, pkScriptSystem);
    pkScriptSystem->LockAccess();
    lua_gc(m_pkLuaState, 2, 0);
    pkScriptSystem->UnlockAccess();
    return bResult;
}

// Linux XP2 RVA 0x2d01f70
static int pGetGameInitialItemsOverrides(lua_State * L) {
    auto * pkArgs = static_cast<GetGameInitialItemsOverridesArgs *>(lua_touserdata(L, 1));
    pkArgs->bSuccess = false;
    lua_getglobal(L, "GetGameInitialItemsOverrides");
    if (!lua_isfunction(L, -1)) return 0;

    pkArgs->pkScriptSystem->CallFunction(L, 0, 1);
    const int iResult = lua_gettop(L);
    if (!lua_istable(L, iResult)) return 0;

    lua_getfield(L, iResult, "GrantInitialFreeTechsPerPlayer");
    if (lua_istable(L, -1)) {
        lua_pushnil(L);
        while (lua_next(L, -2)) {
            if (lua_isnumber(L, -2) && lua_isboolean(L, -1)) {
                const int iIndex = static_cast<int>(lua_tointeger(L, -2));
                const bool bValue = lua_toboolean(L, -1);
                if (static_cast<unsigned int>(iIndex) < 64)
                    pkArgs->pkOverrides->GrantInitialFreeTechsPerPlayer[
                        static_cast<unsigned int>(iIndex)] = bValue;
            }
            lua_pop(L, 1);
        }
    }
    lua_pop(L, 1);
    lua_getfield(L, iResult, "GrantInitialGoldPerPlayer");
    if (lua_istable(L, -1)) {
        lua_pushnil(L);
        while (lua_next(L, -2)) {
            if (lua_isnumber(L, -2) && lua_isboolean(L, -1)) {
                const int iIndex = static_cast<int>(lua_tointeger(L, -2));
                const bool bValue = lua_toboolean(L, -1);
                if (static_cast<unsigned int>(iIndex) < 64)
                    pkArgs->pkOverrides->GrantInitialGoldPerPlayer[
                        static_cast<unsigned int>(iIndex)] = bValue;
            }
            lua_pop(L, 1);
        }
    }
    lua_pop(L, 1);
    lua_getfield(L, iResult, "GrantInitialCulturePerPlayer");
    if (lua_istable(L, -1)) {
        lua_pushnil(L);
        while (lua_next(L, -2)) {
            if (lua_isnumber(L, -2) && lua_isboolean(L, -1)) {
                const int iIndex = static_cast<int>(lua_tointeger(L, -2));
                const bool bValue = lua_toboolean(L, -1);
                if (static_cast<unsigned int>(iIndex) < 64)
                    pkArgs->pkOverrides->GrantInitialCulturePerPlayer[
                        static_cast<unsigned int>(iIndex)] = bValue;
            }
            lua_pop(L, 1);
        }
    }
    lua_pop(L, 1);
    lua_getfield(L, iResult, "ClearResearchQueuePerPlayer");
    if (lua_istable(L, -1)) {
        lua_pushnil(L);
        while (lua_next(L, -2)) {
            if (lua_isnumber(L, -2) && lua_isboolean(L, -1)) {
                const int iIndex = static_cast<int>(lua_tointeger(L, -2));
                const bool bValue = lua_toboolean(L, -1);
                if (static_cast<unsigned int>(iIndex) < 64)
                    pkArgs->pkOverrides->ClearResearchQueuePerPlayer[
                        static_cast<unsigned int>(iIndex)] = bValue;
            }
            lua_pop(L, 1);
        }
    }
    lua_pop(L, 1);
    lua_getfield(L, iResult, "GrantInitialUnitsPerPlayer");
    if (lua_istable(L, -1)) {
        lua_pushnil(L);
        while (lua_next(L, -2)) {
            if (lua_isnumber(L, -2) && lua_isboolean(L, -1)) {
                const int iIndex = static_cast<int>(lua_tointeger(L, -2));
                const bool bValue = lua_toboolean(L, -1);
                if (static_cast<unsigned int>(iIndex) < 64)
                    pkArgs->pkOverrides->GrantInitialUnitsPerPlayer[
                        static_cast<unsigned int>(iIndex)] = bValue;
            }
            lua_pop(L, 1);
        }
    }
    lua_pop(L, 1);
    pkArgs->bSuccess = true;
    return 0;
}

// Linux XP2 RVA 0x2d01f10
bool Generator::GetGameInitialItemsOverrides(GameCore::Game::InitialItemsOverrides & kOverrides) {
#ifdef C6_NATIVE_SCRIPTS
    // Pangaea.lua has no GetGameInitialItemsOverrides.
    if (m_pkLuaState == NativeScript()) return false;
#endif
    if (!m_pkLuaState) return false;
    auto * pkScriptSystem = GameCore::Context::Globals::GetScriptSystem();
    GetGameInitialItemsOverridesArgs kArgs{pkScriptSystem, &kOverrides, false};
    pkScriptSystem->CallCFunction(m_pkLuaState, pGetGameInitialItemsOverrides, &kArgs);
    return kArgs.bSuccess;
}

} // namespace GameCore::Map

namespace GameCore::Map {

// Linux XP2 RVA 0x3c072f0
GameCore::Random Generator::ms_kRandom;

} // namespace GameCore::Map
