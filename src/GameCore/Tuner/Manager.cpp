#include "GameCore/Tuner/Manager.hpp"
#include "Path/FixedBuffer.inl"
#include "Types/List.inl"
#include "String/Buffer.inl"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Interfaces/IScriptSystem1.hpp"
#include "lua_State.hpp"
#include "au/GameCore/Tuner/Manager.cpp.h"

namespace GameCore::Tuner {

// Linux XP2 RVA 0x2d56390
Manager::Manager() : m_pkPrimaryLuaState(nullptr) {}

// Linux XP2 RVA 0x2d563a0
Manager::~Manager() {
    Uninitialize();
}

// Linux XP2 RVA 0x2d563e0
void Manager::Uninitialize() {
    auto* scripts = Context::Globals::GetScriptSystem();
    if (m_pkPrimaryLuaState) {
        scripts->FreeLuaThread(m_pkPrimaryLuaState);
        m_pkPrimaryLuaState = nullptr;
    }
    for (auto it = m_aLuaStates.begin(); it != m_aLuaStates.end(); ++it)
        scripts->FreeLuaThread((*it).m_pkState);
    m_aLuaStates.clear();
}

// Linux XP2 RVA 0x2d564b0
void Manager::Initialize() {
    Uninitialize();
    auto* scripts = Context::Globals::GetScriptSystem();
    m_pkPrimaryLuaState = scripts->CreateLuaThread("GameCore_Tuner", true);
    if (m_pkPrimaryLuaState) scripts->ExposeStateToTuner(m_pkPrimaryLuaState);
}

// Linux XP2 RVA 0x2d56c70
Manager::StateEntry::StateEntry() {
    m_pkState = nullptr;
}

} // namespace GameCore::Tuner
