#include "xp2/GameCore/Game/Climate/OneOffModel.hpp"
#include "xp2/GameCore/OneOffID.hpp"

namespace xp2::GameCore::Game::Climate {

// XP2 pending 0x2730d20
OneOffModel::OneOffModel() {
    /* XP2 assembly
    0x2730d20: mov    rax,QWORD PTR [rsi]
    0x2730d23: mov    QWORD PTR [rdi],rax
    0x2730d26: ret
    */
    xp2::unimplemented(0x2730d20);
}

// XP2 pending 0x2730d90
OneOffModel::~OneOffModel() {
    /* XP2 assembly
    0x2730d90: ret
    */
    xp2::unimplemented(0x2730d90);
}

// XP2 pending 0x2cb74f0
const GameCore::Game::Climate::OneOff * OneOffModel::GetOneOffByID(const GameCore::OneOffID kID) const {
    /* XP2 assembly
    0x2cb74f0: push   r14
    0x2cb74f2: push   rbx
    0x2cb74f3: push   rax
    0x2cb74f4: mov    rbx,rdi
    0x2cb74f7: mov    rax,QWORD PTR [rbx]
    0x2cb74fa: add    rbx,QWORD PTR [rax-0x18]
    0x2cb74fe: mov    r14,rsp
    0x2cb7501: mov    rdi,r14
    0x2cb7504: call   1ece510 <GameCore::OneOffID::OneOffID(GameCore::OneOffID const&)@plt>
    0x2cb7509: mov    rdi,rbx
    0x2cb750c: mov    rsi,r14
    0x2cb750f: call   1faa110 <GameCore::Game::Climate::ClimateData::GetOneOffByID(GameCore::OneOffID) const@plt>
    0x2cb7514: add    rsp,0x8
    0x2cb7518: pop    rbx
    0x2cb7519: pop    r14
    0x2cb751b: ret
    */
    xp2::unimplemented(0x2cb74f0);
}

// XP2 pending 0x2cb7520
unsigned int OneOffModel::GetOneOffPlots(const GameCore::Game::Climate::OneOff & kOneOff, GameCore::Game::Climate::PlotIndexVector & kPlots) const {
    /* XP2 assembly
    0x2cb7520: mov    rax,QWORD PTR [rdi]
    0x2cb7523: add    rdi,QWORD PTR [rax-0x18]
    0x2cb7527: jmp    1f0ef30 <GameCore::Game::Climate::ClimateData::GetOneOffPlots(GameCore::Game::Climate::OneOff const&, eastl::vector<int, eastl::allocator>&) const@plt>
    */
    xp2::unimplemented(0x2cb7520);
}

} // namespace xp2::GameCore::Game::Climate
