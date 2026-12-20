#include "GameCore/Lua/IUnitAbility.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "lua_State.hpp"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2ce3a00
const char * IUnitAbility::GetTypeName() { return "UnitAbility"; }

// Linux XP2 RVA 0x2ce3eb0
void IUnitAbility::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

} // namespace GameCore::Lua
