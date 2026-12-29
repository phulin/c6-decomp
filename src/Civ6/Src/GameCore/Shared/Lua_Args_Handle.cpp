#include "Civ6/Src/GameCore/Shared/Lua_Args_Handle.parts/Handle.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/ScriptSystem.inl"
#include "Reconstruction/src/GameCore/Interfaces/IScriptSystem1.hpp"
#include "au/GameCore/Lua/Args/Handle.cpp.h"

namespace GameCore::Lua::Args {

// Linux XP2 RVA 0x2d3e750
Handle::Handle() : m_Ptr(nullptr) {
    auto * pScriptSystem = Context::Globals::GetScriptSystem();
    if (pScriptSystem) {
        m_Ptr = pScriptSystem->CreateArgs();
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
