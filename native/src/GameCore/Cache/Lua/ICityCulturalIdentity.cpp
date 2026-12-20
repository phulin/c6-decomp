#include "GameCore/Cache/Lua/ICityCulturalIdentity.hpp"
#include "GameCore/Cache/City/CulturalIdentity.hpp"
#include "lua_State.hpp"

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x2776b00
void ICityCulturalIdentity::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

// Linux XP2 RVA 0x2779b40
const char * ICityCulturalIdentity::GetTypeName() { return "CacheCityCulturalIdentity"; }

} // namespace GameCore::Cache::Lua
