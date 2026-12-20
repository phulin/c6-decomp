#include "GameCore/Cache/Lua/IGameHeroesManager.hpp"
#include "GameCore/Cache/Game/HeroesManager.hpp"
#include "lua_State.hpp"

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x278b220
const char * IGameHeroesManager::GetTypeName() { return "CacheGameHeroesManager"; }

// Linux XP2 RVA 0x278fb50
void IGameHeroesManager::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

} // namespace GameCore::Cache::Lua
