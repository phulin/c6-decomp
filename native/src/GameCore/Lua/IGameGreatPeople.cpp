#include "GameCore/Lua/IGameGreatPeople.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Era.hpp"
#include "GameCore/Definition/GreatPersonClass.hpp"
#include "GameCore/Definition/GreatPersonIndividual.hpp"
#include "GameCore/Game/GreatPeople.hpp"
#include "lua_State.hpp"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2cb55c0
const char * IGameGreatPeople::GetTypeName() { return "GameGreatPeople"; }

// Linux XP2 RVA 0x2cbd880
void IGameGreatPeople::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

// Linux XP2 RVA 0x2cbd890
int32 IGameGreatPeople::lIsClassAvailable(lua_State * L) {
    return BasicLuaMethod(L, &Game::GreatPeople::IsClassAvailable);
}

} // namespace GameCore::Lua
