#pragma once
#include "Civ6/Src/GameCore/Shared/Lua_Args_Handle.h"
#include "Civ6/Src/GameCore/Shared/Lua_Args_Handle.parts/Handle.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/ScriptSystem.inl"
#include "Reconstruction/src/GameCore/Interfaces/IScriptSystem1.hpp"
namespace GameCore::Lua::Args {
inline Handle::Handle(unsigned int uiReserve) : m_Ptr(nullptr) {
    auto * pScriptSystem = Context::Globals::GetScriptSystem();
    if (pScriptSystem) {
        m_Ptr = pScriptSystem->CreateArgs(uiReserve);
    }
}
}
