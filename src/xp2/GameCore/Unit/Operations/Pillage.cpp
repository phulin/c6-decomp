#include "xp2/GameCore/Unit/Operations/Pillage.hpp"
#include "xp2/GameCore/Unit/Operations/Request.hpp"

namespace xp2::GameCore::Unit::Operations {

// XP2 pending 0x2da51e0
void Pillage::Register() {
    /* XP2 assembly
    0x2da51e0: push   r14
    0x2da51e2: push   rbx
    0x2da51e3: push   rax
    0x2da51e4: call   1fb5340 <GameCore::Unit::Operations::Manager::Edit()@plt>
    0x2da51e9: mov    rbx,rax
    0x2da51ec: mov    rax,QWORD PTR [rbx]
    0x2da51ef: mov    r14,QWORD PTR [rax+0xb8]
    0x2da51f6: call   1e94090 <GameCore::Unit::Operations::Pillage::Create()@plt>
    0x2da51fb: mov    rdi,rbx
    0x2da51fe: mov    rsi,rax
    0x2da5201: mov    rax,r14
    0x2da5204: add    rsp,0x8
    0x2da5208: pop    rbx
    0x2da5209: pop    r14
    0x2da520b: jmp    rax
    */
    xp2::unimplemented(0x2da51e0);
}

// XP2 pending 0x2da5210
GameCore::Unit::Operations::Pillage * Pillage::Create() {
    /* XP2 assembly
    0x2da5210: push   rbx
    0x2da5211: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x2da5216: lea    rdx,[rip+0x1f1708]        # 2f96925 <typeinfo name for GameCore::Unit::Operations::Pillage+0x25>
    0x2da521d: mov    edi,0x10
    0x2da5222: mov    ecx,0x2d
    0x2da5227: mov    r8d,0x33
    0x2da522d: xor    r9d,r9d
    0x2da5230: mov    esi,eax
    0x2da5232: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x2da5237: mov    rbx,rax
    0x2da523a: mov    rdi,rbx
    0x2da523d: call   1e41330 <GameCore::Unit::Operations::Pillage::Pillage()@plt>
    0x2da5242: mov    rax,rbx
    0x2da5245: pop    rbx
    0x2da5246: ret
    */
    xp2::unimplemented(0x2da5210);
}

// XP2 pending 0x2da5250
GameCore::UnitOperationTypes Pillage::GetOperationType() {
    /* XP2 assembly
    0x2da5250: push   r14
    0x2da5252: push   rbx
    0x2da5253: push   rax
    0x2da5254: call   1f37a00 <GameCore::Unit::Operations::Manager::Get()@plt>
    0x2da5259: mov    rbx,rax
    0x2da525c: mov    rax,QWORD PTR [rbx]
    0x2da525f: mov    r14,QWORD PTR [rax+0xa0]
    0x2da5266: call   1fb1a80 <GameCore::Unit::Operations::Pillage::GetOperationHash()@plt>
    0x2da526b: mov    rdi,rbx
    0x2da526e: mov    esi,eax
    0x2da5270: mov    rax,r14
    0x2da5273: add    rsp,0x8
    0x2da5277: pop    rbx
    0x2da5278: pop    r14
    0x2da527a: jmp    rax
    */
    xp2::unimplemented(0x2da5250);
}

// XP2 pending 0x2da53c0
Pillage::Pillage() {
    /* XP2 assembly
    0x2da53c0: push   rbx
    0x2da53c1: mov    rbx,rdi
    0x2da53c4: call   1e27e20 <GameCore::Unit::Operations::BaseHandler::BaseHandler()@plt>
    0x2da53c9: mov    rax,QWORD PTR [rip+0xd658b8]        # 3b0ac88 <vtable for GameCore::Unit::Operations::Pillage+0xb058>
    0x2da53d0: add    rax,0x10
    0x2da53d4: mov    QWORD PTR [rbx],rax
    0x2da53d7: call   1fb1a80 <GameCore::Unit::Operations::Pillage::GetOperationHash()@plt>
    0x2da53dc: mov    DWORD PTR [rbx+0xc],eax
    0x2da53df: pop    rbx
    0x2da53e0: ret
    */
    xp2::unimplemented(0x2da53c0);
}

// XP2 pending 0x2da5bb0
GameCore::ImprovementTypes Pillage::GetRequestImprovementType(const GameCore::SharedParameters::InstanceRef pkOperationRequest) {
    /* XP2 assembly
    0x2da5bb0: mov    rax,QWORD PTR [rdi]
    0x2da5bb3: test   rax,rax
    0x2da5bb6: je     2da5bbc
    0x2da5bb8: mov    eax,DWORD PTR [rax+0xc]
    0x2da5bbb: ret
    0x2da5bbc: mov    eax,0xffffffff
    0x2da5bc1: ret
    */
    xp2::unimplemented(0x2da5bb0);
}

// XP2 pending 0x2da5bd0
void Pillage::SetAsRequestImprovementType(GameCore::SharedParameters::InstanceRef pkOperationRequest, GameCore::ImprovementTypes improvement) {
    /* XP2 assembly
    0x2da5bd0: mov    rax,QWORD PTR [rdi]
    0x2da5bd3: test   rax,rax
    0x2da5bd6: je     2da5bdb
    0x2da5bd8: mov    DWORD PTR [rax+0xc],esi
    0x2da5bdb: ret
    */
    xp2::unimplemented(0x2da5bd0);
}

// XP2 pending 0x2da5c70
GameCore::Unit::Operations::Request Pillage::MakeRequest() {
    /* XP2 assembly
    0x2da5c70: push   rbx
    0x2da5c71: mov    rbx,rdi
    0x2da5c74: call   1e0b6c0 <GameCore::Unit::Operations::Pillage::GetOperationType()@plt>
    0x2da5c79: mov    rdi,rbx
    0x2da5c7c: mov    esi,eax
    0x2da5c7e: call   1f80d90 <GameCore::Unit::Operations::Request::Request(GameCore::UnitOperationTypes)@plt>
    0x2da5c83: mov    rax,rbx
    0x2da5c86: pop    rbx
    0x2da5c87: ret
    */
    xp2::unimplemented(0x2da5c70);
}

// XP2 pending 0x2da5d90
Pillage::~Pillage() {
    /* XP2 assembly
    0x2da5d90: push   rbx
    0x2da5d91: mov    rbx,rdi
    0x2da5d94: call   1ee23e0 <GameCore::Unit::Operations::BaseHandler::~BaseHandler()@plt>
    0x2da5d99: mov    rdi,rbx
    0x2da5d9c: pop    rbx
    0x2da5d9d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2da5d90);
}

// XP2 pending 0x2da5360
xp2::Type<"AutoVariableString"> Pillage::ClassParameters::toString() const {
    /* XP2 assembly
    0x2da5360: push   rbp
    0x2da5361: push   r14
    0x2da5363: push   rbx
    0x2da5364: mov    r14,rsi
    0x2da5367: mov    rbx,rdi
    0x2da536a: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x2da536f: mov    esi,0x80
    0x2da5374: mov    rdi,rbx
    0x2da5377: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x2da537c: mov    ebp,DWORD PTR [r14+0xc]
    0x2da5380: mov    edi,ebp
    0x2da5382: call   1e90ac0 <GameCore::Types::GetName(GameCore::ImprovementTypes)@plt>
    0x2da5387: mov    rcx,rax
    0x2da538a: mov    r8d,DWORD PTR [r14+0x8]
    0x2da538e: lea    rsi,[rip+0x1efbce]        # 2f94f63 <typeinfo name for std::__1::default_delete<GameCore::Unit::Operations::BuildDistrict::ClassParameters>+0xc3>
    0x2da5395: xor    eax,eax
    0x2da5397: mov    rdi,rbx
    0x2da539a: mov    edx,ebp
    0x2da539c: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x2da53a1: mov    rax,rbx
    0x2da53a4: pop    rbx
    0x2da53a5: pop    r14
    0x2da53a7: pop    rbp
    0x2da53a8: ret
    0x2da53a9: mov    rbp,rax
    0x2da53ac: mov    rdi,rbx
    0x2da53af: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2da53b4: mov    rdi,rbp
    0x2da53b7: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2da5360);
}

// XP2 pending 0x2da5ce0
Pillage::ClassParameters::ClassParameters() {
    /* XP2 assembly
    0x2da5ce0: push   rbx
    0x2da5ce1: mov    rbx,rdi
    0x2da5ce4: call   1f55ab0 <GameCore::SharedParameters::Instance::Instance()@plt>
    0x2da5ce9: mov    rax,QWORD PTR [rip+0xd65410]        # 3b0b100 <vtable for GameCore::Unit::Operations::Pillage::ClassParameters+0xb3f8>
    0x2da5cf0: add    rax,0x10
    0x2da5cf4: mov    QWORD PTR [rbx],rax
    0x2da5cf7: pop    rbx
    0x2da5cf8: ret
    */
    xp2::unimplemented(0x2da5ce0);
}

// XP2 pending 0x2da5d70
Pillage::ClassParameters::~ClassParameters() {
    /* XP2 assembly
    0x2da5d70: push   rbx
    0x2da5d71: mov    rbx,rdi
    0x2da5d74: call   1f17660 <GameCore::SharedParameters::Instance::~Instance()@plt>
    0x2da5d79: mov    rdi,rbx
    0x2da5d7c: pop    rbx
    0x2da5d7d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2da5d70);
}

} // namespace xp2::GameCore::Unit::Operations
