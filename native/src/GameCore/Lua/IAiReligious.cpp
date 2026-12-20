#include "GameCore/Lua/IAiReligious.hpp"
#include "GameCore/AI/Religious.hpp"
#include "lua_State.hpp"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2ca0350
void IAiReligious::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

// Linux XP2 RVA 0x2ca04f0
const char * IAiReligious::GetTypeName() { return "AiReligious"; }

} // namespace GameCore::Lua
