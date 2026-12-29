#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.parts/GreatPersonIndividualReference.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.parts/Districts.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/CityOperations/City_Operations_Build.inl"
#include "Reconstruction/inc/GameCore/Lua/Utility/Functions.hpp"
#include "CivTech/Libs/Lua/Lua_Types.parts/Table.inl"
#include "CivTech/Libs/Lua/Lua_Types.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Reconstruction/inc/GameCore/Functions.hpp"
#include "Reconstruction/inc/Localization/String.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Lua/Lua_IMapFeatureManager.h"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Feature_Manager.h"
#include "Civ6/Src/GameCore/Shared/Scripting_Manager.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "Reconstruction/src/GameCore/Lua/API.hpp"
#include "Civ6/Src/GameCore/Shared/Lua_StaticInstance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/IndexList.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Feature_Manager.parts/Volcano.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Sparse_Plot_Vector.inl"
#include "Civ6/Src/GameCore/Shared/Random.inl"
#include "Civ6/Src/GameCore/Shared/Utilities_WeightedVector.inl"
#include "CivTech/Libs/FileSystem/Common/Path_Buffer.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchivePriority.inl"
#include "Reconstruction/src/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableDestructor.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableConstructor.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Reconstruction/src/String/TempT.inl"
#include "CivTech/Libs/Types/Types_List.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorAt.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorCapacity.inl"
#include "CivTech/Libs/Types/Types_Pair.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.inl"
#include "Reconstruction/auto/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchiveHeader.auto.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Feature_Manager.parts/Eruption.auto.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Feature_Manager.parts/IVolcano.auto.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Feature_Manager.parts/Ice.auto.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Feature_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/Shared/Scripting_Manager.inl"

#include "Civ6/Src/GameCore/Shared/XP2/Cache/XP2_Cache_Map_Feature_Manager.h"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2cc6970
static Map::Feature::IManager & GetFeatureManager(lua_State * L) {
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

} // namespace GameCore::Lua

namespace GameCore::Lua {

// Linux XP2 RVA 0x2cc6790
int32 IMapFeatureManager::lCanSufferEruption(lua_State * L) {
    int intValue;
    bool result = false;
    if (GameCore::Lua::Utility::GetPlotIndex(L, &intValue, 1, 0, nullptr)) {
        result = GetFeatureManager(L).CanSufferEruption(intValue);
    }
    lua_pushboolean(L, result);
    return 1;
}

// Linux XP2 RVA 0x2cc6230
int32 IMapFeatureManager::lGetNumActiveVolcanoes(lua_State * L) {
    lua_pushinteger(L, GetFeatureManager(L).GetNumActiveVolcanoes());
    return 1;
}

// Linux XP2 RVA 0x2cc6440
int32 IMapFeatureManager::lGetNumEruptions(lua_State * L) {
    lua_pushinteger(L, GetFeatureManager(L).GetNumEruptions());
    return 1;
}

// Linux XP2 RVA 0x2cc6200
int32 IMapFeatureManager::lGetNumNaturalWonderVolcanoes(lua_State * L) {
    lua_pushinteger(L, GetFeatureManager(L).GetNumNaturalWonderVolcanoes());
    return 1;
}

// Linux XP2 RVA 0x2cc64a0
int32 IMapFeatureManager::lGetNumNormalVolcanoes(lua_State * L) {
    const auto value = GameCore::luaL_optbool(L, 1, false);
    auto& featureManager = GetFeatureManager(L);
    lua_pushinteger(L, featureManager.GetNumNormalVolcanoes(value));
    return 1;
}

// Linux XP2 RVA 0x2cc61d0
int32 IMapFeatureManager::lGetNumVolcanoes(lua_State * L) {
    lua_pushinteger(L, GetFeatureManager(L).GetNumVolcanoes());
    return 1;
}

// Linux XP2 RVA 0x2cc6410
int32 IMapFeatureManager::lGetPercentVolcanoesActive(lua_State * L) {
    lua_pushinteger(L, GetFeatureManager(L).GetPercentVolcanoesActive());
    return 1;
}

// Linux XP2 RVA 0x2cc6470
int32 IMapFeatureManager::lGetTotalVolcanoes(lua_State * L) {
    lua_pushinteger(L, GetFeatureManager(L).GetTotalVolcanoes());
    return 1;
}

// Linux XP2 RVA 0x2cc62f0
int32 IMapFeatureManager::lGetVolcanoName(lua_State * L) {
    int intValue;
    if (GameCore::Lua::Utility::GetPlotIndex(L, &intValue, 1, 0, nullptr)) {
        auto& featureManager = GetFeatureManager(L);
        lua_pushstring(L, featureManager.GetVolcanoName(intValue).toUTF8());
        return 1;
    }
    return 0;
}

// Linux XP2 RVA 0x2cc6380
int32 IMapFeatureManager::lGetVolcanoNameByType(lua_State * L) {
    const auto value = lua_tointeger(L, 1);
    auto& featureManager = GetFeatureManager(L);
    auto volcanoName = featureManager.GetVolcanoName(static_cast<GameCore::NamedVolcanoTypes>(value));
    if (!volcanoName.IsEmpty()) {
        lua_pushstring(L, volcanoName.toUTF8());
        return 1;
    }
    return 0;
}

// Linux XP2 RVA 0x2cc62a0
int32 IMapFeatureManager::lGetVolcanoType(lua_State * L) {
    int intValue;
    lua_pushinteger(L, static_cast<int>((GameCore::Lua::Utility::GetPlotIndex(L, &intValue, 1, 0, nullptr) ? GetFeatureManager(L).GetVolcanoType(intValue) : static_cast<GameCore::NamedVolcanoTypes>(-1))));
    return 1;
}

// Linux XP2 RVA 0x2cc6260
int32 IMapFeatureManager::lGetVolcanoTypeAtIndex(lua_State * L) {
    const auto value = lua_tointeger(L, 1);
    auto& featureManager = GetFeatureManager(L);
    lua_pushinteger(L, static_cast<int>(featureManager.GetVolcanoTypeAtIndex(value)));
    return 1;
}

// Linux XP2 RVA 0x2cc67f0
int32 IMapFeatureManager::lIsActiveVolcano(lua_State * L) {
    int intValue;
    bool result = false;
    if (GameCore::Lua::Utility::GetPlotIndex(L, &intValue, 1, 0, nullptr)) {
        result = GetFeatureManager(L).IsActive(intValue);
    }
    lua_pushboolean(L, result);
    return 1;
}

// Linux XP2 RVA 0x2cc68e0
int32 IMapFeatureManager::lIsAffectedByEruption(lua_State * L) {
    int intValue;
    if (GameCore::Lua::Utility::GetPlotIndex(L, &intValue, 1, 0, nullptr)) {
        auto& featureManager = GetFeatureManager(L);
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

// Linux XP2 RVA 0x2cc6170
int32 IMapFeatureManager::lIsVolcano(lua_State * L) {
    int intValue;
    bool result = false;
    if (GameCore::Lua::Utility::GetPlotIndex(L, &intValue, 1, 0, nullptr)) {
        result = GetFeatureManager(L).IsVolcano(intValue);
    }
    lua_pushboolean(L, result);
    return 1;
}

// Linux XP2 RVA 0x2cc6850
int32 IMapFeatureManager::lIsVolcanoErupting(lua_State * L) {
    int intValue;
    if (GameCore::Lua::Utility::GetPlotIndex(L, &intValue, 1, 0, nullptr)) {
        auto& featureManager = GetFeatureManager(L);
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

} // namespace GameCore::Lua

namespace GameCore::Lua {

// Linux XP2 RVA 0x2cc64e0
int32 IMapFeatureManager::lGetNamedVolcanoes(lua_State * L) {
    auto& featureManager = GetFeatureManager(L);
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

} // namespace GameCore::Lua
