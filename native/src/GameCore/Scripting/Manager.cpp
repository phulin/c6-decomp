#include "GameCore/Scripting/Manager.hpp"
#include "Types/List.inl"
#include "GameCore/Context/Globals.hpp"
#include "lua_State.hpp"
#include "GameCore/Context/Instance.hpp"

// Linux XP2 RVA 0x2d4d180
void GameCore::Scripting::Manager::StartupGame() {
}

namespace GameCore::Scripting {

// Linux XP2 RVA 0x2d4d090
Manager::~Manager() { Uninitialize(); }

// Linux XP2 RVA 0x2d4d170
bool Manager::Initialize() {
    Uninitialize();
    return true;
}

// Linux XP2 RVA 0x2d4d190
void Manager::ShutdownGame() { Uninitialize(); }

// Linux XP2 RVA 0x2d4d630
GameCore::Scripting::Manager & Manager::GetInstance() {
    return Context::Globals::GetContext()->GetScripting();
}

// Linux XP2 RVA 0x2d4d7e0
Manager::StateEntry::StateEntry()
    : m_pkState(nullptr) {}

} // namespace GameCore::Scripting

namespace GameCore::Scripting {

// Linux XP2 RVA 0x2d4d080
Manager::Manager() = default;

} // namespace GameCore::Scripting
