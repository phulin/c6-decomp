#include "GameCore/Lua/IPlayerCities.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Lua/ICity.hpp"
#include "GameCore/Player/Cities.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Unit/Operations/TeleportTo.hpp"
#include "lua_State.hpp"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2cd61f0
const char * IPlayerCities::GetTypeName() { return "PlayerCities"; }

// Linux XP2 RVA 0x2cd68d0
void IPlayerCities::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

} // namespace GameCore::Lua
