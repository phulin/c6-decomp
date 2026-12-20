#include "GameCore/Lua/IAiDiplomacy.hpp"
#include "GameCore/AI/Diplomatic.hpp"
#include "lua_State.hpp"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2c9f640
void IAiDiplomacy::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

// Linux XP2 RVA 0x2c9f9a0
const char * IAiDiplomacy::GetTypeName() { return "AiDiplomacy"; }

} // namespace GameCore::Lua
