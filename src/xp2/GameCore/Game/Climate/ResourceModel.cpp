#include "xp2/GameCore/Game/Climate/ResourceModel.hpp"

namespace xp2::GameCore::Game::Climate {

// XP2 pending 0x2730cf0
ResourceModel::ResourceModel() {
    /* XP2 assembly
    0x2730cf0: mov    rax,QWORD PTR [rsi]
    0x2730cf3: mov    QWORD PTR [rdi],rax
    0x2730cf6: ret
    */
    xp2::unimplemented(0x2730cf0);
}

// XP2 pending 0x2730dc0
ResourceModel::~ResourceModel() {
    /* XP2 assembly
    0x2730dc0: ret
    */
    xp2::unimplemented(0x2730dc0);
}

// XP2 pending 0x2c87c30
int ResourceModel::GetPlayerResourceConsumption(GameCore::PlayerTypes ePlayer, GameCore::ResourceTypes eResource, bool bLastTurn) const {
    /* XP2 assembly
    0x2c87c30: mov    rax,QWORD PTR [rdi]
    0x2c87c33: add    rdi,QWORD PTR [rax-0x18]
    0x2c87c37: jmp    1e62cc0 <GameCore::Game::Climate::ClimateData::GetPlayerResourceConsumption(GameCore::PlayerTypes, GameCore::ResourceTypes, bool) const@plt>
    */
    xp2::unimplemented(0x2c87c30);
}

// XP2 pending 0x2c87c50
int ResourceModel::GetPlayerResourceCO2Footprint(GameCore::PlayerTypes ePlayer, GameCore::ResourceTypes eResource, bool bLastTurn) const {
    /* XP2 assembly
    0x2c87c50: mov    rax,QWORD PTR [rdi]
    0x2c87c53: add    rdi,QWORD PTR [rax-0x18]
    0x2c87c57: jmp    1f47d90 <GameCore::Game::Climate::ClimateData::GetPlayerResourceCO2Footprint(GameCore::PlayerTypes, GameCore::ResourceTypes, bool) const@plt>
    */
    xp2::unimplemented(0x2c87c50);
}

// XP2 pending 0x2c87c60
int ResourceModel::GetPlayerCarbonSequestered(GameCore::PlayerTypes ePlayer) const {
    /* XP2 assembly
    0x2c87c60: mov    rax,QWORD PTR [rdi]
    0x2c87c63: add    rdi,QWORD PTR [rax-0x18]
    0x2c87c67: jmp    1e00600 <GameCore::Game::Climate::ClimateData::GetPlayerCarbonSequestered(GameCore::PlayerTypes) const@plt>
    */
    xp2::unimplemented(0x2c87c60);
}

// XP2 pending 0x2cb7330
int ResourceModel::GetPlayerRawResourceConsumption(GameCore::PlayerTypes ePlayer, GameCore::ResourceTypes eResource, bool bLastTurn) const {
    /* XP2 assembly
    0x2cb7330: mov    rax,QWORD PTR [rdi]
    0x2cb7333: add    rdi,QWORD PTR [rax-0x18]
    0x2cb7337: jmp    1ec1e00 <GameCore::Game::Climate::ClimateData::GetPlayerRawResourceConsumption(GameCore::PlayerTypes, GameCore::ResourceTypes, bool) const@plt>
    */
    xp2::unimplemented(0x2cb7330);
}

} // namespace xp2::GameCore::Game::Climate
