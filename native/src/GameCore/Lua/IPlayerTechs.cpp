#include "GameCore/Lua/IPlayerTechs.hpp"
#include "GameCore/Map/Route/Builder.hpp"
#include "GameCore/Player/Techs.hpp"
#include "lua_State.hpp"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2cd6220
const char * IPlayerTechs::GetTypeName() { return "PlayerTechs"; }

// Linux XP2 RVA 0x2cdd240
void IPlayerTechs::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

} // namespace GameCore::Lua
