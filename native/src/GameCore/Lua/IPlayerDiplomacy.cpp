#include "GameCore/Lua/IPlayerDiplomacy.hpp"
#include "GameCore/Diplomacy/Deal/Item/Agreements.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/Processor.hpp"
#include "lua_State.hpp"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2cd6270
const char * IPlayerDiplomacy::GetTypeName() { return "PlayerDiplomacy"; }

// Linux XP2 RVA 0x2cd88e0
void IPlayerDiplomacy::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

} // namespace GameCore::Lua
