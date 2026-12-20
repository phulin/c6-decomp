#include "GameCore/Lua/IBarbarianTribes.hpp"
#include "GameCore/Barbarian/Manager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Map/Improvement/Builder.hpp"
#include "lua_State.hpp"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2ca08b0
void IBarbarianTribes::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

// Linux XP2 RVA 0x2ca0a90
const char * IBarbarianTribes::GetTypeName() { return "IBarbarianTribes"; }

} // namespace GameCore::Lua
