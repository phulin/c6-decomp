#include "GameCore/Lua/IPlayerVisibility.hpp"
#include "GameCore/Lua/IPlayer.hpp"
#include "GameCore/Lua/PlayerReference.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "lua_State.hpp"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2cdeed0
void IPlayerVisibility::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

// Linux XP2 RVA 0x2cdf260
const char * IPlayerVisibility::GetTypeName() { return "PlayerVisibility"; }

} // namespace GameCore::Lua
