#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"

#include "Civ6/Src/GameCore/Shared/Base/CityOperations/City_Operations_Build.h"

#include "Civ6/Src/GameCore/Core/Lua/Lua_Utility.h"

#include "Civ6/Src/GameCore/Core/Lua/Lua_DynamicPropertiesHelpers.h"

#include "CivTech/Libs/Lua/Lua_Types.h"

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

#include "CivTech/Libs/Localization/include/Localization.h"

#include "Civ6/Src/GameCore/XP2/Common/Lua/Lua_IMapFeatureManager.h"

#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Feature_Manager.h"

#include "Civ6/Src/GameCore/Shared/Scripting_Manager.h"

#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"

#include "CivTech/SDKSources/HavokScript/source/lua.h"

#include "Civ6/Src/GameCore/Shared/Lua_StaticInstance.h"

#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.h"

#include "Civ6/Src/GameCore/Core/Common/Core_Component.h"

#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.h"

#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Sparse_Plot_Vector.h"

#include "Civ6/Src/GameCore/Shared/Random.h"

#include "Civ6/Src/GameCore/Shared/Utilities_WeightedVector.h"

#include "CivTech/Libs/FileSystem/Common/Path_Buffer.h"

#include "CivTech/Libs/AutoVariable/FAutoArchive.h"

#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"

#include "CivTech/Libs/AutoVariable/FAutoVariable.h"

#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Types/Types_List.h"

#include "CivTech/Libs/Types/Types_Vector.h"

#include "CivTech/Libs/Types/Types_Pair.h"

#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"

#include "Civ6/Src/GameCore/Shared/XP2/Cache/XP2_Cache_Map_Feature_Manager.h"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2cc6970
static const Map::Feature::IManager& GetSharedInterface(lua_State* L) {
    if (Scripting::Manager::GetInstance().IsGameCoreState(L)) return Map::Feature::Manager::Edit();
    return Cache::Map::Feature::Manager::Edit();
}

// Linux XP2 RVA 0x2cc5fe0
void IMapFeatureManager::RegisterMembers(lua_State* L) {
    RegisterMethod(L, lIsVolcano, "IsVolcano");
    RegisterMethod(L, lGetNumVolcanoes, "GetNumVolcanoes");
    RegisterMethod(L, lGetNumNaturalWonderVolcanoes, "GetNumNaturalWonderVolcanoes");
    RegisterMethod(L, lGetNumActiveVolcanoes, "GetNumActiveVolcanoes");
    RegisterMethod(L, lGetVolcanoTypeAtIndex, "GetVolcanoTypeAtIndex");
    RegisterMethod(L, lGetVolcanoType, "GetVolcanoType");
    RegisterMethod(L, lGetVolcanoName, "GetVolcanoName");
    RegisterMethod(L, lGetVolcanoNameByType, "GetVolcanoNameByType");
    RegisterMethod(L, lGetPercentVolcanoesActive, "GetPercentVolcanoesActive");
    RegisterMethod(L, lGetNumEruptions, "GetNumEruptions");
    RegisterMethod(L, lGetTotalVolcanoes, "GetTotalVolcanoes");
    RegisterMethod(L, lGetNumNormalVolcanoes, "GetNumNormalVolcanoes");
    RegisterMethod(L, lGetNamedVolcanoes, "GetNamedVolcanoes");
    RegisterMethod(L, lCanSufferEruption, "CanSufferEruption");
    RegisterMethod(L, lIsActiveVolcano, "IsActiveVolcano");
    RegisterMethod(L, lIsVolcanoErupting, "IsVolcanoErupting");
    RegisterMethod(L, lIsAffectedByEruption, "IsAffectedByEruption");
    GameCore::Scripting::Manager::GetInstance().IsGameCoreState(L);
}

// Linux XP2 RVA 0x2cc6170
int32 IMapFeatureManager::lIsVolcano(lua_State * L) {
    int intValue;
    bool result = false;
    if (GameCore::Lua::Utility::GetPlotIndex(L, &intValue, 1, 0, nullptr)) {
        result = GetSharedInterface(L).IsVolcano(intValue);
    }
    lua_pushboolean(L, result);
    return 1;
}

// Linux XP2 RVA 0x2cc61d0
int32 IMapFeatureManager::lGetNumVolcanoes(lua_State * L) {
    lua_pushinteger(L, GetSharedInterface(L).GetNumVolcanoes());
    return 1;
}

// Linux XP2 RVA 0x2cc6200
int32 IMapFeatureManager::lGetNumNaturalWonderVolcanoes(lua_State * L) {
    lua_pushinteger(L, GetSharedInterface(L).GetNumNaturalWonderVolcanoes());
    return 1;
}

// Linux XP2 RVA 0x2cc6230
int32 IMapFeatureManager::lGetNumActiveVolcanoes(lua_State * L) {
    lua_pushinteger(L, GetSharedInterface(L).GetNumActiveVolcanoes());
    return 1;
}

// Linux XP2 RVA 0x2cc6260
int32 IMapFeatureManager::lGetVolcanoTypeAtIndex(lua_State * L) {
    const auto value = lua_tointeger(L, 1);
    auto& featureManager = GetSharedInterface(L);
    lua_pushinteger(L, static_cast<int>(featureManager.GetVolcanoTypeAtIndex(value)));
    return 1;
}

// Linux XP2 RVA 0x2cc62a0
int32 IMapFeatureManager::lGetVolcanoType(lua_State * L) {
    int intValue;
    GameCore::NamedVolcanoTypes type = static_cast<GameCore::NamedVolcanoTypes>(-1);
    if (GameCore::Lua::Utility::GetPlotIndex(L, &intValue, 1, 0, nullptr))
        type = GetSharedInterface(L).GetVolcanoType(intValue);
    lua_pushinteger(L, static_cast<int>(type));
    return 1;
}

// Linux XP2 RVA 0x2cc62f0
int32 IMapFeatureManager::lGetVolcanoName(lua_State * L) {
    int intValue;
    if (GameCore::Lua::Utility::GetPlotIndex(L, &intValue, 1, 0, nullptr)) {
        auto& featureManager = GetSharedInterface(L);
        auto name = featureManager.GetVolcanoName(intValue);
        lua_pushstring(L, name.toUTF8());
        return 1;
    }
    return 0;
}

// Linux XP2 RVA 0x2cc6380
int32 IMapFeatureManager::lGetVolcanoNameByType(lua_State * L) {
    const auto value = lua_tointeger(L, 1);
    auto& featureManager = GetSharedInterface(L);
    auto volcanoName = featureManager.GetVolcanoName(static_cast<GameCore::NamedVolcanoTypes>(value));
    if (!volcanoName.IsEmpty()) {
        lua_pushstring(L, volcanoName.toUTF8());
        return 1;
    }
    return 0;
}

// Linux XP2 RVA 0x2cc6410
int32 IMapFeatureManager::lGetPercentVolcanoesActive(lua_State * L) {
    lua_pushinteger(L, GetSharedInterface(L).GetPercentVolcanoesActive());
    return 1;
}

// Linux XP2 RVA 0x2cc6440
int32 IMapFeatureManager::lGetNumEruptions(lua_State * L) {
    lua_pushinteger(L, GetSharedInterface(L).GetNumEruptions());
    return 1;
}

// Linux XP2 RVA 0x2cc6470
int32 IMapFeatureManager::lGetTotalVolcanoes(lua_State * L) {
    lua_pushinteger(L, GetSharedInterface(L).GetTotalVolcanoes());
    return 1;
}

// Linux XP2 RVA 0x2cc64a0
int32 IMapFeatureManager::lGetNumNormalVolcanoes(lua_State * L) {
    const auto value = GameCore::luaL_optbool(L, 1, false);
    auto& featureManager = GetSharedInterface(L);
    lua_pushinteger(L, featureManager.GetNumNormalVolcanoes(value));
    return 1;
}

// Linux XP2 RVA 0x2cc64e0
int32 IMapFeatureManager::lGetNamedVolcanoes(lua_State * L) {
    auto& featureManager = GetSharedInterface(L);
    const auto numVolcanoes = featureManager.GetNumVolcanoes();
    auto create = ::Lua::Table::Create(L, numVolcanoes, 0);
    for (int i2 = 0; i2 < numVolcanoes; ++i2) {
        const auto volcanoTypeAtIndex = featureManager.GetVolcanoTypeAtIndex(i2);
        if (volcanoTypeAtIndex != static_cast<GameCore::NamedVolcanoTypes>(-1)) {
            auto volcanoLocation = featureManager.GetVolcanoLocation(volcanoTypeAtIndex);
            auto volcanoName = featureManager.GetVolcanoName(volcanoTypeAtIndex);
            auto create2 = ::Lua::Table::Create(L, 0, 4);
            create2["Name"] = volcanoName.toUTF8();
            create2["TypeID"] = static_cast<int>(volcanoTypeAtIndex);
            create2["PlotX"] = volcanoLocation.x;
            create2["PlotY"] = volcanoLocation.y;
            create.SetField<::Lua::Table>(1, create2);
        }
    }
    create.Push();
    return 1;
}

// Linux XP2 RVA 0x2cc6790
int32 IMapFeatureManager::lCanSufferEruption(lua_State * L) {
    int intValue;
    bool result = false;
    if (GameCore::Lua::Utility::GetPlotIndex(L, &intValue, 1, 0, nullptr)) {
        result = GetSharedInterface(L).CanSufferEruption(intValue);
    }
    lua_pushboolean(L, result);
    return 1;
}

// Linux XP2 RVA 0x2cc67f0
int32 IMapFeatureManager::lIsActiveVolcano(lua_State * L) {
    int intValue;
    bool result = false;
    if (GameCore::Lua::Utility::GetPlotIndex(L, &intValue, 1, 0, nullptr)) {
        result = GetSharedInterface(L).IsActive(intValue);
    }
    lua_pushboolean(L, result);
    return 1;
}

// Linux XP2 RVA 0x2cc6850
int32 IMapFeatureManager::lIsVolcanoErupting(lua_State * L) {
    int intValue;
    if (GameCore::Lua::Utility::GetPlotIndex(L, &intValue, 1, 0, nullptr)) {
        auto& featureManager = GetSharedInterface(L);
        GameCore::RandomEventSeverityTypes randomEventSeverityTypes;
        int intValue2;
        const auto erupting = featureManager.IsErupting(intValue, &randomEventSeverityTypes, &intValue2);
        if (erupting) {
            lua_pushboolean(L, erupting);
            lua_pushinteger(L, static_cast<int>(randomEventSeverityTypes));
            lua_pushinteger(L, intValue2);
            return 3;
        }
        lua_pushboolean(L, 0);
        return 1;
    }
    lua_pushboolean(L, 0);
    return 1;
}

// Linux XP2 RVA 0x2cc68e0
int32 IMapFeatureManager::lIsAffectedByEruption(lua_State * L) {
    int intValue;
    if (GameCore::Lua::Utility::GetPlotIndex(L, &intValue, 1, 0, nullptr)) {
        auto& featureManager = GetSharedInterface(L);
        GameCore::RandomEventSeverityTypes randomEventSeverityTypes;
        int intValue2;
        const auto affectedByEruption = featureManager.IsAffectedByEruption(intValue, &randomEventSeverityTypes, &intValue2);
        if (affectedByEruption) {
            lua_pushboolean(L, affectedByEruption);
            lua_pushinteger(L, static_cast<int>(randomEventSeverityTypes));
            lua_pushinteger(L, intValue2);
            return 3;
        }
        lua_pushboolean(L, 0);
        return 1;
    }
    lua_pushboolean(L, 0);
    return 1;
}

} // namespace GameCore::Lua
