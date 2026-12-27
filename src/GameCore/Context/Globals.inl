#pragma once
namespace GameCore::Context {

// Linux XP2 RVA 0x1fcc320
inline GameCore::Game::Instance * Globals::GetGame() {
    return ms_pkCurrentGame;
}

// Linux XP2 RVA 0x206d4f0
inline GameCore::Context::Instance * Globals::GetContext() {
    return ms_pkCurrentContext;
}

} // namespace GameCore::Context
