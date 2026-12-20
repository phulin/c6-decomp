#include "GameCore/Lua/IGameHeroesManager.hpp"
#include "GameCore/Game/HeroesManager.hpp"
#include "lua_State.hpp"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2cb55e0
const char * IGameHeroesManager::GetTypeName() { return "GameHeroesManager"; }

// Linux XP2 RVA 0x2cbdd20
void IGameHeroesManager::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

} // namespace GameCore::Lua
