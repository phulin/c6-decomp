#include "GameCore/Lua/ICity.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Lua/ICityBuildQueue.hpp"
#include "GameCore/Lua/ICityCitizens.hpp"
#include "GameCore/Lua/ICityReligion.hpp"
#include "lua_State.hpp"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2ca12e0
const char * ICity::GetTypeName() { return "City"; }

// Linux XP2 RVA 0x2ca1460
void ICity::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

} // namespace GameCore::Lua
