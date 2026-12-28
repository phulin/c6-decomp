#pragma once
#include "GameCore/Cache/Lua/XP1/ICity.hpp"
#include "auto/GameCore/Cache/Player/Manager.inl"
#include "auto/GameCore/Cache/City/Instance.inl"
#include "GameCore/Cache/Player/Manager.hpp"
#include "GameCore/Cache/Player/Functions.hpp"
#include "GameCore/Cache/Lua/IGovernor.hpp"
#include "GameCore/Cache/Lua/Functions.hpp"
#include "GameCore/Cache/Lua/ICityCulturalIdentity.hpp"
#include "GameCore/Cache/Player/Governors.hpp"
#include "Platform/Memory.hpp"
#include "GameCore/Lua/API.hpp"
#include "GameCore/Lua/ScopedVirtualInstance.inl"
namespace GameCore::Cache::Lua::XP1 {
inline void ICity::Register(lua_State* L) {
    if (!ms_pkInitializer) {
        ms_pkInitializer.reset(new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/XP1/Cache/XP1_Cache_Lua_ICity.cpp",
            38, 51, 0) ICity());
    }
}
}
