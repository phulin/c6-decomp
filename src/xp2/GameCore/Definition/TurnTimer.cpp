#include "xp2/GameCore/Definition/TurnTimer.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x221aca0
void TurnTimer::SetDescription(const char * description) {
    /* XP2 assembly
    0x221aca0: add    rdi,0x20
    0x221aca4: test   rsi,rsi
    0x221aca7: je     221acae
    0x221aca9: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x221acae: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    xp2::unimplemented(0x221aca0);
}

// XP2 pending 0x221acc0
void TurnTimer::SetName(const char * name) {
    /* XP2 assembly
    0x221acc0: add    rdi,0x28
    0x221acc4: test   rsi,rsi
    0x221acc7: je     221acce
    0x221acc9: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x221acce: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    xp2::unimplemented(0x221acc0);
}

// XP2 pending 0x221ace0
void TurnTimer::SetTurnTimerType(const char * turnTimerType) {
    /* XP2 assembly
    0x221ace0: push   r14
    0x221ace2: push   rbx
    0x221ace3: push   rax
    0x221ace4: mov    rbx,rsi
    0x221ace7: mov    r14,rdi
    0x221acea: lea    rdi,[r14+0x30]
    0x221acee: test   rbx,rbx
    0x221acf1: je     221ad05
    0x221acf3: mov    rsi,rbx
    0x221acf6: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x221acfb: mov    rdi,rbx
    0x221acfe: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x221ad03: jmp    221ad0c
    0x221ad05: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x221ad0a: xor    eax,eax
    0x221ad0c: mov    DWORD PTR [r14+0x18],eax
    0x221ad10: add    rsp,0x8
    0x221ad14: pop    rbx
    0x221ad15: pop    r14
    0x221ad17: ret
    */
    xp2::unimplemented(0x221ace0);
}

// XP2 pending 0x2273220
TurnTimer::TurnTimer() {
    /* XP2 assembly
    0x2273220: push   r15
    0x2273222: push   r14
    0x2273224: push   r12
    0x2273226: push   rbx
    0x2273227: push   rax
    0x2273228: mov    rbx,rdi
    0x227322b: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x2273230: mov    rax,QWORD PTR [rip+0x18a4701]        # 3b17938 <vtable for GameCore::Definition::TurnTimer+0xefbd0>
    0x2273237: add    rax,0x10
    0x227323b: mov    QWORD PTR [rbx],rax
    0x227323e: lea    r14,[rbx+0x20]
    0x2273242: mov    rdi,r14
    0x2273245: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x227324a: lea    r12,[rbx+0x28]
    0x227324e: mov    rdi,r12
    0x2273251: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2273256: lea    rdi,[rbx+0x30]
    0x227325a: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x227325f: add    rsp,0x8
    0x2273263: pop    rbx
    0x2273264: pop    r12
    0x2273266: pop    r14
    0x2273268: pop    r15
    0x227326a: ret
    0x227326b: mov    r15,rax
    0x227326e: mov    rdi,r12
    0x2273271: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2273276: jmp    227327b
    0x2273278: mov    r15,rax
    0x227327b: mov    rdi,r14
    0x227327e: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2273283: jmp    2273288
    0x2273285: mov    r15,rax
    0x2273288: mov    rdi,rbx
    0x227328b: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x2273290: mov    rdi,r15
    0x2273293: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2273220);
}

// XP2 pending 0x22732a0
void TurnTimer::SetDatabaseRowId(int32_t rowId) {
    /* XP2 assembly
    0x22732a0: mov    DWORD PTR [rdi+0x10],esi
    0x22732a3: ret
    */
    xp2::unimplemented(0x22732a0);
}

// XP2 pending 0x22810e0
// XP2 pending 0x2281120
TurnTimer::~TurnTimer() {
    /* XP2 assembly
    0x22810e0: push   rbx
    0x22810e1: mov    rbx,rdi
    0x22810e4: mov    rax,QWORD PTR [rip+0x189684d]        # 3b17938 <vtable for GameCore::Definition::TurnTimer+0xefbd0>
    0x22810eb: add    rax,0x10
    0x22810ef: mov    QWORD PTR [rbx],rax
    0x22810f2: lea    rdi,[rbx+0x30]
    0x22810f6: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22810fb: lea    rdi,[rbx+0x28]
    0x22810ff: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2281104: lea    rdi,[rbx+0x20]
    0x2281108: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x228110d: mov    rdi,rbx
    0x2281110: pop    rbx
    0x2281111: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x2281120: push   rbx
    0x2281121: mov    rbx,rdi
    0x2281124: call   1e1efa0 <GameCore::Definition::TurnTimer::~TurnTimer()@plt>
    0x2281129: mov    rdi,rbx
    0x228112c: pop    rbx
    0x228112d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x22810e0);
}

// XP2 pending 0x230e680
void TurnTimer::SetCollectionIndex(uint32_t index) {
    /* XP2 assembly
    0x230e680: mov    DWORD PTR [rdi+0x14],esi
    0x230e683: ret
    */
    xp2::unimplemented(0x230e680);
}

// XP2 pending 0x230ebb0
uint32_t TurnTimer::GetTypeHash() const {
    /* XP2 assembly
    0x230ebb0: mov    eax,DWORD PTR [rdi+0x18]
    0x230ebb3: ret
    */
    xp2::unimplemented(0x230ebb0);
}

// XP2 pending 0x231ebe0
void TurnTimer::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231ebe0: push   r14
    0x231ebe2: push   rbx
    0x231ebe3: push   rax
    0x231ebe4: mov    r14,rsi
    0x231ebe7: mov    rbx,rdi
    0x231ebea: call   1ea6920 <GameCore::Definition::TurnTimer::GetTypeName() const@plt>
    0x231ebef: mov    rdi,rbx
    0x231ebf2: mov    rsi,r14
    0x231ebf5: mov    rdx,rax
    0x231ebf8: add    rsp,0x8
    0x231ebfc: pop    rbx
    0x231ebfd: pop    r14
    0x231ebff: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    xp2::unimplemented(0x231ebe0);
}

// XP2 pending 0x231ec10
const char * TurnTimer::GetTypeName() const {
    /* XP2 assembly
    0x231ec10: add    rdi,0x30
    0x231ec14: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    xp2::unimplemented(0x231ec10);
}

// XP2 pending 0x2c85530
const char * TurnTimer::GetName() const {
    /* XP2 assembly
    0x2c85530: add    rdi,0x28
    0x2c85534: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    xp2::unimplemented(0x2c85530);
}

} // namespace xp2::GameCore::Definition
