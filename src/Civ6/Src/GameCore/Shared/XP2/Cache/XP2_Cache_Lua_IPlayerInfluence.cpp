#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Influence.h"
#include "Civ6/Src/GameCore/Shared/XP2/Cache/XP2_Cache_Lua_IPlayerInfluence.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Reconstruction/src/GameCore/Lua/API.hpp"
#include "Civ6/Src/GameCore/Shared/Lua_ScopedVirtualInstance.inl"
#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IPlayerInfluence.inl"
#include "Civ6/Src/GameCore/Shared/XP2/Cache/XP2_Cache_Lua_IPlayerInfluence.inl"

namespace GameCore::Cache::Lua::XP2 {

// Linux XP2 RVA 0x28139f0
void IPlayerInfluence::Register(lua_State* L) {
    if (!ms_pkInitializer) {
        ms_pkInitializer.reset(new (Platform::GetMemBlockType(),
            C6_SRC_SHARED_XP2_CACHE("XP2_Cache_Lua_IPlayerInfluence.cpp"),
            19, 51, 0) IPlayerInfluence());
    }
}

// Linux XP2 RVA 0x2813a60
void IPlayerInfluence::PushMethods(lua_State* L, int t) {
    GameCore::Cache::Lua::IPlayerInfluence::PushMethods(L, t);
    hks_pushnamedcclosure(L, lIsSuzerainUniqueBonusDisabled, 0, "lIsSuzerainUniqueBonusDisabled", 0);
    lua_setfield(L, t, "IsSuzerainUniqueBonusDisabled");
}

} // namespace GameCore::Cache::Lua::XP2
