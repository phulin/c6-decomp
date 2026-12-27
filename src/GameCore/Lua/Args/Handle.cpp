#include "GameCore/Lua/Args/Handle.inl"
#include "GameCore/Context/ScriptSystem.inl"
#include "GameCore/Interfaces/IScriptSystem1.hpp"
#include "au/GameCore/Lua/Args/Handle.cpp.h"

namespace GameCore::Lua::Args {

// Linux XP2 RVA 0x2d3e750
Handle::Handle() : m_Ptr(nullptr) {
    auto * pScriptSystem = Context::Globals::GetScriptSystem();
    if (pScriptSystem) {
        m_Ptr = pScriptSystem->CreateArgs();
    }
}

// Linux XP2 RVA 0x2d3e780
Handle::Handle(unsigned int uiReserve) : m_Ptr(nullptr) {
    auto * pScriptSystem = Context::Globals::GetScriptSystem();
    if (pScriptSystem) {
        m_Ptr = pScriptSystem->CreateArgs(uiReserve);
    }
}

// Linux XP2 RVA 0x2d3e7b0
Handle::~Handle() {
    auto * pScriptSystem = Context::Globals::GetScriptSystem();
    if (pScriptSystem) {
        pScriptSystem->DestroyArgs(m_Ptr);
    }
}

} // namespace GameCore::Lua::Args
