#pragma once
#include "GameCore/Lua/Args/Handle.hpp"
#include "GameCore/Lua/Args/Handle.inl"
#include "GameCore/Context/ScriptSystem.inl"
#include "GameCore/Interfaces/IScriptSystem1.hpp"
namespace GameCore::Lua::Args {
inline Handle::Handle(unsigned int uiReserve) : m_Ptr(nullptr) {
    auto * pScriptSystem = Context::Globals::GetScriptSystem();
    if (pScriptSystem) {
        m_Ptr = pScriptSystem->CreateArgs(uiReserve);
    }
}
}
