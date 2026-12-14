#include "xp2/GameCore/Game/Climate/ClimateDataModel.hpp"

namespace xp2::GameCore::Game::Climate {

// XP2 pending 0x2730d30
ClimateDataModel::ClimateDataModel() {
    /* XP2 assembly
    0x2730d30: mov    rax,QWORD PTR [rsi]
    0x2730d33: mov    QWORD PTR [rdi],rax
    0x2730d36: mov    rcx,QWORD PTR [rsi+0x8]
    0x2730d3a: mov    rax,QWORD PTR [rax-0x20]
    0x2730d3e: mov    QWORD PTR [rdi+rax*1],rcx
    0x2730d42: mov    rax,QWORD PTR [rsi+0x10]
    0x2730d46: mov    rcx,QWORD PTR [rdi]
    0x2730d49: mov    rcx,QWORD PTR [rcx-0x28]
    0x2730d4d: mov    QWORD PTR [rdi+rcx*1],rax
    0x2730d51: mov    rax,QWORD PTR [rsi+0x18]
    0x2730d55: mov    rcx,QWORD PTR [rdi]
    0x2730d58: mov    rcx,QWORD PTR [rcx-0x30]
    0x2730d5c: mov    QWORD PTR [rdi+rcx*1],rax
    0x2730d60: mov    rax,QWORD PTR [rsi+0x20]
    0x2730d64: mov    rcx,QWORD PTR [rdi]
    0x2730d67: mov    rcx,QWORD PTR [rcx-0x38]
    0x2730d6b: mov    QWORD PTR [rdi+rcx*1],rax
    0x2730d6f: mov    rax,QWORD PTR [rsi+0x28]
    0x2730d73: mov    rcx,QWORD PTR [rdi]
    0x2730d76: mov    rcx,QWORD PTR [rcx-0x40]
    0x2730d7a: mov    QWORD PTR [rdi+rcx*1],rax
    0x2730d7e: mov    rax,QWORD PTR [rsi+0x30]
    0x2730d82: mov    rcx,QWORD PTR [rdi]
    0x2730d85: mov    rcx,QWORD PTR [rcx-0x48]
    0x2730d89: mov    QWORD PTR [rdi+rcx*1],rax
    0x2730d8d: ret
    */
    xp2::unimplemented(0x2730d30);
}

// XP2 pending 0x273a880
ClimateDataModel::~ClimateDataModel() {
    /* XP2 assembly
    0x273a880: ret
    */
    xp2::unimplemented(0x273a880);
}

// XP2 pending 0x2c87e20
int ClimateDataModel::GetClimateChangeFromTemperature() const {
    /* XP2 assembly
    0x2c87e20: mov    rax,QWORD PTR [rdi]
    0x2c87e23: add    rdi,QWORD PTR [rax-0x18]
    0x2c87e27: jmp    1e63ce0 <GameCore::Game::Climate::ClimateData::GetClimateChangeFromTemperature() const@plt>
    */
    xp2::unimplemented(0x2c87e20);
}

} // namespace xp2::GameCore::Game::Climate
