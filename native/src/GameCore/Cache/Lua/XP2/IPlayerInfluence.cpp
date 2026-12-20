#include "GameCore/Cache/Lua/XP2/IPlayerInfluence.hpp"
#include "GameCore/Lua/API.hpp"
#include "GameCore/Lua/ScopedVirtualInstance.inl"

namespace GameCore::Cache::Lua::XP2 {

// Linux XP2 RVA 0x28139f0
void IPlayerInfluence::Register(lua_State* L) {
    if (!ms_pkInitializer) ms_pkInitializer = std::make_unique<IPlayerInfluence>();
}

// Linux XP2 RVA 0x2813a60
void IPlayerInfluence::PushMethods(lua_State* L, int t) {
    GameCore::Cache::Lua::IPlayerInfluence::PushMethods(L, t);
    hks_pushnamedcclosure(L, lIsSuzerainUniqueBonusDisabled, 0, "lIsSuzerainUniqueBonusDisabled", 0);
    lua_setfield(L, t, "IsSuzerainUniqueBonusDisabled");
}

} // namespace GameCore::Cache::Lua::XP2
