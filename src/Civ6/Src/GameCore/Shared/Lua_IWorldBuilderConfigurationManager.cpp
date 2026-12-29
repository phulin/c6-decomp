#include "Reconstruction/src/GameCore/Interfaces/IScriptSystem1.hpp"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Value_Manager.parts/ValueEntry.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/ScriptSystem.inl"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Value_Manager.h"
#include "Reconstruction/inc/GameCore/Functions.hpp"
#include "Reconstruction/inc/GameCore/Lua/Utility/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.auto.inl"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Value_Manager.parts/ValueEntry.auto.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.hpp"
#include "Civ6/Src/GameCore/Shared/Lua_IWorldBuilderConfigurationManager.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Configuration_Manager.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "Reconstruction/src/GameCore/Lua/API.hpp"
#include "Civ6/Src/GameCore/Shared/Lua_ScopedInstance.inl"
#include "Reconstruction/inc/value_type.hpp"
#include "Reconstruction/src/MSVC2012.inl"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Value_Manager.parts/ChangedObjectEntry.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Manager.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Value_Manager.parts/ValueChangeHandler.inl"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Value_Manager.parts/ValueChangedEntry.inl"
#include "Reconstruction/inc/Data/TypedVariantManager.hpp"
#include "Civ6/Src/GameCore/Shared/Lua_IWorldBuilderConfigurationManager.inl"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2d403a0
void IWorldBuilderConfigurationManager::PushMethods(lua_State* L, int t) {
    hks_pushnamedcclosure(L, lGetMapValues, 0, "lGetMapValues", 0);
    lua_setfield(L, t, "GetMapValues");
    hks_pushnamedcclosure(L, lGetMapValue, 0, "lGetMapValue", 0);
    lua_setfield(L, t, "GetMapValue");
    hks_pushnamedcclosure(L, lSetMapValue, 0, "lSetMapValue", 0);
    lua_setfield(L, t, "SetMapValue");
}

// Linux XP2 RVA 0x2d40720
int32 IWorldBuilderConfigurationManager::lGetMapValue(lua_State * L) {
    GameCore::WorldBuilder::ValueEntry * result;
    GetInstance(L, 1, true);
    const auto numberOrHash = GameCore::Lua::Utility::GetNumberOrHash(L, 1);
    if (lua_gettop(L) >= 2) {
        result = const_cast<GameCore::WorldBuilder::ValueEntry *>((lua_isstring(L, 2) != 0 ? &GameCore::WorldBuilder::Configuration::Manager::GetInstance().GetMapValue(numberOrHash, lua_tostring(L, 4)) : &GameCore::WorldBuilder::Configuration::Manager::GetInstance().GetMapValue(numberOrHash)));
    } else {
        auto& instance = GameCore::WorldBuilder::Configuration::Manager::GetInstance();
        result = const_cast<GameCore::WorldBuilder::ValueEntry *>(&instance.GetMapValue(numberOrHash));
    }
    auto* scriptSystem = GameCore::Context::Globals::GetScriptSystem();
    scriptSystem->PushDataVariantValue(L, result->GetValue());
    return 1;
}

// Linux XP2 RVA 0x2d407e0
int32 IWorldBuilderConfigurationManager::lSetMapValue(lua_State * L) {
    GetInstance(L, 1, true);
    const auto numberOrHash = GameCore::Lua::Utility::GetNumberOrHash(L, 2);
    if (lua_gettop(L) >= 3) {
        GameCore::WorldBuilder::ValueEntry valueEntry;
        if (lua_isnumber(L, 3) != 0) {
            valueEntry.SetValue(Data::TypedVariant(lua_tointeger(L, 3)));
        } else {
            valueEntry.SetValue(lua_tostring(L, 3));
        }
        GameCore::WorldBuilder::Configuration::Manager::GetInstance().SetMapValue(numberOrHash, std::move(valueEntry));
        return 0;
    }
    return 0;
}

// Linux XP2 RVA 0x2d408d0
void IWorldBuilderConfigurationManager::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

} // namespace GameCore::Lua
