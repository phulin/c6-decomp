#include "GameCore/Lua/Args/Handle.hpp"
#include "GameCore/Context/Globals.hpp"

namespace GameCore::Lua::Args {

// Linux XP2 RVA 0x2171670
GameCore::Interfaces::IScriptSystemArgs1 * Handle::get() const {
    return m_Ptr;
}

} // namespace GameCore::Lua::Args
