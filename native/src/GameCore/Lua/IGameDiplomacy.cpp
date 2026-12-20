#include "GameCore/Lua/IGameDiplomacy.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "lua_State.hpp"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2cb55b0
const char * IGameDiplomacy::GetTypeName() { return "GameDiplomacy"; }

// Linux XP2 RVA 0x2cb7940
void IGameDiplomacy::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

// Linux XP2 RVA 0x2cb79b0
int32 IGameDiplomacy::lSetAlliesShareVisFlag(lua_State * L) {
    return BasicLuaMethod(L, &Game::DiplomaticRelations::SetAlliesShareVisFlag);
}

} // namespace GameCore::Lua
