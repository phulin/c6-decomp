#include "GameCore/Lua/IPlayerGreatPeoplePoints.hpp"
#include "GameCore/Player/GreatPeoplePoints.hpp"
#include "lua_State.hpp"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2cd62b0
const char * IPlayerGreatPeoplePoints::GetTypeName() { return "PlayerGreatPeoplePoints"; }

// Linux XP2 RVA 0x2cda280
void IPlayerGreatPeoplePoints::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

} // namespace GameCore::Lua
