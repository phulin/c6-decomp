#include "xp2/GameCore/GameSummary/AutoRegister.hpp"

namespace xp2::GameCore::GameSummary {

// XP2 pending 0x2645760
AutoRegister<xp2::Type<"GameCore::GameSummary::IDataProvider, GameCore::GameSummary::GeneralPlayerDataProvider">>::AutoRegister() {
    /* XP2 assembly
    0x2645760: jmp    1e46840 <void GameCore::GameSummary::Registry<GameCore::GameSummary::IDataProvider>::Register<GameCore::GameSummary::GeneralPlayerDataProvider>()@plt>
    */
    xp2::unimplemented(0x2645760);
}

// XP2 pending 0x2dcba10
AutoRegister<xp2::Type<"GameCore::GameSummary::IDataProvider, GameCore::GameSummary::XP1PlayerDataProvider">>::AutoRegister() {
    /* XP2 assembly
    0x2dcba10: jmp    1f21130 <void GameCore::GameSummary::Registry<GameCore::GameSummary::IDataProvider>::Register<GameCore::GameSummary::XP1PlayerDataProvider>()@plt>
    */
    xp2::unimplemented(0x2dcba10);
}

// XP2 pending 0x2dd1930
AutoRegister<xp2::Type<"GameCore::GameSummary::IDataProvider, GameCore::GameSummary::XP2PlayerDataProvider">>::AutoRegister() {
    /* XP2 assembly
    0x2dd1930: jmp    1f5d5e0 <void GameCore::GameSummary::Registry<GameCore::GameSummary::IDataProvider>::Register<GameCore::GameSummary::XP2PlayerDataProvider>()@plt>
    */
    xp2::unimplemented(0x2dd1930);
}

} // namespace xp2::GameCore::GameSummary
