#include "xp2/GameCore/Unit/Operations/FoundCity.hpp"
#include "xp2/GameCore/Player/UnitID.hpp"

namespace xp2::GameCore::Unit::Operations {

// XP2 pending 0x2d9e140
GameCore::UnitOperationTypes FoundCity::GetOperationType() {
    /* XP2 assembly
    0x2d9e140: push   r14
    0x2d9e142: push   rbx
    0x2d9e143: push   rax
    0x2d9e144: call   1f37a00 <GameCore::Unit::Operations::Manager::Get()@plt>
    0x2d9e149: mov    rbx,rax
    0x2d9e14c: mov    rax,QWORD PTR [rbx]
    0x2d9e14f: mov    r14,QWORD PTR [rax+0xa0]
    0x2d9e156: call   1e2c6f0 <GameCore::Unit::Operations::FoundCity::GetOperationHash()@plt>
    0x2d9e15b: mov    rdi,rbx
    0x2d9e15e: mov    esi,eax
    0x2d9e160: mov    rax,r14
    0x2d9e163: add    rsp,0x8
    0x2d9e167: pop    rbx
    0x2d9e168: pop    r14
    0x2d9e16a: jmp    rax
    */
    xp2::unimplemented(0x2d9e140);
}

// XP2 pending 0x2d9e6f0
bool FoundCity::MakeRequest(const GameCore::Player::UnitID kWho, GameCore::Unit::Operations::Request * pkRequest) {
    /* XP2 assembly
    0x2d9e6f0: push   r15
    0x2d9e6f2: push   r14
    0x2d9e6f4: push   rbx
    0x2d9e6f5: sub    rsp,0x20
    0x2d9e6f9: mov    r14,rsi
    0x2d9e6fc: call   1f37a00 <GameCore::Unit::Operations::Manager::Get()@plt>
    0x2d9e701: mov    rcx,QWORD PTR [rax]
    0x2d9e704: mov    esi,0x5733ac6c
    0x2d9e709: mov    rdi,rax
    0x2d9e70c: call   QWORD PTR [rcx+0x98]
    0x2d9e712: mov    rbx,rax
    0x2d9e715: test   rbx,rbx
    0x2d9e718: je     2d9e777
    0x2d9e71a: mov    rdi,rbx
    0x2d9e71d: call   1e4b880 <GameCore::Unit::Operations::BaseHandler::GetType() const@plt>
    0x2d9e722: mov    DWORD PTR [r14],eax
    0x2d9e725: mov    rax,QWORD PTR [rbx]
    0x2d9e728: mov    r15,rsp
    0x2d9e72b: mov    rdi,r15
    0x2d9e72e: mov    rsi,rbx
    0x2d9e731: call   QWORD PTR [rax+0x80]
    0x2d9e737: mov    rax,QWORD PTR [rsp]
    0x2d9e73b: mov    rcx,QWORD PTR [rsp+0x8]
    0x2d9e740: xorps  xmm0,xmm0
    0x2d9e743: movaps XMMWORD PTR [rsp],xmm0
    0x2d9e747: mov    rdx,QWORD PTR [r14+0x8]
    0x2d9e74b: mov    QWORD PTR [rsp+0x10],rdx
    0x2d9e750: mov    QWORD PTR [r14+0x8],rax
    0x2d9e754: mov    rax,QWORD PTR [r14+0x10]
    0x2d9e758: mov    QWORD PTR [rsp+0x18],rax
    0x2d9e75d: mov    QWORD PTR [r14+0x10],rcx
    0x2d9e761: lea    rdi,[rsp+0x10]
    0x2d9e766: call   1f424d0 <std::__1::shared_ptr<GameCore::SharedParameters::Instance>::~shared_ptr()@plt>
    0x2d9e76b: mov    rdi,r15
    0x2d9e76e: call   1f424d0 <std::__1::shared_ptr<GameCore::SharedParameters::Instance>::~shared_ptr()@plt>
    0x2d9e773: mov    al,0x1
    0x2d9e775: jmp    2d9e779
    0x2d9e777: xor    eax,eax
    0x2d9e779: add    rsp,0x20
    0x2d9e77d: pop    rbx
    0x2d9e77e: pop    r14
    0x2d9e780: pop    r15
    0x2d9e782: ret
    */
    xp2::unimplemented(0x2d9e6f0);
}

// XP2 pending 0x2d9e7c0
FoundCity::~FoundCity() {
    /* XP2 assembly
    0x2d9e7c0: push   rbx
    0x2d9e7c1: mov    rbx,rdi
    0x2d9e7c4: call   1ee23e0 <GameCore::Unit::Operations::BaseHandler::~BaseHandler()@plt>
    0x2d9e7c9: mov    rdi,rbx
    0x2d9e7cc: pop    rbx
    0x2d9e7cd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2d9e7c0);
}

} // namespace xp2::GameCore::Unit::Operations
