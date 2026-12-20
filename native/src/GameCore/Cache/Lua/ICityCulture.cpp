#include "GameCore/Cache/Lua/ICityCulture.hpp"
#include "GameCore/Cache/City/Culture.hpp"
#include "lua_State.hpp"

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x2773e80
const char * ICityCulture::GetTypeName() { return "CacheCityCulture"; }

// Linux XP2 RVA 0x2779cd0
void ICityCulture::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

} // namespace GameCore::Cache::Lua
