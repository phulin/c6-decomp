#include "GameCore/Lua/Args/Handle.hpp"

#include "GameCore/Context/Globals.hpp"
#include "GameCore/Interfaces/ScriptSystem.hpp"

namespace GameCore::Lua::Args {

// Linux XP2 RVA 0x2171670
GameCore::Interfaces::IScriptSystemArgs1 * Handle::get() const {
    return m_Ptr;
}

// Linux XP2 RVA 0x21de280
GameCore::Interfaces::IScriptSystemArgs1 * Handle::operator->() const {
    return m_Ptr;
}

// Linux XP2 RVA 0x2d3e750
Handle::Handle() : m_Ptr(nullptr) {
    if (auto* scripts = Context::Globals::GetScriptSystem()) m_Ptr = scripts->CreateArgs();
}

// Linux XP2 RVA 0x2d3e780
Handle::Handle(unsigned int uiReserve) : m_Ptr(nullptr) {
    if (auto* scripts = Context::Globals::GetScriptSystem()) m_Ptr = scripts->CreateArgs(uiReserve);
}

// Linux XP2 RVA 0x2d3e7b0
Handle::~Handle() {
    if (auto* scripts = Context::Globals::GetScriptSystem()) scripts->DestroyArgs(m_Ptr);
}

} // namespace GameCore::Lua::Args
