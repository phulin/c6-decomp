#include "GameCore/Lua/IPlayer.hpp"
#include "GameCore/AI/Religious.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Lua/IPlayerCities.hpp"
#include "GameCore/Lua/IPlayerCulture.hpp"
#include "GameCore/Lua/IPlayerDiplomacy.hpp"
#include "GameCore/Lua/IPlayerDistricts.hpp"
#include "GameCore/Lua/IPlayerEras.hpp"
#include "GameCore/Lua/IPlayerGreatPeoplePoints.hpp"
#include "GameCore/Lua/IPlayerInfluence.hpp"
#include "GameCore/Lua/IPlayerReligion.hpp"
#include "GameCore/Lua/IPlayerResources.hpp"
#include "GameCore/Lua/IPlayerStats.hpp"
#include "GameCore/Lua/IPlayerTechs.hpp"
#include "GameCore/Lua/IPlayerTrade.hpp"
#include "GameCore/Lua/IPlayerTreasury.hpp"
#include "GameCore/Lua/IPlayerUnits.hpp"
#include "GameCore/Lua/PlayerReference.hpp"
#include "GameCore/Map/Route/Builder.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Stats.hpp"
#include "lua_State.hpp"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2cd1cf0
void IPlayer::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

// Linux XP2 RVA 0x2cd33b0
const char * IPlayer::GetTypeName() { return "Player"; }

} // namespace GameCore::Lua
