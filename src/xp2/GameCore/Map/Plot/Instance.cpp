#include "xp2/GameCore/Map/Plot/Instance.hpp"
#include "xp2/GameCore/Map/Route/Instance.hpp"

namespace xp2::GameCore::Map::Plot {

// XP2 pending 0x2a4a020
GameCore::Map::Plot::Instance & Instance::operator=(const GameCore::Map::Plot::Instance &) {
    /* XP2 assembly
    0x2a4a020: push   r14
    0x2a4a022: push   rbx
    0x2a4a023: push   rax
    0x2a4a024: mov    r14,rsi
    0x2a4a027: mov    rbx,rdi
    0x2a4a02a: call   1e24e00 <GameCore::Map::Plot::IInstance::operator=(GameCore::Map::Plot::IInstance const&)@plt>
    0x2a4a02f: movups xmm0,XMMWORD PTR [r14+0x8]
    0x2a4a034: movups xmm1,XMMWORD PTR [r14+0x18]
    0x2a4a039: movups xmm2,XMMWORD PTR [r14+0x28]
    0x2a4a03e: movups xmm3,XMMWORD PTR [r14+0x38]
    0x2a4a043: movups XMMWORD PTR [rbx+0x8],xmm0
    0x2a4a047: movups XMMWORD PTR [rbx+0x18],xmm1
    0x2a4a04b: movups XMMWORD PTR [rbx+0x28],xmm2
    0x2a4a04f: movups XMMWORD PTR [rbx+0x38],xmm3
    0x2a4a053: mov    rax,QWORD PTR [r14+0x48]
    0x2a4a057: mov    QWORD PTR [rbx+0x48],rax
    0x2a4a05b: mov    rax,rbx
    0x2a4a05e: add    rsp,0x8
    0x2a4a062: pop    rbx
    0x2a4a063: pop    r14
    0x2a4a065: ret
    */
    xp2::unimplemented(0x2a4a020);
}

// XP2 pending 0x2bc84a0
xp2::Type<"AutoVariableString"> Instance::toString() const {
    /* XP2 assembly
    0x2bc84a0: push   rbx
    0x2bc84a1: mov    rbx,rdi
    0x2bc84a4: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x2bc84a9: mov    rax,rbx
    0x2bc84ac: pop    rbx
    0x2bc84ad: ret
    */
    xp2::unimplemented(0x2bc84a0);
}

// XP2 pending 0x2bc8d20
// XP2 pending 0x2bc8d50
Instance::~Instance() {
    /* XP2 assembly
    0x2bc8d20: push   rbx
    0x2bc8d21: mov    rbx,rdi
    0x2bc8d24: mov    rax,QWORD PTR [rip+0xf4978d]        # 3b124b8 <vtable for GameCore::Map::Plot::Instance+0x30128>
    0x2bc8d2b: add    rax,0x10
    0x2bc8d2f: mov    QWORD PTR [rbx],rax
    0x2bc8d32: mov    rdi,QWORD PTR [rbx+0x20]
    0x2bc8d36: test   rdi,rdi
    0x2bc8d39: je     2bc8d41
    0x2bc8d3b: mov    rax,QWORD PTR [rdi]
    0x2bc8d3e: call   QWORD PTR [rax+0x8]
    0x2bc8d41: mov    rdi,rbx
    0x2bc8d44: pop    rbx
    0x2bc8d45: jmp    1e1b6f0 <GameCore::Map::Plot::IInstance::~IInstance()@plt>
    */
    /* XP2 assembly
    0x2bc8d50: push   rbx
    0x2bc8d51: mov    rbx,rdi
    0x2bc8d54: call   1fa4b60 <GameCore::Map::Plot::Instance::~Instance()@plt>
    0x2bc8d59: mov    rdi,rbx
    0x2bc8d5c: pop    rbx
    0x2bc8d5d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2bc8d20);
}

// XP2 pending 0x2bcaa50
const GameCore::Map::Route::Instance Instance::GetRoute() const {
    /* XP2 assembly
    0x2bcaa50: push   rax
    0x2bcaa51: mov    rax,rdi
    0x2bcaa54: mov    rdi,rsp
    0x2bcaa57: mov    rsi,rax
    0x2bcaa5a: call   1e14820 <GameCore::Map::Route::Instance::Instance(GameCore::Map::Plot::Instance*)@plt>
    0x2bcaa5f: mov    rax,QWORD PTR [rsp]
    0x2bcaa63: pop    rcx
    0x2bcaa64: ret
    */
    xp2::unimplemented(0x2bcaa50);
}

// XP2 pending 0x2bcaa70
GameCore::Map::Route::Instance Instance::EditRoute() {
    /* XP2 assembly
    0x2bcaa70: push   rax
    0x2bcaa71: mov    rax,rdi
    0x2bcaa74: mov    rdi,rsp
    0x2bcaa77: mov    rsi,rax
    0x2bcaa7a: call   1e14820 <GameCore::Map::Route::Instance::Instance(GameCore::Map::Plot::Instance*)@plt>
    0x2bcaa7f: mov    rax,QWORD PTR [rsp]
    0x2bcaa83: pop    rcx
    0x2bcaa84: ret
    */
    xp2::unimplemented(0x2bcaa70);
}

// XP2 pending 0x2bcaa90
int Instance::GetAdjacencyYield(GameCore::PlayerTypes ePlayer, GameCore::IDType cityID, GameCore::DistrictTypes eDistrict, GameCore::YieldTypes eYield) const {
    /* XP2 assembly
    0x2bcaa90: push   rbp
    0x2bcaa91: push   r15
    0x2bcaa93: push   r14
    0x2bcaa95: push   r12
    0x2bcaa97: push   rbx
    0x2bcaa98: mov    r14d,r8d
    0x2bcaa9b: mov    r15d,ecx
    0x2bcaa9e: mov    r12d,edx
    0x2bcaaa1: mov    ebp,esi
    0x2bcaaa3: mov    rbx,rdi
    0x2bcaaa6: call   1e558b0 <GameCore::Rules::Yields::Get()@plt>
    0x2bcaaab: mov    rdi,rax
    0x2bcaaae: mov    rsi,rbx
    0x2bcaab1: mov    edx,ebp
    0x2bcaab3: mov    ecx,r12d
    0x2bcaab6: mov    r8d,r15d
    0x2bcaab9: mov    r9d,r14d
    0x2bcaabc: pop    rbx
    0x2bcaabd: pop    r12
    0x2bcaabf: pop    r14
    0x2bcaac1: pop    r15
    0x2bcaac3: pop    rbp
    0x2bcaac4: jmp    1f93490 <GameCore::Rules::Yields::Instance::GetAdjacencyYield(GameCore::Map::Plot::Instance const*, GameCore::PlayerTypes, unsigned int, GameCore::DistrictTypes, GameCore::YieldTypes)@plt>
    */
    xp2::unimplemented(0x2bcaa90);
}

// XP2 pending 0x2cc9890
GameCore::Map::Plot::PlotID Instance::GetComponentID() const {
    /* XP2 assembly
    0x2cc9890: push   rbx
    0x2cc9891: mov    rbx,rdi
    0x2cc9894: mov    rdi,rsi
    0x2cc9897: call   1fb8d18 <GameCore::Map::Plot::Instance::GetIndex() const@plt>
    0x2cc989c: mov    esi,0xffffffff
    0x2cc98a1: mov    ecx,0x4e
    0x2cc98a6: mov    rdi,rbx
    0x2cc98a9: mov    edx,eax
    0x2cc98ab: call   1ed06e0 <GameCore::Player::ComponentID::ComponentID(GameCore::PlayerTypes, unsigned int, GameCore::Player::ComponentID::Type)@plt>
    0x2cc98b0: mov    rax,rbx
    0x2cc98b3: pop    rbx
    0x2cc98b4: ret
    */
    xp2::unimplemented(0x2cc9890);
}

// XP2 pending 0x2d66fb0
GameCore::EraTypes Instance::GetRouteEra() const {
    /* XP2 assembly
    0x2d66fb0: movsx  eax,BYTE PTR [rdi+0x48]
    0x2d66fb4: ret
    */
    xp2::unimplemented(0x2d66fb0);
}

} // namespace xp2::GameCore::Map::Plot
