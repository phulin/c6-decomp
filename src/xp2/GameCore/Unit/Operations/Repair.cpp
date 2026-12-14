#include "xp2/GameCore/Unit/Operations/Repair.hpp"

namespace xp2::GameCore::Unit::Operations {

// XP2 pending 0x2daa0c0
void Repair::Register() {
    /* XP2 assembly
    0x2daa0c0: push   r14
    0x2daa0c2: push   rbx
    0x2daa0c3: push   rax
    0x2daa0c4: call   1fb5340 <GameCore::Unit::Operations::Manager::Edit()@plt>
    0x2daa0c9: mov    rbx,rax
    0x2daa0cc: mov    rax,QWORD PTR [rbx]
    0x2daa0cf: mov    r14,QWORD PTR [rax+0xb8]
    0x2daa0d6: call   1f694f0 <GameCore::Unit::Operations::Repair::Create()@plt>
    0x2daa0db: mov    rdi,rbx
    0x2daa0de: mov    rsi,rax
    0x2daa0e1: mov    rax,r14
    0x2daa0e4: add    rsp,0x8
    0x2daa0e8: pop    rbx
    0x2daa0e9: pop    r14
    0x2daa0eb: jmp    rax
    */
    xp2::unimplemented(0x2daa0c0);
}

// XP2 pending 0x2daa0f0
GameCore::Unit::Operations::Repair * Repair::Create() {
    /* XP2 assembly
    0x2daa0f0: push   rbx
    0x2daa0f1: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x2daa0f6: lea    rdx,[rip+0x1ed0c3]        # 2f971c0 <typeinfo name for GameCore::Unit::Operations::RemoveImprovement+0x30>
    0x2daa0fd: mov    edi,0x10
    0x2daa102: mov    ecx,0x21
    0x2daa107: mov    r8d,0x33
    0x2daa10d: xor    r9d,r9d
    0x2daa110: mov    esi,eax
    0x2daa112: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x2daa117: mov    rbx,rax
    0x2daa11a: mov    rdi,rbx
    0x2daa11d: call   1f08610 <GameCore::Unit::Operations::Repair::Repair()@plt>
    0x2daa122: mov    rax,rbx
    0x2daa125: pop    rbx
    0x2daa126: ret
    */
    xp2::unimplemented(0x2daa0f0);
}

// XP2 pending 0x2daa130
GameCore::UnitOperationTypes Repair::GetOperationType() {
    /* XP2 assembly
    0x2daa130: push   r14
    0x2daa132: push   rbx
    0x2daa133: push   rax
    0x2daa134: call   1f37a00 <GameCore::Unit::Operations::Manager::Get()@plt>
    0x2daa139: mov    rbx,rax
    0x2daa13c: mov    rax,QWORD PTR [rbx]
    0x2daa13f: mov    r14,QWORD PTR [rax+0xa0]
    0x2daa146: call   1efdec0 <GameCore::Unit::Operations::Repair::GetOperationHash()@plt>
    0x2daa14b: mov    rdi,rbx
    0x2daa14e: mov    esi,eax
    0x2daa150: mov    rax,r14
    0x2daa153: add    rsp,0x8
    0x2daa157: pop    rbx
    0x2daa158: pop    r14
    0x2daa15a: jmp    rax
    */
    xp2::unimplemented(0x2daa130);
}

// XP2 pending 0x2daa280
Repair::Repair() {
    /* XP2 assembly
    0x2daa280: push   rbx
    0x2daa281: mov    rbx,rdi
    0x2daa284: call   1e27e20 <GameCore::Unit::Operations::BaseHandler::BaseHandler()@plt>
    0x2daa289: mov    rax,QWORD PTR [rip+0xd662f8]        # 3b10588 <vtable for GameCore::Unit::Operations::Repair+0xff18>
    0x2daa290: add    rax,0x10
    0x2daa294: mov    QWORD PTR [rbx],rax
    0x2daa297: call   1efdec0 <GameCore::Unit::Operations::Repair::GetOperationHash()@plt>
    0x2daa29c: mov    DWORD PTR [rbx+0xc],eax
    0x2daa29f: pop    rbx
    0x2daa2a0: ret
    */
    xp2::unimplemented(0x2daa280);
}

// XP2 pending 0x2daa590
bool Repair::MakeRequest(GameCore::ImprovementTypes improvement, GameCore::Unit::Operations::Request * pkRequest) {
    /* XP2 assembly
    0x2daa590: push   rbp
    0x2daa591: push   r15
    0x2daa593: push   r14
    0x2daa595: push   r12
    0x2daa597: push   rbx
    0x2daa598: sub    rsp,0x20
    0x2daa59c: mov    r12,rsi
    0x2daa59f: mov    r14d,edi
    0x2daa5a2: call   1f37a00 <GameCore::Unit::Operations::Manager::Get()@plt>
    0x2daa5a7: mov    rbp,rax
    0x2daa5aa: mov    rax,QWORD PTR [rbp+0x0]
    0x2daa5ae: mov    rbx,QWORD PTR [rax+0x98]
    0x2daa5b5: call   1efdec0 <GameCore::Unit::Operations::Repair::GetOperationHash()@plt>
    0x2daa5ba: mov    rdi,rbp
    0x2daa5bd: mov    esi,eax
    0x2daa5bf: call   rbx
    0x2daa5c1: mov    rbp,rax
    0x2daa5c4: test   rbp,rbp
    0x2daa5c7: je     2daa642
    0x2daa5c9: mov    rdi,rbp
    0x2daa5cc: call   1e4b880 <GameCore::Unit::Operations::BaseHandler::GetType() const@plt>
    0x2daa5d1: mov    DWORD PTR [r12],eax
    0x2daa5d5: mov    rax,QWORD PTR [rbp+0x0]
    0x2daa5d9: mov    r15,rsp
    0x2daa5dc: mov    rdi,r15
    0x2daa5df: mov    rsi,rbp
    0x2daa5e2: call   QWORD PTR [rax+0x80]
    0x2daa5e8: mov    rax,QWORD PTR [rsp]
    0x2daa5ec: mov    rcx,QWORD PTR [rsp+0x8]
    0x2daa5f1: xorps  xmm0,xmm0
    0x2daa5f4: movaps XMMWORD PTR [rsp],xmm0
    0x2daa5f8: mov    rdx,QWORD PTR [r12+0x8]
    0x2daa5fd: mov    QWORD PTR [rsp+0x10],rdx
    0x2daa602: mov    QWORD PTR [r12+0x8],rax
    0x2daa607: mov    rax,QWORD PTR [r12+0x10]
    0x2daa60c: mov    QWORD PTR [rsp+0x18],rax
    0x2daa611: mov    QWORD PTR [r12+0x10],rcx
    0x2daa616: lea    rdi,[rsp+0x10]
    0x2daa61b: call   1f424d0 <std::__1::shared_ptr<GameCore::SharedParameters::Instance>::~shared_ptr()@plt>
    0x2daa620: mov    rdi,r15
    0x2daa623: call   1f424d0 <std::__1::shared_ptr<GameCore::SharedParameters::Instance>::~shared_ptr()@plt>
    0x2daa628: mov    rax,QWORD PTR [rbp+0x0]
    0x2daa62c: mov    rsi,QWORD PTR [r12+0x8]
    0x2daa631: mov    rdi,rbp
    0x2daa634: call   QWORD PTR [rax+0x88]
    0x2daa63a: mov    DWORD PTR [rax+0xc],r14d
    0x2daa63e: mov    al,0x1
    0x2daa640: jmp    2daa644
    0x2daa642: xor    eax,eax
    0x2daa644: add    rsp,0x20
    0x2daa648: pop    rbx
    0x2daa649: pop    r12
    0x2daa64b: pop    r14
    0x2daa64d: pop    r15
    0x2daa64f: pop    rbp
    0x2daa650: ret
    */
    xp2::unimplemented(0x2daa590);
}

// XP2 pending 0x2daa7c0
Repair::~Repair() {
    /* XP2 assembly
    0x2daa7c0: push   rbx
    0x2daa7c1: mov    rbx,rdi
    0x2daa7c4: call   1ee23e0 <GameCore::Unit::Operations::BaseHandler::~BaseHandler()@plt>
    0x2daa7c9: mov    rdi,rbx
    0x2daa7cc: pop    rbx
    0x2daa7cd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2daa7c0);
}

// XP2 pending 0x2daa220
xp2::Type<"AutoVariableString"> Repair::ClassParameters::toString() const {
    /* XP2 assembly
    0x2daa220: push   rbp
    0x2daa221: push   r14
    0x2daa223: push   rbx
    0x2daa224: mov    r14,rsi
    0x2daa227: mov    rbx,rdi
    0x2daa22a: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x2daa22f: mov    esi,0x80
    0x2daa234: mov    rdi,rbx
    0x2daa237: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x2daa23c: mov    ebp,DWORD PTR [r14+0xc]
    0x2daa240: mov    edi,ebp
    0x2daa242: call   1e90ac0 <GameCore::Types::GetName(GameCore::ImprovementTypes)@plt>
    0x2daa247: mov    rcx,rax
    0x2daa24a: mov    r8d,DWORD PTR [r14+0x8]
    0x2daa24e: lea    rsi,[rip+0x1ead0e]        # 2f94f63 <typeinfo name for std::__1::default_delete<GameCore::Unit::Operations::BuildDistrict::ClassParameters>+0xc3>
    0x2daa255: xor    eax,eax
    0x2daa257: mov    rdi,rbx
    0x2daa25a: mov    edx,ebp
    0x2daa25c: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x2daa261: mov    rax,rbx
    0x2daa264: pop    rbx
    0x2daa265: pop    r14
    0x2daa267: pop    rbp
    0x2daa268: ret
    0x2daa269: mov    rbp,rax
    0x2daa26c: mov    rdi,rbx
    0x2daa26f: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2daa274: mov    rdi,rbp
    0x2daa277: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2daa220);
}

// XP2 pending 0x2daa710
Repair::ClassParameters::ClassParameters() {
    /* XP2 assembly
    0x2daa710: push   rbx
    0x2daa711: mov    rbx,rdi
    0x2daa714: call   1f55ab0 <GameCore::SharedParameters::Instance::Instance()@plt>
    0x2daa719: mov    rax,QWORD PTR [rip+0xd675c8]        # 3b11ce8 <vtable for GameCore::Unit::Operations::Repair::ClassParameters+0x115a0>
    0x2daa720: add    rax,0x10
    0x2daa724: mov    QWORD PTR [rbx],rax
    0x2daa727: mov    DWORD PTR [rbx+0xc],0xffffffff
    0x2daa72e: pop    rbx
    0x2daa72f: ret
    */
    xp2::unimplemented(0x2daa710);
}

// XP2 pending 0x2daa7a0
Repair::ClassParameters::~ClassParameters() {
    /* XP2 assembly
    0x2daa7a0: push   rbx
    0x2daa7a1: mov    rbx,rdi
    0x2daa7a4: call   1f17660 <GameCore::SharedParameters::Instance::~Instance()@plt>
    0x2daa7a9: mov    rdi,rbx
    0x2daa7ac: pop    rbx
    0x2daa7ad: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2daa7a0);
}

} // namespace xp2::GameCore::Unit::Operations
