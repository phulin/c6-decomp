#include "GameCore/Lua/IUnitGreatPerson.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/GreatPersonIndividual.hpp"
#include "GameCore/Unit/GreatPerson.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "lua_State.hpp"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2ce39e0
const char * IUnitGreatPerson::GetTypeName() { return "Unit::GreatPerson"; }

// Linux XP2 RVA 0x2ce4790
void IUnitGreatPerson::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

} // namespace GameCore::Lua
