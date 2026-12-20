#include "GameCore/Lua/ICityCitizens.hpp"
#include "GameCore/City/Citizens.hpp"
#include "GameCore/City/Commands/Manager.hpp"
#include "GameCore/City/Instance.hpp"
#include "lua_State.hpp"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2ca3090
const char * ICityCitizens::GetTypeName() { return "CityCitizens"; }

// Linux XP2 RVA 0x2ca44f0
void ICityCitizens::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

} // namespace GameCore::Lua
