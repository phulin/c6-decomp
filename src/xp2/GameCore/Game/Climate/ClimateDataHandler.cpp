#include "xp2/GameCore/Game/Climate/ClimateDataHandler.hpp"

namespace xp2::GameCore::Game::Climate {

// XP2 pending 0x296a9a0
GameCore::Game::Climate::Storm * ClimateDataHandler::EditStormByIndex(int iStormIndex) {
    /* XP2 assembly
    0x296a9a0: push   rbp
    0x296a9a1: push   rbx
    0x296a9a2: push   rax
    0x296a9a3: mov    ebp,esi
    0x296a9a5: mov    rbx,rdi
    0x296a9a8: test   ebp,ebp
    0x296a9aa: js     296a9ea
    0x296a9ac: mov    rax,QWORD PTR [rbx]
    0x296a9af: mov    rax,QWORD PTR [rax-0x18]
    0x296a9b3: lea    rdi,[rbx+rax*1]
    0x296a9b7: add    rdi,0x280
    0x296a9be: call   1e5f5b0 <eastl::vector<GameCore::Game::Climate::Storm, eastl::allocator>::size() const@plt>
    0x296a9c3: cmp    eax,ebp
    0x296a9c5: jle    296a9ea
    0x296a9c7: mov    rax,QWORD PTR [rbx]
    0x296a9ca: mov    rax,QWORD PTR [rax-0x18]
    0x296a9ce: lea    rdi,[rbx+rax*1]
    0x296a9d2: add    rdi,0x270
    0x296a9d9: call   1fae0f0 <FAutoVariable<eastl::vector<GameCore::Game::Climate::Storm, eastl::allocator>, GameCore::Game::Climate::ClimateData>::edit()@plt>
    0x296a9de: mov    rdi,rax
    0x296a9e1: mov    esi,ebp
    0x296a9e3: call   1e1ceb0 <eastl::vector<GameCore::Game::Climate::Storm, eastl::allocator>::operator[](unsigned int)@plt>
    0x296a9e8: jmp    296a9ec
    0x296a9ea: xor    eax,eax
    0x296a9ec: add    rsp,0x8
    0x296a9f0: pop    rbx
    0x296a9f1: pop    rbp
    0x296a9f2: ret
    */
    xp2::unimplemented(0x296a9a0);
}

// XP2 pending 0x296aa00
GameCore::Game::Climate::Storm * ClimateDataHandler::EditActiveStormByIndex(int iStormIndex) {
    /* XP2 assembly
    0x296aa00: push   rbp
    0x296aa01: push   rbx
    0x296aa02: push   rax
    0x296aa03: mov    ebp,esi
    0x296aa05: mov    rbx,rdi
    0x296aa08: mov    rax,QWORD PTR [rbx]
    0x296aa0b: mov    rax,QWORD PTR [rax-0x18]
    0x296aa0f: lea    rdi,[rbx+rax*1]
    0x296aa13: add    rdi,0x2a0
    0x296aa1a: call   1fb79b0 <eastl::vector<GameCore::StormID, eastl::allocator>::size() const@plt>
    0x296aa1f: cmp    eax,ebp
    0x296aa21: jbe    296aa57
    0x296aa23: mov    rax,QWORD PTR [rbx]
    0x296aa26: mov    rax,QWORD PTR [rax-0x18]
    0x296aa2a: lea    rdi,[rbx+rax*1]
    0x296aa2e: add    rdi,0x2a0
    0x296aa35: mov    esi,ebp
    0x296aa37: call   1f81980 <eastl::vector<GameCore::StormID, eastl::allocator>::operator[](unsigned int)@plt>
    0x296aa3c: mov    rbp,rsp
    0x296aa3f: mov    rdi,rbp
    0x296aa42: mov    rsi,rax
    0x296aa45: call   1f48000 <GameCore::StormID::StormID(GameCore::StormID const&)@plt>
    0x296aa4a: mov    rdi,rbx
    0x296aa4d: mov    rsi,rbp
    0x296aa50: call   1e5dac0 <GameCore::Game::Climate::ClimateDataHandler::EditStormByID(GameCore::StormID)@plt>
    0x296aa55: jmp    296aa59
    0x296aa57: xor    eax,eax
    0x296aa59: add    rsp,0x8
    0x296aa5d: pop    rbx
    0x296aa5e: pop    rbp
    0x296aa5f: ret
    */
    xp2::unimplemented(0x296aa00);
}

// XP2 pending 0x296ab80
GameCore::Game::Climate::Drought * ClimateDataHandler::EditDroughtByIndex(int iDroughtIndex) {
    /* XP2 assembly
    0x296ab80: push   rbp
    0x296ab81: push   rbx
    0x296ab82: push   rax
    0x296ab83: mov    ebp,esi
    0x296ab85: mov    rbx,rdi
    0x296ab88: test   ebp,ebp
    0x296ab8a: js     296abca
    0x296ab8c: mov    rax,QWORD PTR [rbx]
    0x296ab8f: mov    rax,QWORD PTR [rax-0x18]
    0x296ab93: lea    rdi,[rbx+rax*1]
    0x296ab97: add    rdi,0x2d0
    0x296ab9e: call   1eefe40 <eastl::vector<GameCore::Game::Climate::Drought, eastl::allocator>::size() const@plt>
    0x296aba3: cmp    eax,ebp
    0x296aba5: jle    296abca
    0x296aba7: mov    rax,QWORD PTR [rbx]
    0x296abaa: mov    rax,QWORD PTR [rax-0x18]
    0x296abae: lea    rdi,[rbx+rax*1]
    0x296abb2: add    rdi,0x2c0
    0x296abb9: call   1f314e0 <FAutoVariable<eastl::vector<GameCore::Game::Climate::Drought, eastl::allocator>, GameCore::Game::Climate::ClimateData>::edit()@plt>
    0x296abbe: mov    rdi,rax
    0x296abc1: mov    esi,ebp
    0x296abc3: call   1f22120 <eastl::vector<GameCore::Game::Climate::Drought, eastl::allocator>::operator[](unsigned int)@plt>
    0x296abc8: jmp    296abcc
    0x296abca: xor    eax,eax
    0x296abcc: add    rsp,0x8
    0x296abd0: pop    rbx
    0x296abd1: pop    rbp
    0x296abd2: ret
    */
    xp2::unimplemented(0x296ab80);
}

// XP2 pending 0x296abe0
GameCore::Game::Climate::Drought * ClimateDataHandler::EditActiveDroughtByIndex(int iDroughtIndex) {
    /* XP2 assembly
    0x296abe0: push   rbp
    0x296abe1: push   rbx
    0x296abe2: push   rax
    0x296abe3: mov    ebp,esi
    0x296abe5: mov    rbx,rdi
    0x296abe8: mov    rax,QWORD PTR [rbx]
    0x296abeb: mov    rax,QWORD PTR [rax-0x18]
    0x296abef: lea    rdi,[rbx+rax*1]
    0x296abf3: add    rdi,0x2f0
    0x296abfa: call   1e42ea0 <eastl::vector<GameCore::DroughtID, eastl::allocator>::size() const@plt>
    0x296abff: cmp    eax,ebp
    0x296ac01: jbe    296ac37
    0x296ac03: mov    rax,QWORD PTR [rbx]
    0x296ac06: mov    rax,QWORD PTR [rax-0x18]
    0x296ac0a: lea    rdi,[rbx+rax*1]
    0x296ac0e: add    rdi,0x2f0
    0x296ac15: mov    esi,ebp
    0x296ac17: call   1ec12a0 <eastl::vector<GameCore::DroughtID, eastl::allocator>::operator[](unsigned int)@plt>
    0x296ac1c: mov    rbp,rsp
    0x296ac1f: mov    rdi,rbp
    0x296ac22: mov    rsi,rax
    0x296ac25: call   1f74e00 <GameCore::DroughtID::DroughtID(GameCore::DroughtID const&)@plt>
    0x296ac2a: mov    rdi,rbx
    0x296ac2d: mov    rsi,rbp
    0x296ac30: call   1e0f550 <GameCore::Game::Climate::ClimateDataHandler::EditDroughtByID(GameCore::DroughtID)@plt>
    0x296ac35: jmp    296ac39
    0x296ac37: xor    eax,eax
    0x296ac39: add    rsp,0x8
    0x296ac3d: pop    rbx
    0x296ac3e: pop    rbp
    0x296ac3f: ret
    */
    xp2::unimplemented(0x296abe0);
}

// XP2 pending 0x2974280
// XP2 pending 0x29752b0
ClimateDataHandler::~ClimateDataHandler() {
    /* XP2 assembly
    0x2974280: push   r14
    0x2974282: push   rbx
    0x2974283: push   rax
    0x2974284: mov    r14,rdi
    0x2974287: mov    rbx,QWORD PTR [rip+0x1192cda]        # 3b06f68 <VTT for GameCore::Game::Climate::ClimateDataHandler+0x3e908>
    0x297428e: mov    rsi,rbx
    0x2974291: call   1f8ba80 <GameCore::Game::Climate::ClimateDataHandler::~ClimateDataHandler()@plt>
    0x2974296: lea    rdi,[r14+0x3a0]
    0x297429d: lea    rsi,[rbx+0x98]
    0x29742a4: call   1f81bf0 <GameCore::Game::Climate::OneOffModel::~OneOffModel()@plt>
    0x29742a9: lea    rdi,[r14+0x398]
    0x29742b0: lea    rsi,[rbx+0x90]
    0x29742b7: call   1f98e50 <GameCore::Game::Climate::DroughtModel::~DroughtModel()@plt>
    0x29742bc: lea    rdi,[r14+0x390]
    0x29742c3: lea    rsi,[rbx+0x88]
    0x29742ca: call   1f37a80 <GameCore::Game::Climate::StormModel::~StormModel()@plt>
    0x29742cf: lea    rdi,[r14+0x388]
    0x29742d6: mov    rsi,rbx
    0x29742d9: sub    rsi,0xffffffffffffff80
    0x29742dd: call   1ea1310 <GameCore::Game::Climate::ResourceModel::~ResourceModel()@plt>
    0x29742e2: lea    rdi,[r14+0x380]
    0x29742e9: lea    rsi,[rbx+0x78]
    0x29742ed: call   1f3dbe0 <GameCore::Game::Climate::AtmosphereModel::~AtmosphereModel()@plt>
    0x29742f2: add    rbx,0x70
    0x29742f6: mov    rdi,r14
    0x29742f9: mov    rsi,rbx
    0x29742fc: call   1f1dfe0 <GameCore::Game::Climate::SeaLevelModel::~SeaLevelModel()@plt>
    0x2974301: add    r14,0x8
    0x2974305: mov    rdi,r14
    0x2974308: add    rsp,0x8
    0x297430c: pop    rbx
    0x297430d: pop    r14
    0x297430f: jmp    1eb2830 <GameCore::Game::Climate::ClimateData::~ClimateData()@plt>
    */
    /* XP2 assembly
    0x29752b0: add    rsi,0x8
    0x29752b4: jmp    1f73590 <GameCore::Game::Climate::ClimateDataModel::~ClimateDataModel()@plt>
    */
    xp2::unimplemented(0x2974280);
}

} // namespace xp2::GameCore::Game::Climate
