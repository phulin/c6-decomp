#include "Lua/Details/Functions.hpp"
#include "GameCore/Lua/Utility/Functions.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/PlotCoord.hpp"
#include "lua_State.hpp"

namespace Lua::Details {

// Linux XP2 RVA 0x2ce7730
void Push(lua_State * L, const ::String::Basic & value) {
    Push(L, value.c_str());
}

} // namespace Lua::Details
