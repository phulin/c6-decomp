#include "xp2/GameCore/Game/Climate/AtmosphereModel.hpp"

namespace xp2::GameCore::Game::Climate {

// XP2 pending 0x2730ce0
AtmosphereModel::AtmosphereModel() {
    /* XP2 assembly
    0x2730ce0: mov    rax,QWORD PTR [rsi]
    0x2730ce3: mov    QWORD PTR [rdi],rax
    0x2730ce6: ret
    */
    xp2::unimplemented(0x2730ce0);
}

// XP2 pending 0x2730dd0
AtmosphereModel::~AtmosphereModel() {
    /* XP2 assembly
    0x2730dd0: ret
    */
    xp2::unimplemented(0x2730dd0);
}

// XP2 pending 0x2c87bc0
GameCore::FixedPoint AtmosphereModel::GetCurrentAverageTemperature() const {
    /* XP2 assembly
    0x2c87bc0: push   rbx
    0x2c87bc1: mov    rbx,rdi
    0x2c87bc4: mov    rax,QWORD PTR [rsi]
    0x2c87bc7: add    rsi,QWORD PTR [rax-0x18]
    0x2c87bcb: call   1e6b6e0 <GameCore::Game::Climate::ClimateData::GetCurrentAverageTemperature() const@plt>
    0x2c87bd0: mov    rax,rbx
    0x2c87bd3: pop    rbx
    0x2c87bd4: ret
    */
    xp2::unimplemented(0x2c87bc0);
}

// XP2 pending 0x2c87be0
int AtmosphereModel::GetTotalForestedTiles() const {
    /* XP2 assembly
    0x2c87be0: mov    rax,QWORD PTR [rdi]
    0x2c87be3: add    rdi,QWORD PTR [rax-0x18]
    0x2c87be7: jmp    1eaa130 <GameCore::Game::Climate::ClimateData::GetTotalForestedTiles() const@plt>
    */
    xp2::unimplemented(0x2c87be0);
}

// XP2 pending 0x2c87bf0
int AtmosphereModel::GetCumulativeDeforestationPoints() const {
    /* XP2 assembly
    0x2c87bf0: mov    rax,QWORD PTR [rdi]
    0x2c87bf3: add    rdi,QWORD PTR [rax-0x18]
    0x2c87bf7: jmp    1e209f0 <GameCore::Game::Climate::ClimateData::GetCumulativeDeforestationPoints() const@plt>
    */
    xp2::unimplemented(0x2c87bf0);
}

// XP2 pending 0x2c87c00
GameCore::DeforestationTypes AtmosphereModel::GetDeforestationType() const {
    /* XP2 assembly
    0x2c87c00: mov    rax,QWORD PTR [rdi]
    0x2c87c03: add    rdi,QWORD PTR [rax-0x18]
    0x2c87c07: jmp    1f783f0 <GameCore::Game::Climate::ClimateData::GetDeforestationType() const@plt>
    */
    xp2::unimplemented(0x2c87c00);
}

// XP2 pending 0x2c87c10
int AtmosphereModel::GetNextIceLossTurns() const {
    /* XP2 assembly
    0x2c87c10: mov    rax,QWORD PTR [rdi]
    0x2c87c13: add    rdi,QWORD PTR [rax-0x18]
    0x2c87c17: jmp    1f44760 <GameCore::Game::Climate::ClimateData::GetNextIceLossTurns() const@plt>
    */
    xp2::unimplemented(0x2c87c10);
}

// XP2 pending 0x2c87c20
int AtmosphereModel::GetNextSeaLevelRiseTurns() const {
    /* XP2 assembly
    0x2c87c20: mov    rax,QWORD PTR [rdi]
    0x2c87c23: add    rdi,QWORD PTR [rax-0x18]
    0x2c87c27: jmp    1ea6880 <GameCore::Game::Climate::ClimateData::GetNextSeaLevelRiseTurns() const@plt>
    */
    xp2::unimplemented(0x2c87c20);
}

} // namespace xp2::GameCore::Game::Climate
