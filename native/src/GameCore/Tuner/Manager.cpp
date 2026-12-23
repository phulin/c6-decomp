#include "GameCore/Tuner/Manager.hpp"
#include "Types/List.inl"
#include "GameCore/Context/Globals.hpp"
#include "lua_State.hpp"

namespace GameCore::Tuner {

// Linux XP2 RVA 0x2d56390
Manager::Manager() : m_pkPrimaryLuaState(nullptr) {}

// Linux XP2 RVA 0x2d563a0
Manager::~Manager() {
    Uninitialize();
}

// Linux XP2 RVA 0x2d56c70
Manager::StateEntry::StateEntry() {
    m_pkState = nullptr;
}

} // namespace GameCore::Tuner
