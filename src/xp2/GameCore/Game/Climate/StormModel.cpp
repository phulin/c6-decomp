#include "xp2/GameCore/Game/Climate/StormModel.hpp"
#include "xp2/GameCore/StormID.hpp"

namespace xp2::GameCore::Game::Climate {

// XP2 pending 0x2730d00
StormModel::StormModel() {
    /* XP2 assembly
    0x2730d00: mov    rax,QWORD PTR [rsi]
    0x2730d03: mov    QWORD PTR [rdi],rax
    0x2730d06: ret
    */
    xp2::unimplemented(0x2730d00);
}

// XP2 pending 0x2730db0
StormModel::~StormModel() {
    /* XP2 assembly
    0x2730db0: ret
    */
    xp2::unimplemented(0x2730db0);
}

// XP2 pending 0x2c87c70
int StormModel::GetNumStorms(GameCore::RandomEventTypes eEvent, GameCore::RandomEventSeverityTypes eSeverity) const {
    /* XP2 assembly
    0x2c87c70: mov    rax,QWORD PTR [rdi]
    0x2c87c73: add    rdi,QWORD PTR [rax-0x18]
    0x2c87c77: jmp    1ef0740 <GameCore::Game::Climate::ClimateData::GetNumStorms(GameCore::RandomEventTypes, GameCore::RandomEventSeverityTypes) const@plt>
    */
    xp2::unimplemented(0x2c87c70);
}

// XP2 pending 0x2c87c90
int StormModel::GetNumStorms() const {
    /* XP2 assembly
    0x2c87c90: mov    rax,QWORD PTR [rdi]
    0x2c87c93: add    rdi,QWORD PTR [rax-0x18]
    0x2c87c97: jmp    1f04950 <GameCore::Game::Climate::ClimateData::GetNumStorms() const@plt>
    */
    xp2::unimplemented(0x2c87c90);
}

// XP2 pending 0x2c87ca0
int StormModel::GetNumActiveStorms(GameCore::RandomEventTypes eEvent, GameCore::RandomEventSeverityTypes eSeverity) const {
    /* XP2 assembly
    0x2c87ca0: mov    rax,QWORD PTR [rdi]
    0x2c87ca3: add    rdi,QWORD PTR [rax-0x18]
    0x2c87ca7: jmp    1e1b400 <GameCore::Game::Climate::ClimateData::GetNumActiveStorms(GameCore::RandomEventTypes, GameCore::RandomEventSeverityTypes) const@plt>
    */
    xp2::unimplemented(0x2c87ca0);
}

// XP2 pending 0x2c87cb0
int StormModel::GetNumActiveStorms() const {
    /* XP2 assembly
    0x2c87cb0: mov    rax,QWORD PTR [rdi]
    0x2c87cb3: add    rdi,QWORD PTR [rax-0x18]
    0x2c87cb7: jmp    1e75ed0 <GameCore::Game::Climate::ClimateData::GetNumActiveStorms() const@plt>
    */
    xp2::unimplemented(0x2c87cb0);
}

// XP2 pending 0x2c87cc0
GameCore::RandomEventTypes StormModel::GetActiveStormTypeAtPlot(int iPlotIndex) const {
    /* XP2 assembly
    0x2c87cc0: mov    rax,QWORD PTR [rdi]
    0x2c87cc3: add    rdi,QWORD PTR [rax-0x18]
    0x2c87cc7: jmp    1ee0660 <GameCore::Game::Climate::ClimateData::GetActiveStormTypeAtPlot(int) const@plt>
    */
    xp2::unimplemented(0x2c87cc0);
}

// XP2 pending 0x2c87cd0
GameCore::StormID StormModel::GetActiveStormIDAtPlot(int iPlotIndex) const {
    /* XP2 assembly
    0x2c87cd0: push   rbx
    0x2c87cd1: mov    rbx,rdi
    0x2c87cd4: mov    rax,QWORD PTR [rsi]
    0x2c87cd7: add    rsi,QWORD PTR [rax-0x18]
    0x2c87cdb: call   1f25640 <GameCore::Game::Climate::ClimateData::GetActiveStormIDAtPlot(int) const@plt>
    0x2c87ce0: mov    rax,rbx
    0x2c87ce3: pop    rbx
    0x2c87ce4: ret
    */
    xp2::unimplemented(0x2c87cd0);
}

// XP2 pending 0x2c87cf0
GameCore::StormID StormModel::GetNextActiveStorm(const GameCore::StormID kID) const {
    /* XP2 assembly
    0x2c87cf0: push   r15
    0x2c87cf2: push   r14
    0x2c87cf4: push   rbx
    0x2c87cf5: sub    rsp,0x10
    0x2c87cf9: mov    rbx,rsi
    0x2c87cfc: mov    r14,rdi
    0x2c87cff: mov    rax,QWORD PTR [rbx]
    0x2c87d02: add    rbx,QWORD PTR [rax-0x18]
    0x2c87d06: lea    r15,[rsp+0x8]
    0x2c87d0b: mov    rdi,r15
    0x2c87d0e: mov    rsi,rdx
    0x2c87d11: call   1f48000 <GameCore::StormID::StormID(GameCore::StormID const&)@plt>
    0x2c87d16: mov    rdi,r14
    0x2c87d19: mov    rsi,rbx
    0x2c87d1c: mov    rdx,r15
    0x2c87d1f: call   1f8a920 <GameCore::Game::Climate::ClimateData::GetNextActiveStorm(GameCore::StormID) const@plt>
    0x2c87d24: mov    rax,r14
    0x2c87d27: add    rsp,0x10
    0x2c87d2b: pop    rbx
    0x2c87d2c: pop    r14
    0x2c87d2e: pop    r15
    0x2c87d30: ret
    */
    xp2::unimplemented(0x2c87cf0);
}

// XP2 pending 0x2c87d40
bool StormModel::IsStormRevealed(const GameCore::StormID kID, GameCore::PlayerTypes ePlayer) const {
    /* XP2 assembly
    0x2c87d40: push   rbp
    0x2c87d41: push   r14
    0x2c87d43: push   rbx
    0x2c87d44: sub    rsp,0x10
    0x2c87d48: mov    ebp,edx
    0x2c87d4a: mov    rbx,rdi
    0x2c87d4d: mov    rax,QWORD PTR [rbx]
    0x2c87d50: add    rbx,QWORD PTR [rax-0x18]
    0x2c87d54: lea    r14,[rsp+0x8]
    0x2c87d59: mov    rdi,r14
    0x2c87d5c: call   1f48000 <GameCore::StormID::StormID(GameCore::StormID const&)@plt>
    0x2c87d61: mov    rdi,rbx
    0x2c87d64: mov    rsi,r14
    0x2c87d67: mov    edx,ebp
    0x2c87d69: call   1f373c0 <GameCore::Game::Climate::ClimateData::IsStormRevealed(GameCore::StormID, GameCore::PlayerTypes) const@plt>
    0x2c87d6e: add    rsp,0x10
    0x2c87d72: pop    rbx
    0x2c87d73: pop    r14
    0x2c87d75: pop    rbp
    0x2c87d76: ret
    */
    xp2::unimplemented(0x2c87d40);
}

// XP2 pending 0x2cb7480
const GameCore::Game::Climate::Storm * StormModel::GetActiveStormByIndex(int iStormIndex) const {
    /* XP2 assembly
    0x2cb7480: mov    rax,QWORD PTR [rdi]
    0x2cb7483: add    rdi,QWORD PTR [rax-0x18]
    0x2cb7487: jmp    1fb2590 <GameCore::Game::Climate::ClimateData::GetActiveStormByIndex(int) const@plt>
    */
    xp2::unimplemented(0x2cb7480);
}

// XP2 pending 0x2cb74e0
const GameCore::Game::Climate::Storm * StormModel::GetStormByIndex(int iStormIndex) const {
    /* XP2 assembly
    0x2cb74e0: mov    rax,QWORD PTR [rdi]
    0x2cb74e3: add    rdi,QWORD PTR [rax-0x18]
    0x2cb74e7: jmp    1e1db10 <GameCore::Game::Climate::ClimateData::GetStormByIndex(int) const@plt>
    */
    xp2::unimplemented(0x2cb74e0);
}

} // namespace xp2::GameCore::Game::Climate
