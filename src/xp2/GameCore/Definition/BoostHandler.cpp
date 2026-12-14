#include "xp2/GameCore/Definition/BoostHandler.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x21136a0
const GameCore::Definition::BoostName * BoostHandler::GetBoostTypeReference() const {
    /* XP2 assembly
    0x21136a0: mov    rax,QWORD PTR [rdi+0x90]
    0x21136a7: ret
    */
    xp2::unimplemented(0x21136a0);
}

// XP2 pending 0x21136b0
int32_t BoostHandler::GetDatabaseRowId() const {
    /* XP2 assembly
    0x21136b0: mov    eax,DWORD PTR [rdi+0x10]
    0x21136b3: ret
    */
    xp2::unimplemented(0x21136b0);
}

// XP2 pending 0x2113a00
const char * BoostHandler::GetBehaviorTree() const {
    /* XP2 assembly
    0x2113a00: push   rbx
    0x2113a01: mov    rbx,rdi
    0x2113a04: add    rbx,0x30
    0x2113a08: mov    rdi,rbx
    0x2113a0b: call   1e8df60 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::IsValid() const@plt>
    0x2113a10: test   al,al
    0x2113a12: je     2113a25
    0x2113a14: mov    rdi,rbx
    0x2113a17: call   1e63aa0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Get() const@plt>
    0x2113a1c: mov    rdi,rax
    0x2113a1f: pop    rbx
    0x2113a20: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2113a25: xor    eax,eax
    0x2113a27: pop    rbx
    0x2113a28: ret
    */
    xp2::unimplemented(0x2113a00);
}

// XP2 pending 0x2113a30
uint32_t BoostHandler::GetOperationNameHash() const {
    /* XP2 assembly
    0x2113a30: mov    eax,DWORD PTR [rdi+0x18]
    0x2113a33: ret
    */
    xp2::unimplemented(0x2113a30);
}

// XP2 pending 0x2113a40
uint32_t BoostHandler::GetUniquenessTagHash() const {
    /* XP2 assembly
    0x2113a40: mov    eax,DWORD PTR [rdi+0x1c]
    0x2113a43: ret
    */
    xp2::unimplemented(0x2113a40);
}

// XP2 pending 0x2113a50
uint32_t BoostHandler::GetWinnowFunctionHash() const {
    /* XP2 assembly
    0x2113a50: mov    eax,DWORD PTR [rdi+0x20]
    0x2113a53: ret
    */
    xp2::unimplemented(0x2113a50);
}

// XP2 pending 0x21ec070
void BoostHandler::SetBehaviorTree(const char * behaviorTree) {
    /* XP2 assembly
    0x21ec070: push   r14
    0x21ec072: push   rbx
    0x21ec073: push   rax
    0x21ec074: mov    rbx,rdi
    0x21ec077: test   rsi,rsi
    0x21ec07a: je     21ec0a6
    0x21ec07c: mov    r14,rsp
    0x21ec07f: mov    rdi,r14
    0x21ec082: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x21ec087: add    rbx,0x30
    0x21ec08b: mov    rdi,rbx
    0x21ec08e: mov    rsi,r14
    0x21ec091: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x21ec096: mov    rdi,rsp
    0x21ec099: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21ec09e: add    rsp,0x8
    0x21ec0a2: pop    rbx
    0x21ec0a3: pop    r14
    0x21ec0a5: ret
    0x21ec0a6: add    rbx,0x30
    0x21ec0aa: mov    rdi,rbx
    0x21ec0ad: add    rsp,0x8
    0x21ec0b1: pop    rbx
    0x21ec0b2: pop    r14
    0x21ec0b4: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x21ec0b9: mov    rbx,rax
    0x21ec0bc: mov    rdi,rsp
    0x21ec0bf: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21ec0c4: mov    rdi,rbx
    0x21ec0c7: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x21ec070);
}

// XP2 pending 0x21ec0d0
void BoostHandler::SetHandlerId(const char * handlerId) {
    /* XP2 assembly
    0x21ec0d0: push   r14
    0x21ec0d2: push   rbx
    0x21ec0d3: push   rax
    0x21ec0d4: mov    rbx,rdi
    0x21ec0d7: test   rsi,rsi
    0x21ec0da: je     21ec106
    0x21ec0dc: mov    r14,rsp
    0x21ec0df: mov    rdi,r14
    0x21ec0e2: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x21ec0e7: add    rbx,0x40
    0x21ec0eb: mov    rdi,rbx
    0x21ec0ee: mov    rsi,r14
    0x21ec0f1: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x21ec0f6: mov    rdi,rsp
    0x21ec0f9: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21ec0fe: add    rsp,0x8
    0x21ec102: pop    rbx
    0x21ec103: pop    r14
    0x21ec105: ret
    0x21ec106: add    rbx,0x40
    0x21ec10a: mov    rdi,rbx
    0x21ec10d: add    rsp,0x8
    0x21ec111: pop    rbx
    0x21ec112: pop    r14
    0x21ec114: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x21ec119: mov    rbx,rax
    0x21ec11c: mov    rdi,rsp
    0x21ec11f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21ec124: mov    rdi,rbx
    0x21ec127: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x21ec0d0);
}

// XP2 pending 0x21ec130
void BoostHandler::SetLuaScript(const char * luaScript) {
    /* XP2 assembly
    0x21ec130: push   r14
    0x21ec132: push   rbx
    0x21ec133: push   rax
    0x21ec134: mov    rbx,rdi
    0x21ec137: test   rsi,rsi
    0x21ec13a: je     21ec166
    0x21ec13c: mov    r14,rsp
    0x21ec13f: mov    rdi,r14
    0x21ec142: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x21ec147: add    rbx,0x50
    0x21ec14b: mov    rdi,rbx
    0x21ec14e: mov    rsi,r14
    0x21ec151: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x21ec156: mov    rdi,rsp
    0x21ec159: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21ec15e: add    rsp,0x8
    0x21ec162: pop    rbx
    0x21ec163: pop    r14
    0x21ec165: ret
    0x21ec166: add    rbx,0x50
    0x21ec16a: mov    rdi,rbx
    0x21ec16d: add    rsp,0x8
    0x21ec171: pop    rbx
    0x21ec172: pop    r14
    0x21ec174: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x21ec179: mov    rbx,rax
    0x21ec17c: mov    rdi,rsp
    0x21ec17f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21ec184: mov    rdi,rbx
    0x21ec187: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x21ec130);
}

// XP2 pending 0x21ec190
void BoostHandler::SetOperationName(const char * operationName) {
    /* XP2 assembly
    0x21ec190: push   r15
    0x21ec192: push   r14
    0x21ec194: push   rbx
    0x21ec195: sub    rsp,0x10
    0x21ec199: mov    rbx,rsi
    0x21ec19c: mov    r14,rdi
    0x21ec19f: test   rbx,rbx
    0x21ec1a2: je     21ec1d4
    0x21ec1a4: lea    r15,[rsp+0x8]
    0x21ec1a9: mov    rdi,r15
    0x21ec1ac: mov    rsi,rbx
    0x21ec1af: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x21ec1b4: lea    rdi,[r14+0x60]
    0x21ec1b8: mov    rsi,r15
    0x21ec1bb: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x21ec1c0: lea    rdi,[rsp+0x8]
    0x21ec1c5: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21ec1ca: mov    rdi,rbx
    0x21ec1cd: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21ec1d2: jmp    21ec1df
    0x21ec1d4: lea    rdi,[r14+0x60]
    0x21ec1d8: call   1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x21ec1dd: xor    eax,eax
    0x21ec1df: mov    DWORD PTR [r14+0x18],eax
    0x21ec1e3: add    rsp,0x10
    0x21ec1e7: pop    rbx
    0x21ec1e8: pop    r14
    0x21ec1ea: pop    r15
    0x21ec1ec: ret
    0x21ec1ed: mov    rbx,rax
    0x21ec1f0: lea    rdi,[rsp+0x8]
    0x21ec1f5: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21ec1fa: mov    rdi,rbx
    0x21ec1fd: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x21ec190);
}

// XP2 pending 0x21ec210
void BoostHandler::SetTechBoostType(const char * techBoostType) {
    /* XP2 assembly
    0x21ec210: add    rdi,0x28
    0x21ec214: test   rsi,rsi
    0x21ec217: je     21ec21e
    0x21ec219: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21ec21e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    xp2::unimplemented(0x21ec210);
}

// XP2 pending 0x21ec230
void BoostHandler::SetUniquenessTag(const char * uniquenessTag) {
    /* XP2 assembly
    0x21ec230: push   r15
    0x21ec232: push   r14
    0x21ec234: push   rbx
    0x21ec235: sub    rsp,0x10
    0x21ec239: mov    rbx,rsi
    0x21ec23c: mov    r14,rdi
    0x21ec23f: test   rbx,rbx
    0x21ec242: je     21ec274
    0x21ec244: lea    r15,[rsp+0x8]
    0x21ec249: mov    rdi,r15
    0x21ec24c: mov    rsi,rbx
    0x21ec24f: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x21ec254: lea    rdi,[r14+0x70]
    0x21ec258: mov    rsi,r15
    0x21ec25b: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x21ec260: lea    rdi,[rsp+0x8]
    0x21ec265: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21ec26a: mov    rdi,rbx
    0x21ec26d: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21ec272: jmp    21ec27f
    0x21ec274: lea    rdi,[r14+0x70]
    0x21ec278: call   1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x21ec27d: xor    eax,eax
    0x21ec27f: mov    DWORD PTR [r14+0x1c],eax
    0x21ec283: add    rsp,0x10
    0x21ec287: pop    rbx
    0x21ec288: pop    r14
    0x21ec28a: pop    r15
    0x21ec28c: ret
    0x21ec28d: mov    rbx,rax
    0x21ec290: lea    rdi,[rsp+0x8]
    0x21ec295: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21ec29a: mov    rdi,rbx
    0x21ec29d: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x21ec230);
}

// XP2 pending 0x21ec2b0
void BoostHandler::SetWinnowFunction(const char * winnowFunction) {
    /* XP2 assembly
    0x21ec2b0: push   r15
    0x21ec2b2: push   r14
    0x21ec2b4: push   rbx
    0x21ec2b5: sub    rsp,0x10
    0x21ec2b9: mov    rbx,rsi
    0x21ec2bc: mov    r14,rdi
    0x21ec2bf: test   rbx,rbx
    0x21ec2c2: je     21ec2f7
    0x21ec2c4: lea    r15,[rsp+0x8]
    0x21ec2c9: mov    rdi,r15
    0x21ec2cc: mov    rsi,rbx
    0x21ec2cf: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x21ec2d4: mov    rdi,r14
    0x21ec2d7: sub    rdi,0xffffffffffffff80
    0x21ec2db: mov    rsi,r15
    0x21ec2de: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x21ec2e3: lea    rdi,[rsp+0x8]
    0x21ec2e8: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21ec2ed: mov    rdi,rbx
    0x21ec2f0: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21ec2f5: jmp    21ec305
    0x21ec2f7: mov    rdi,r14
    0x21ec2fa: sub    rdi,0xffffffffffffff80
    0x21ec2fe: call   1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x21ec303: xor    eax,eax
    0x21ec305: mov    DWORD PTR [r14+0x20],eax
    0x21ec309: add    rsp,0x10
    0x21ec30d: pop    rbx
    0x21ec30e: pop    r14
    0x21ec310: pop    r15
    0x21ec312: ret
    0x21ec313: mov    rbx,rax
    0x21ec316: lea    rdi,[rsp+0x8]
    0x21ec31b: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21ec320: mov    rdi,rbx
    0x21ec323: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x21ec2b0);
}

// XP2 pending 0x22243d0
BoostHandler::BoostHandler() {
    /* XP2 assembly
    0x22243d0: push   rbp
    0x22243d1: push   r15
    0x22243d3: push   r14
    0x22243d5: push   r13
    0x22243d7: push   r12
    0x22243d9: push   rbx
    0x22243da: sub    rsp,0x18
    0x22243de: mov    rbx,rdi
    0x22243e1: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x22243e6: mov    rax,QWORD PTR [rip+0x18fd043]        # 3b21430 <vtable for GameCore::Definition::BoostHandler+0xfd988>
    0x22243ed: add    rax,0x10
    0x22243f1: mov    QWORD PTR [rbx],rax
    0x22243f4: lea    r14,[rbx+0x28]
    0x22243f8: mov    rdi,r14
    0x22243fb: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2224400: lea    rbp,[rbx+0x30]
    0x2224404: mov    rdi,rbp
    0x2224407: mov    QWORD PTR [rsp+0x10],r14
    0x222440c: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x2224411: lea    r12,[rbx+0x40]
    0x2224415: mov    rdi,r12
    0x2224418: mov    QWORD PTR [rsp+0x8],rbp
    0x222441d: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x2224422: lea    r15,[rbx+0x50]
    0x2224426: mov    rdi,r15
    0x2224429: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x222442e: lea    r13,[rbx+0x60]
    0x2224432: mov    rdi,r13
    0x2224435: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x222443a: lea    r14,[rbx+0x70]
    0x222443e: mov    rdi,r14
    0x2224441: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x2224446: mov    rdi,rbx
    0x2224449: sub    rdi,0xffffffffffffff80
    0x222444d: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x2224452: add    rsp,0x18
    0x2224456: pop    rbx
    0x2224457: pop    r12
    0x2224459: pop    r13
    0x222445b: pop    r14
    0x222445d: pop    r15
    0x222445f: pop    rbp
    0x2224460: ret
    0x2224461: mov    rbp,rax
    0x2224464: mov    rdi,r14
    0x2224467: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x222446c: jmp    2224471
    0x222446e: mov    rbp,rax
    0x2224471: mov    rdi,r13
    0x2224474: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2224479: jmp    222447e
    0x222447b: mov    rbp,rax
    0x222447e: mov    rdi,r15
    0x2224481: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2224486: jmp    222448b
    0x2224488: mov    rbp,rax
    0x222448b: mov    rdi,r12
    0x222448e: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2224493: jmp    2224498
    0x2224495: mov    rbp,rax
    0x2224498: mov    rdi,QWORD PTR [rsp+0x8]
    0x222449d: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x22244a2: mov    rdi,QWORD PTR [rsp+0x10]
    0x22244a7: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22244ac: mov    rdi,rbx
    0x22244af: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x22244b4: mov    rdi,rbp
    0x22244b7: call   1f76d40 <_Unwind_Resume@plt>
    0x22244bc: mov    rbp,rax
    0x22244bf: jmp    22244a2
    0x22244c1: mov    rbp,rax
    0x22244c4: jmp    22244ac
    */
    xp2::unimplemented(0x22243d0);
}

// XP2 pending 0x22244d0
void BoostHandler::SetDatabaseRowId(int32_t rowId) {
    /* XP2 assembly
    0x22244d0: mov    DWORD PTR [rdi+0x10],esi
    0x22244d3: ret
    */
    xp2::unimplemented(0x22244d0);
}

// XP2 pending 0x2278dc0
// XP2 pending 0x2278e20
BoostHandler::~BoostHandler() {
    /* XP2 assembly
    0x2278dc0: push   rbx
    0x2278dc1: mov    rbx,rdi
    0x2278dc4: mov    rax,QWORD PTR [rip+0x18a8665]        # 3b21430 <vtable for GameCore::Definition::BoostHandler+0xfd988>
    0x2278dcb: add    rax,0x10
    0x2278dcf: mov    QWORD PTR [rbx],rax
    0x2278dd2: sub    rdi,0xffffffffffffff80
    0x2278dd6: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2278ddb: lea    rdi,[rbx+0x70]
    0x2278ddf: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2278de4: lea    rdi,[rbx+0x60]
    0x2278de8: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2278ded: lea    rdi,[rbx+0x50]
    0x2278df1: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2278df6: lea    rdi,[rbx+0x40]
    0x2278dfa: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2278dff: lea    rdi,[rbx+0x30]
    0x2278e03: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2278e08: lea    rdi,[rbx+0x28]
    0x2278e0c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2278e11: mov    rdi,rbx
    0x2278e14: pop    rbx
    0x2278e15: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x2278e20: push   rbx
    0x2278e21: mov    rbx,rdi
    0x2278e24: call   1e507c0 <GameCore::Definition::BoostHandler::~BoostHandler()@plt>
    0x2278e29: mov    rdi,rbx
    0x2278e2c: pop    rbx
    0x2278e2d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2278dc0);
}

// XP2 pending 0x22845a0
void BoostHandler::SetBoostTypeReference(const GameCore::Definition::BoostName * boostTypeReference) {
    /* XP2 assembly
    0x22845a0: mov    QWORD PTR [rdi+0x90],rsi
    0x22845a7: ret
    */
    xp2::unimplemented(0x22845a0);
}

// XP2 pending 0x22afea0
void BoostHandler::SetCollectionIndex(uint32_t index) {
    /* XP2 assembly
    0x22afea0: mov    DWORD PTR [rdi+0x14],esi
    0x22afea3: ret
    */
    xp2::unimplemented(0x22afea0);
}

// XP2 pending 0x231af30
void BoostHandler::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231af30: ret
    */
    xp2::unimplemented(0x231af30);
}

} // namespace xp2::GameCore::Definition
