#include "xp2/GameCore/Definition/TurnSegment.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x221a9d0
void TurnSegment::SetName(const char * name) {
    /* XP2 assembly
    0x221a9d0: push   r14
    0x221a9d2: push   rbx
    0x221a9d3: push   rax
    0x221a9d4: mov    rbx,rdi
    0x221a9d7: test   rsi,rsi
    0x221a9da: je     221aa06
    0x221a9dc: mov    r14,rsp
    0x221a9df: mov    rdi,r14
    0x221a9e2: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x221a9e7: add    rbx,0x30
    0x221a9eb: mov    rdi,rbx
    0x221a9ee: mov    rsi,r14
    0x221a9f1: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x221a9f6: mov    rdi,rsp
    0x221a9f9: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x221a9fe: add    rsp,0x8
    0x221aa02: pop    rbx
    0x221aa03: pop    r14
    0x221aa05: ret
    0x221aa06: add    rbx,0x30
    0x221aa0a: mov    rdi,rbx
    0x221aa0d: add    rsp,0x8
    0x221aa11: pop    rbx
    0x221aa12: pop    r14
    0x221aa14: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x221aa19: mov    rbx,rax
    0x221aa1c: mov    rdi,rsp
    0x221aa1f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x221aa24: mov    rdi,rbx
    0x221aa27: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x221a9d0);
}

// XP2 pending 0x221aa30
void TurnSegment::SetSound(const char * sound) {
    /* XP2 assembly
    0x221aa30: push   r14
    0x221aa32: push   rbx
    0x221aa33: push   rax
    0x221aa34: mov    rbx,rdi
    0x221aa37: test   rsi,rsi
    0x221aa3a: je     221aa66
    0x221aa3c: mov    r14,rsp
    0x221aa3f: mov    rdi,r14
    0x221aa42: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x221aa47: add    rbx,0x40
    0x221aa4b: mov    rdi,rbx
    0x221aa4e: mov    rsi,r14
    0x221aa51: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x221aa56: mov    rdi,rsp
    0x221aa59: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x221aa5e: add    rsp,0x8
    0x221aa62: pop    rbx
    0x221aa63: pop    r14
    0x221aa65: ret
    0x221aa66: add    rbx,0x40
    0x221aa6a: mov    rdi,rbx
    0x221aa6d: add    rsp,0x8
    0x221aa71: pop    rbx
    0x221aa72: pop    r14
    0x221aa74: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x221aa79: mov    rbx,rax
    0x221aa7c: mov    rdi,rsp
    0x221aa7f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x221aa84: mov    rdi,rbx
    0x221aa87: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x221aa30);
}

// XP2 pending 0x221aa90
void TurnSegment::SetTurnSegmentType(const char * turnSegmentType) {
    /* XP2 assembly
    0x221aa90: push   r14
    0x221aa92: push   rbx
    0x221aa93: push   rax
    0x221aa94: mov    rbx,rsi
    0x221aa97: mov    r14,rdi
    0x221aa9a: lea    rdi,[r14+0x28]
    0x221aa9e: test   rbx,rbx
    0x221aaa1: je     221aab5
    0x221aaa3: mov    rsi,rbx
    0x221aaa6: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x221aaab: mov    rdi,rbx
    0x221aaae: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x221aab3: jmp    221aabc
    0x221aab5: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x221aaba: xor    eax,eax
    0x221aabc: mov    DWORD PTR [r14+0x18],eax
    0x221aac0: add    rsp,0x8
    0x221aac4: pop    rbx
    0x221aac5: pop    r14
    0x221aac7: ret
    */
    xp2::unimplemented(0x221aa90);
}

// XP2 pending 0x2273130
TurnSegment::TurnSegment() {
    /* XP2 assembly
    0x2273130: push   r15
    0x2273132: push   r14
    0x2273134: push   r12
    0x2273136: push   rbx
    0x2273137: push   rax
    0x2273138: mov    rbx,rdi
    0x227313b: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x2273140: mov    rax,QWORD PTR [rip+0x18aad29]        # 3b1de70 <vtable for GameCore::Definition::TurnSegment+0xf6148>
    0x2273147: add    rax,0x10
    0x227314b: mov    QWORD PTR [rbx],rax
    0x227314e: lea    r14,[rbx+0x28]
    0x2273152: mov    rdi,r14
    0x2273155: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x227315a: lea    r12,[rbx+0x30]
    0x227315e: mov    rdi,r12
    0x2273161: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x2273166: lea    rdi,[rbx+0x40]
    0x227316a: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x227316f: add    rsp,0x8
    0x2273173: pop    rbx
    0x2273174: pop    r12
    0x2273176: pop    r14
    0x2273178: pop    r15
    0x227317a: ret
    0x227317b: mov    r15,rax
    0x227317e: mov    rdi,r12
    0x2273181: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2273186: jmp    227318b
    0x2273188: mov    r15,rax
    0x227318b: mov    rdi,r14
    0x227318e: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2273193: jmp    2273198
    0x2273195: mov    r15,rax
    0x2273198: mov    rdi,rbx
    0x227319b: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x22731a0: mov    rdi,r15
    0x22731a3: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2273130);
}

// XP2 pending 0x22731b0
void TurnSegment::SetDatabaseRowId(int32_t rowId) {
    /* XP2 assembly
    0x22731b0: mov    DWORD PTR [rdi+0x10],esi
    0x22731b3: ret
    */
    xp2::unimplemented(0x22731b0);
}

// XP2 pending 0x22731c0
void TurnSegment::SetIsAllowStrategicCommands(bool allowStrategicCommands) {
    /* XP2 assembly
    0x22731c0: mov    al,BYTE PTR [rdi+0x50]
    0x22731c3: and    al,0xfe
    0x22731c5: or     al,sil
    0x22731c8: mov    BYTE PTR [rdi+0x50],al
    0x22731cb: ret
    */
    xp2::unimplemented(0x22731c0);
}

// XP2 pending 0x22731d0
void TurnSegment::SetIsAllowTacticalCommands(bool allowTacticalCommands) {
    /* XP2 assembly
    0x22731d0: mov    al,BYTE PTR [rdi+0x50]
    0x22731d3: add    sil,sil
    0x22731d6: and    al,0xfd
    0x22731d8: or     al,sil
    0x22731db: mov    BYTE PTR [rdi+0x50],al
    0x22731de: ret
    */
    xp2::unimplemented(0x22731d0);
}

// XP2 pending 0x22731e0
void TurnSegment::SetIsAllowTurnUnready(bool allowTurnUnready) {
    /* XP2 assembly
    0x22731e0: mov    al,BYTE PTR [rdi+0x50]
    0x22731e3: shl    sil,0x2
    0x22731e7: and    al,0xfb
    0x22731e9: or     al,sil
    0x22731ec: mov    BYTE PTR [rdi+0x50],al
    0x22731ef: ret
    */
    xp2::unimplemented(0x22731e0);
}

// XP2 pending 0x22731f0
void TurnSegment::SetTimeLimit_Base(int32_t timeLimit_Base) {
    /* XP2 assembly
    0x22731f0: mov    DWORD PTR [rdi+0x1c],esi
    0x22731f3: ret
    */
    xp2::unimplemented(0x22731f0);
}

// XP2 pending 0x2273200
void TurnSegment::SetTimeLimit_PerCity(int32_t timeLimit_PerCity) {
    /* XP2 assembly
    0x2273200: mov    DWORD PTR [rdi+0x20],esi
    0x2273203: ret
    */
    xp2::unimplemented(0x2273200);
}

// XP2 pending 0x2273210
void TurnSegment::SetTimeLimit_PerUnit(int32_t timeLimit_PerUnit) {
    /* XP2 assembly
    0x2273210: mov    DWORD PTR [rdi+0x24],esi
    0x2273213: ret
    */
    xp2::unimplemented(0x2273210);
}

// XP2 pending 0x2281080
// XP2 pending 0x22810c0
TurnSegment::~TurnSegment() {
    /* XP2 assembly
    0x2281080: push   rbx
    0x2281081: mov    rbx,rdi
    0x2281084: mov    rax,QWORD PTR [rip+0x189cde5]        # 3b1de70 <vtable for GameCore::Definition::TurnSegment+0xf6148>
    0x228108b: add    rax,0x10
    0x228108f: mov    QWORD PTR [rbx],rax
    0x2281092: lea    rdi,[rbx+0x40]
    0x2281096: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x228109b: lea    rdi,[rbx+0x30]
    0x228109f: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x22810a4: lea    rdi,[rbx+0x28]
    0x22810a8: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22810ad: mov    rdi,rbx
    0x22810b0: pop    rbx
    0x22810b1: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x22810c0: push   rbx
    0x22810c1: mov    rbx,rdi
    0x22810c4: call   1f18ec0 <GameCore::Definition::TurnSegment::~TurnSegment()@plt>
    0x22810c9: mov    rdi,rbx
    0x22810cc: pop    rbx
    0x22810cd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2281080);
}

// XP2 pending 0x230de50
void TurnSegment::SetCollectionIndex(uint32_t index) {
    /* XP2 assembly
    0x230de50: mov    DWORD PTR [rdi+0x14],esi
    0x230de53: ret
    */
    xp2::unimplemented(0x230de50);
}

// XP2 pending 0x231eb80
void TurnSegment::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231eb80: push   r14
    0x231eb82: push   rbx
    0x231eb83: push   rax
    0x231eb84: mov    r14,rsi
    0x231eb87: mov    rbx,rdi
    0x231eb8a: call   1f25850 <GameCore::Definition::TurnSegment::GetTypeName() const@plt>
    0x231eb8f: mov    rdi,rbx
    0x231eb92: mov    rsi,r14
    0x231eb95: mov    rdx,rax
    0x231eb98: add    rsp,0x8
    0x231eb9c: pop    rbx
    0x231eb9d: pop    r14
    0x231eb9f: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    xp2::unimplemented(0x231eb80);
}

// XP2 pending 0x231ebb0
const char * TurnSegment::GetTypeName() const {
    /* XP2 assembly
    0x231ebb0: add    rdi,0x28
    0x231ebb4: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    xp2::unimplemented(0x231ebb0);
}

// XP2 pending 0x2323810
int32_t TurnSegment::GetDatabaseRowId() const {
    /* XP2 assembly
    0x2323810: mov    eax,DWORD PTR [rdi+0x10]
    0x2323813: ret
    */
    xp2::unimplemented(0x2323810);
}

// XP2 pending 0x2a55bf0
const char * TurnSegment::GetSound() const {
    /* XP2 assembly
    0x2a55bf0: push   rbx
    0x2a55bf1: mov    rbx,rdi
    0x2a55bf4: add    rbx,0x40
    0x2a55bf8: mov    rdi,rbx
    0x2a55bfb: call   1e8df60 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::IsValid() const@plt>
    0x2a55c00: test   al,al
    0x2a55c02: je     2a55c15
    0x2a55c04: mov    rdi,rbx
    0x2a55c07: call   1e63aa0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Get() const@plt>
    0x2a55c0c: mov    rdi,rax
    0x2a55c0f: pop    rbx
    0x2a55c10: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2a55c15: xor    eax,eax
    0x2a55c17: pop    rbx
    0x2a55c18: ret
    */
    xp2::unimplemented(0x2a55bf0);
}

} // namespace xp2::GameCore::Definition
