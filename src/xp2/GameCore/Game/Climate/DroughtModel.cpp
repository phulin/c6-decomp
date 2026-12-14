#include "xp2/GameCore/Game/Climate/DroughtModel.hpp"
#include "xp2/GameCore/DroughtID.hpp"

namespace xp2::GameCore::Game::Climate {

// XP2 pending 0x2730d10
DroughtModel::DroughtModel() {
    /* XP2 assembly
    0x2730d10: mov    rax,QWORD PTR [rsi]
    0x2730d13: mov    QWORD PTR [rdi],rax
    0x2730d16: ret
    */
    xp2::unimplemented(0x2730d10);
}

// XP2 pending 0x2730da0
DroughtModel::~DroughtModel() {
    /* XP2 assembly
    0x2730da0: ret
    */
    xp2::unimplemented(0x2730da0);
}

// XP2 pending 0x2c87d80
int DroughtModel::GetNumDroughts(GameCore::RandomEventTypes eEvent, GameCore::RandomEventSeverityTypes eSeverity) const {
    /* XP2 assembly
    0x2c87d80: mov    rax,QWORD PTR [rdi]
    0x2c87d83: add    rdi,QWORD PTR [rax-0x18]
    0x2c87d87: jmp    1f52570 <GameCore::Game::Climate::ClimateData::GetNumDroughts(GameCore::RandomEventTypes, GameCore::RandomEventSeverityTypes) const@plt>
    */
    xp2::unimplemented(0x2c87d80);
}

// XP2 pending 0x2c87da0
int DroughtModel::GetNumDroughts() const {
    /* XP2 assembly
    0x2c87da0: mov    rax,QWORD PTR [rdi]
    0x2c87da3: add    rdi,QWORD PTR [rax-0x18]
    0x2c87da7: jmp    1face50 <GameCore::Game::Climate::ClimateData::GetNumDroughts() const@plt>
    */
    xp2::unimplemented(0x2c87da0);
}

// XP2 pending 0x2c87db0
int DroughtModel::GetNumActiveDroughts(GameCore::RandomEventTypes eEvent, GameCore::RandomEventSeverityTypes eSeverity) const {
    /* XP2 assembly
    0x2c87db0: mov    rax,QWORD PTR [rdi]
    0x2c87db3: add    rdi,QWORD PTR [rax-0x18]
    0x2c87db7: jmp    1e7b7d0 <GameCore::Game::Climate::ClimateData::GetNumActiveDroughts(GameCore::RandomEventTypes, GameCore::RandomEventSeverityTypes) const@plt>
    */
    xp2::unimplemented(0x2c87db0);
}

// XP2 pending 0x2c87dc0
int DroughtModel::GetNumActiveDroughts() const {
    /* XP2 assembly
    0x2c87dc0: mov    rax,QWORD PTR [rdi]
    0x2c87dc3: add    rdi,QWORD PTR [rax-0x18]
    0x2c87dc7: jmp    1e2e7e0 <GameCore::Game::Climate::ClimateData::GetNumActiveDroughts() const@plt>
    */
    xp2::unimplemented(0x2c87dc0);
}

// XP2 pending 0x2c87dd0
unsigned int DroughtModel::GetDroughtPlots(const GameCore::DroughtID kID, GameCore::Game::Climate::PlotIndexVector & kPlots) const {
    /* XP2 assembly
    0x2c87dd0: push   r15
    0x2c87dd2: push   r14
    0x2c87dd4: push   rbx
    0x2c87dd5: sub    rsp,0x10
    0x2c87dd9: mov    r14,rdx
    0x2c87ddc: mov    rbx,rdi
    0x2c87ddf: mov    rax,QWORD PTR [rbx]
    0x2c87de2: add    rbx,QWORD PTR [rax-0x18]
    0x2c87de6: lea    r15,[rsp+0x8]
    0x2c87deb: mov    rdi,r15
    0x2c87dee: call   1f74e00 <GameCore::DroughtID::DroughtID(GameCore::DroughtID const&)@plt>
    0x2c87df3: mov    rdi,rbx
    0x2c87df6: mov    rsi,r15
    0x2c87df9: mov    rdx,r14
    0x2c87dfc: call   1f4b740 <GameCore::Game::Climate::ClimateData::GetDroughtPlots(GameCore::DroughtID, eastl::vector<int, eastl::allocator>&) const@plt>
    0x2c87e01: add    rsp,0x10
    0x2c87e05: pop    rbx
    0x2c87e06: pop    r14
    0x2c87e08: pop    r15
    0x2c87e0a: ret
    */
    xp2::unimplemented(0x2c87dd0);
}

// XP2 pending 0x2cb7490
const GameCore::Game::Climate::Drought * DroughtModel::GetActiveDroughtByIndex(int iDroughtIndex) const {
    /* XP2 assembly
    0x2cb7490: mov    rax,QWORD PTR [rdi]
    0x2cb7493: add    rdi,QWORD PTR [rax-0x18]
    0x2cb7497: jmp    1ebcea0 <GameCore::Game::Climate::ClimateData::GetActiveDroughtByIndex(int) const@plt>
    */
    xp2::unimplemented(0x2cb7490);
}

// XP2 pending 0x2cb74a0
unsigned int DroughtModel::GetDroughtPlots(const GameCore::Game::Climate::Drought & kDrought, GameCore::Game::Climate::PlotIndexVector & kPlots) const {
    /* XP2 assembly
    0x2cb74a0: mov    rax,QWORD PTR [rdi]
    0x2cb74a3: add    rdi,QWORD PTR [rax-0x18]
    0x2cb74a7: jmp    1f86030 <GameCore::Game::Climate::ClimateData::GetDroughtPlots(GameCore::Game::Climate::Drought const&, eastl::vector<int, eastl::allocator>&) const@plt>
    */
    xp2::unimplemented(0x2cb74a0);
}

// XP2 pending 0x2cb74b0
const GameCore::Game::Climate::Drought * DroughtModel::GetActiveDroughtAtPlot(int iPlotIndex) const {
    /* XP2 assembly
    0x2cb74b0: mov    rax,QWORD PTR [rdi]
    0x2cb74b3: add    rdi,QWORD PTR [rax-0x18]
    0x2cb74b7: jmp    1f00440 <GameCore::Game::Climate::ClimateData::GetActiveDroughtAtPlot(int) const@plt>
    */
    xp2::unimplemented(0x2cb74b0);
}

// XP2 pending 0x2cb74c0
GameCore::DroughtID DroughtModel::GetActiveDroughtIDAtPlot(int iPlotIndex) const {
    /* XP2 assembly
    0x2cb74c0: push   rbx
    0x2cb74c1: mov    rbx,rdi
    0x2cb74c4: mov    rax,QWORD PTR [rsi]
    0x2cb74c7: add    rsi,QWORD PTR [rax-0x18]
    0x2cb74cb: call   1ef8db0 <GameCore::Game::Climate::ClimateData::GetActiveDroughtIDAtPlot(int) const@plt>
    0x2cb74d0: mov    rax,rbx
    0x2cb74d3: pop    rbx
    0x2cb74d4: ret
    */
    xp2::unimplemented(0x2cb74c0);
}

} // namespace xp2::GameCore::Game::Climate
