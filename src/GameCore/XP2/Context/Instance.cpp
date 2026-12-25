#include "GameCore/XP2/Context/Instance.hpp"
#include "GameCore/XP2/Game/Instance.hpp"
#include "Platform/Memory.hpp"

namespace GameCore::XP2::Context {

constexpr const char* source =
    "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Target/Target_Context_Instance.cpp";

// Linux XP2 RVA 0x2d769b0
Instance::Instance() {}

// Linux XP2 RVA 0x2d769d0
GameCore::Game::Instance* Instance::CreateGame() {
    return new (Platform::GetMemBlockType(), source, 0x2b, 0x33, 0)
        GameCore::XP2::Game::Instance(this);
}

// Linux XP2 RVA 0x2d76ac0
void GameCore::XP2::Context::Instance::RegisterComponents(uint) {}

} // namespace GameCore::XP2::Context
