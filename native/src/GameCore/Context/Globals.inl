namespace GameCore::Context {

// Linux XP2 RVA 0x1fcc320
inline GameCore::Game::Instance * Globals::GetGame() {
    return ms_pkCurrentGame;
}

} // namespace GameCore::Context
