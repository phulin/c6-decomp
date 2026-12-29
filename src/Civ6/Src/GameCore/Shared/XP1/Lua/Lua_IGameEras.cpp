#include "Reconstruction/inc/GameCore/Game/Functions.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Reconstruction/inc/GameCore/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/XP1/Lua/Lua_IGameEras.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_Eras.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "Reconstruction/src/GameCore/Lua/API.hpp"
#include "Civ6/Src/GameCore/Shared/Lua_ScopedVirtualInstance.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"
#include "Civ6/Src/GameCore/Core/Common/Game_Capabilities.h"
#include "Civ6/Src/GameCore/Shared/Reflection_BaseInstance.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Eras.inl"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.parts/StaticHeapAllocator.inl"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/FastDelegate1.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchivePriority.inl"
#include "Reconstruction/src/FAutoArchive.inl"
#include "Reconstruction/src/String/Base.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Reconstruction/src/String/Buffer.inl"
#include "Reconstruction/src/String/TempT.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorAt.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorCapacity.inl"
#include "CivTech/Libs/Types/Types_Pair.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.inl"
#include "Reconstruction/auto/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchiveHeader.auto.inl"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.inl"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2cbd080
void IGameEras::Register(lua_State* L) {
    if (!ms_pkInitializer) {
        ms_pkInitializer.reset(new (Platform::GetMemBlockType(),
            C6_SRC_SHARED_XP1_LUA("Lua_IGameEras.cpp"),
            21, 51, 0) IGameEras());
    }
}

// Linux XP2 RVA 0x2cbd100
void IGameEras::PushMethods(lua_State* L, int t) {
    hks_pushnamedcclosure(L, lGetCurrentEra, 0, "lGetCurrentEra", 0);
    lua_setfield(L, t, "GetCurrentEra");
    hks_pushnamedcclosure(L, lChangePlayerEraScore, 0, "lChangePlayerEraScore", 0);
    lua_setfield(L, t, "ChangePlayerEraScore");
}

// Linux XP2 RVA 0x2cbd170
int32 IGameEras::lChangePlayerEraScore(lua_State * L) {
    const auto value = luaL_checkinteger(L, 2);
    const auto value2 = luaL_checkinteger(L, 3);
    if (GameCore::Game::IsInstanced()) {
        GameCore::Game::Eras::Edit().ChangeEraScore(static_cast<GameCore::PlayerTypes>(value), value2, static_cast<GameCore::Game::Eras::EraScoreTypes>(0));
        return 0;
    }
    return 0;
}

// Linux XP2 RVA 0x2cbd0f0
void IGameEras::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

} // namespace GameCore::Lua
