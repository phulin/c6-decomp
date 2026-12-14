#include "xp2/GameCore/Definition/EmergencyGoalText.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x21f67a0
void EmergencyGoalText::SetGoalDescription(const char * goalDescription) {
    /* XP2 assembly
    0x21f67a0: push   r14
    0x21f67a2: push   rbx
    0x21f67a3: push   rax
    0x21f67a4: mov    rbx,rdi
    0x21f67a7: test   rsi,rsi
    0x21f67aa: je     21f67d6
    0x21f67ac: mov    r14,rsp
    0x21f67af: mov    rdi,r14
    0x21f67b2: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x21f67b7: add    rbx,0x28
    0x21f67bb: mov    rdi,rbx
    0x21f67be: mov    rsi,r14
    0x21f67c1: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x21f67c6: mov    rdi,rsp
    0x21f67c9: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21f67ce: add    rsp,0x8
    0x21f67d2: pop    rbx
    0x21f67d3: pop    r14
    0x21f67d5: ret
    0x21f67d6: add    rbx,0x28
    0x21f67da: mov    rdi,rbx
    0x21f67dd: add    rsp,0x8
    0x21f67e1: pop    rbx
    0x21f67e2: pop    r14
    0x21f67e4: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x21f67e9: mov    rbx,rax
    0x21f67ec: mov    rdi,rsp
    0x21f67ef: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21f67f4: mov    rdi,rbx
    0x21f67f7: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x21f67a0);
}

// XP2 pending 0x21f6800
void EmergencyGoalText::SetGoalType(const char * goalType) {
    /* XP2 assembly
    0x21f6800: push   r14
    0x21f6802: push   rbx
    0x21f6803: push   rax
    0x21f6804: mov    rbx,rsi
    0x21f6807: mov    r14,rdi
    0x21f680a: lea    rdi,[r14+0x20]
    0x21f680e: test   rbx,rbx
    0x21f6811: je     21f6825
    0x21f6813: mov    rsi,rbx
    0x21f6816: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21f681b: mov    rdi,rbx
    0x21f681e: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21f6823: jmp    21f682c
    0x21f6825: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x21f682a: xor    eax,eax
    0x21f682c: mov    DWORD PTR [r14+0x18],eax
    0x21f6830: add    rsp,0x8
    0x21f6834: pop    rbx
    0x21f6835: pop    r14
    0x21f6837: ret
    */
    xp2::unimplemented(0x21f6800);
}

// XP2 pending 0x21f6840
void EmergencyGoalText::SetListGoal(const char * listGoal) {
    /* XP2 assembly
    0x21f6840: push   r14
    0x21f6842: push   rbx
    0x21f6843: push   rax
    0x21f6844: mov    rbx,rdi
    0x21f6847: test   rsi,rsi
    0x21f684a: je     21f6876
    0x21f684c: mov    r14,rsp
    0x21f684f: mov    rdi,r14
    0x21f6852: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x21f6857: add    rbx,0x38
    0x21f685b: mov    rdi,rbx
    0x21f685e: mov    rsi,r14
    0x21f6861: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x21f6866: mov    rdi,rsp
    0x21f6869: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21f686e: add    rsp,0x8
    0x21f6872: pop    rbx
    0x21f6873: pop    r14
    0x21f6875: ret
    0x21f6876: add    rbx,0x38
    0x21f687a: mov    rdi,rbx
    0x21f687d: add    rsp,0x8
    0x21f6881: pop    rbx
    0x21f6882: pop    r14
    0x21f6884: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x21f6889: mov    rbx,rax
    0x21f688c: mov    rdi,rsp
    0x21f688f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21f6894: mov    rdi,rbx
    0x21f6897: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x21f6840);
}

// XP2 pending 0x21f68a0
void EmergencyGoalText::SetShortGoalDescription(const char * shortGoalDescription) {
    /* XP2 assembly
    0x21f68a0: push   r14
    0x21f68a2: push   rbx
    0x21f68a3: push   rax
    0x21f68a4: mov    rbx,rdi
    0x21f68a7: test   rsi,rsi
    0x21f68aa: je     21f68d6
    0x21f68ac: mov    r14,rsp
    0x21f68af: mov    rdi,r14
    0x21f68b2: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x21f68b7: add    rbx,0x48
    0x21f68bb: mov    rdi,rbx
    0x21f68be: mov    rsi,r14
    0x21f68c1: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x21f68c6: mov    rdi,rsp
    0x21f68c9: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21f68ce: add    rsp,0x8
    0x21f68d2: pop    rbx
    0x21f68d3: pop    r14
    0x21f68d5: ret
    0x21f68d6: add    rbx,0x48
    0x21f68da: mov    rdi,rbx
    0x21f68dd: add    rsp,0x8
    0x21f68e1: pop    rbx
    0x21f68e2: pop    r14
    0x21f68e4: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x21f68e9: mov    rbx,rax
    0x21f68ec: mov    rdi,rsp
    0x21f68ef: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21f68f4: mov    rdi,rbx
    0x21f68f7: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x21f68a0);
}

// XP2 pending 0x21f6900
void EmergencyGoalText::SetShortTargetGoalDescription(const char * shortTargetGoalDescription) {
    /* XP2 assembly
    0x21f6900: push   r14
    0x21f6902: push   rbx
    0x21f6903: push   rax
    0x21f6904: mov    rbx,rdi
    0x21f6907: test   rsi,rsi
    0x21f690a: je     21f6936
    0x21f690c: mov    r14,rsp
    0x21f690f: mov    rdi,r14
    0x21f6912: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x21f6917: add    rbx,0x58
    0x21f691b: mov    rdi,rbx
    0x21f691e: mov    rsi,r14
    0x21f6921: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x21f6926: mov    rdi,rsp
    0x21f6929: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21f692e: add    rsp,0x8
    0x21f6932: pop    rbx
    0x21f6933: pop    r14
    0x21f6935: ret
    0x21f6936: add    rbx,0x58
    0x21f693a: mov    rdi,rbx
    0x21f693d: add    rsp,0x8
    0x21f6941: pop    rbx
    0x21f6942: pop    r14
    0x21f6944: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x21f6949: mov    rbx,rax
    0x21f694c: mov    rdi,rsp
    0x21f694f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21f6954: mov    rdi,rbx
    0x21f6957: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x21f6900);
}

// XP2 pending 0x21f6960
void EmergencyGoalText::SetTargetListGoal(const char * targetListGoal) {
    /* XP2 assembly
    0x21f6960: push   r14
    0x21f6962: push   rbx
    0x21f6963: push   rax
    0x21f6964: mov    rbx,rdi
    0x21f6967: test   rsi,rsi
    0x21f696a: je     21f6996
    0x21f696c: mov    r14,rsp
    0x21f696f: mov    rdi,r14
    0x21f6972: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x21f6977: add    rbx,0x68
    0x21f697b: mov    rdi,rbx
    0x21f697e: mov    rsi,r14
    0x21f6981: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x21f6986: mov    rdi,rsp
    0x21f6989: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21f698e: add    rsp,0x8
    0x21f6992: pop    rbx
    0x21f6993: pop    r14
    0x21f6995: ret
    0x21f6996: add    rbx,0x68
    0x21f699a: mov    rdi,rbx
    0x21f699d: add    rsp,0x8
    0x21f69a1: pop    rbx
    0x21f69a2: pop    r14
    0x21f69a4: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x21f69a9: mov    rbx,rax
    0x21f69ac: mov    rdi,rsp
    0x21f69af: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21f69b4: mov    rdi,rbx
    0x21f69b7: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x21f6960);
}

// XP2 pending 0x21f69c0
void EmergencyGoalText::SetTentativeGoalDescription(const char * tentativeGoalDescription) {
    /* XP2 assembly
    0x21f69c0: push   r14
    0x21f69c2: push   rbx
    0x21f69c3: push   rax
    0x21f69c4: mov    rbx,rdi
    0x21f69c7: test   rsi,rsi
    0x21f69ca: je     21f69f6
    0x21f69cc: mov    r14,rsp
    0x21f69cf: mov    rdi,r14
    0x21f69d2: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x21f69d7: add    rbx,0x78
    0x21f69db: mov    rdi,rbx
    0x21f69de: mov    rsi,r14
    0x21f69e1: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x21f69e6: mov    rdi,rsp
    0x21f69e9: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21f69ee: add    rsp,0x8
    0x21f69f2: pop    rbx
    0x21f69f3: pop    r14
    0x21f69f5: ret
    0x21f69f6: add    rbx,0x78
    0x21f69fa: mov    rdi,rbx
    0x21f69fd: add    rsp,0x8
    0x21f6a01: pop    rbx
    0x21f6a02: pop    r14
    0x21f6a04: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x21f6a09: mov    rbx,rax
    0x21f6a0c: mov    rdi,rsp
    0x21f6a0f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21f6a14: mov    rdi,rbx
    0x21f6a17: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x21f69c0);
}

// XP2 pending 0x2231b10
EmergencyGoalText::EmergencyGoalText() {
    /* XP2 assembly
    0x2231b10: push   rbp
    0x2231b11: push   r15
    0x2231b13: push   r14
    0x2231b15: push   r13
    0x2231b17: push   r12
    0x2231b19: push   rbx
    0x2231b1a: sub    rsp,0x18
    0x2231b1e: mov    rbx,rdi
    0x2231b21: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x2231b26: mov    rax,QWORD PTR [rip+0x18d9d93]        # 3b0b8c0 <vtable for GameCore::Definition::EmergencyGoalText+0xe6d98>
    0x2231b2d: add    rax,0x10
    0x2231b31: mov    QWORD PTR [rbx],rax
    0x2231b34: lea    r14,[rbx+0x20]
    0x2231b38: mov    rdi,r14
    0x2231b3b: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2231b40: lea    rbp,[rbx+0x28]
    0x2231b44: mov    rdi,rbp
    0x2231b47: mov    QWORD PTR [rsp+0x10],r14
    0x2231b4c: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x2231b51: lea    r12,[rbx+0x38]
    0x2231b55: mov    rdi,r12
    0x2231b58: mov    QWORD PTR [rsp+0x8],rbp
    0x2231b5d: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x2231b62: lea    r15,[rbx+0x48]
    0x2231b66: mov    rdi,r15
    0x2231b69: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x2231b6e: lea    r13,[rbx+0x58]
    0x2231b72: mov    rdi,r13
    0x2231b75: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x2231b7a: lea    r14,[rbx+0x68]
    0x2231b7e: mov    rdi,r14
    0x2231b81: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x2231b86: lea    rdi,[rbx+0x78]
    0x2231b8a: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x2231b8f: add    rsp,0x18
    0x2231b93: pop    rbx
    0x2231b94: pop    r12
    0x2231b96: pop    r13
    0x2231b98: pop    r14
    0x2231b9a: pop    r15
    0x2231b9c: pop    rbp
    0x2231b9d: ret
    0x2231b9e: mov    rbp,rax
    0x2231ba1: mov    rdi,r14
    0x2231ba4: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2231ba9: jmp    2231bae
    0x2231bab: mov    rbp,rax
    0x2231bae: mov    rdi,r13
    0x2231bb1: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2231bb6: jmp    2231bbb
    0x2231bb8: mov    rbp,rax
    0x2231bbb: mov    rdi,r15
    0x2231bbe: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2231bc3: jmp    2231bc8
    0x2231bc5: mov    rbp,rax
    0x2231bc8: mov    rdi,r12
    0x2231bcb: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2231bd0: jmp    2231bd5
    0x2231bd2: mov    rbp,rax
    0x2231bd5: mov    rdi,QWORD PTR [rsp+0x8]
    0x2231bda: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2231bdf: mov    rdi,QWORD PTR [rsp+0x10]
    0x2231be4: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2231be9: mov    rdi,rbx
    0x2231bec: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x2231bf1: mov    rdi,rbp
    0x2231bf4: call   1f76d40 <_Unwind_Resume@plt>
    0x2231bf9: mov    rbp,rax
    0x2231bfc: jmp    2231bdf
    0x2231bfe: mov    rbp,rax
    0x2231c01: jmp    2231be9
    */
    xp2::unimplemented(0x2231b10);
}

// XP2 pending 0x2231c10
void EmergencyGoalText::SetDatabaseRowId(int32_t rowId) {
    /* XP2 assembly
    0x2231c10: mov    DWORD PTR [rdi+0x10],esi
    0x2231c13: ret
    */
    xp2::unimplemented(0x2231c10);
}

// XP2 pending 0x227b590
// XP2 pending 0x227b5f0
EmergencyGoalText::~EmergencyGoalText() {
    /* XP2 assembly
    0x227b590: push   rbx
    0x227b591: mov    rbx,rdi
    0x227b594: mov    rax,QWORD PTR [rip+0x1890325]        # 3b0b8c0 <vtable for GameCore::Definition::EmergencyGoalText+0xe6d98>
    0x227b59b: add    rax,0x10
    0x227b59f: mov    QWORD PTR [rbx],rax
    0x227b5a2: lea    rdi,[rbx+0x78]
    0x227b5a6: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227b5ab: lea    rdi,[rbx+0x68]
    0x227b5af: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227b5b4: lea    rdi,[rbx+0x58]
    0x227b5b8: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227b5bd: lea    rdi,[rbx+0x48]
    0x227b5c1: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227b5c6: lea    rdi,[rbx+0x38]
    0x227b5ca: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227b5cf: lea    rdi,[rbx+0x28]
    0x227b5d3: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227b5d8: lea    rdi,[rbx+0x20]
    0x227b5dc: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227b5e1: mov    rdi,rbx
    0x227b5e4: pop    rbx
    0x227b5e5: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x227b5f0: push   rbx
    0x227b5f1: mov    rbx,rdi
    0x227b5f4: call   1f9b610 <GameCore::Definition::EmergencyGoalText::~EmergencyGoalText()@plt>
    0x227b5f9: mov    rdi,rbx
    0x227b5fc: pop    rbx
    0x227b5fd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x227b590);
}

// XP2 pending 0x2290150
int32_t EmergencyGoalText::GetDatabaseRowId() const {
    /* XP2 assembly
    0x2290150: mov    eax,DWORD PTR [rdi+0x10]
    0x2290153: ret
    */
    xp2::unimplemented(0x2290150);
}

// XP2 pending 0x22c6900
void EmergencyGoalText::SetCollectionIndex(uint32_t index) {
    /* XP2 assembly
    0x22c6900: mov    DWORD PTR [rdi+0x14],esi
    0x22c6903: ret
    */
    xp2::unimplemented(0x22c6900);
}

// XP2 pending 0x22c6e30
uint32_t EmergencyGoalText::GetTypeHash() const {
    /* XP2 assembly
    0x22c6e30: mov    eax,DWORD PTR [rdi+0x18]
    0x22c6e33: ret
    */
    xp2::unimplemented(0x22c6e30);
}

// XP2 pending 0x231bc50
void EmergencyGoalText::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231bc50: push   r14
    0x231bc52: push   rbx
    0x231bc53: push   rax
    0x231bc54: mov    r14,rsi
    0x231bc57: mov    rbx,rdi
    0x231bc5a: call   1efefc0 <GameCore::Definition::EmergencyGoalText::GetTypeName() const@plt>
    0x231bc5f: mov    rdi,rbx
    0x231bc62: mov    rsi,r14
    0x231bc65: mov    rdx,rax
    0x231bc68: add    rsp,0x8
    0x231bc6c: pop    rbx
    0x231bc6d: pop    r14
    0x231bc6f: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    xp2::unimplemented(0x231bc50);
}

// XP2 pending 0x231bc80
const char * EmergencyGoalText::GetTypeName() const {
    /* XP2 assembly
    0x231bc80: add    rdi,0x20
    0x231bc84: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    xp2::unimplemented(0x231bc80);
}

// XP2 pending 0x272eab0
const char * EmergencyGoalText::GetGoalDescription() const {
    /* XP2 assembly
    0x272eab0: push   rbx
    0x272eab1: mov    rbx,rdi
    0x272eab4: add    rbx,0x28
    0x272eab8: mov    rdi,rbx
    0x272eabb: call   1e8df60 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::IsValid() const@plt>
    0x272eac0: test   al,al
    0x272eac2: je     272ead5
    0x272eac4: mov    rdi,rbx
    0x272eac7: call   1e63aa0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Get() const@plt>
    0x272eacc: mov    rdi,rax
    0x272eacf: pop    rbx
    0x272ead0: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x272ead5: xor    eax,eax
    0x272ead7: pop    rbx
    0x272ead8: ret
    */
    xp2::unimplemented(0x272eab0);
}

// XP2 pending 0x272eae0
const char * EmergencyGoalText::GetTentativeGoalDescription() const {
    /* XP2 assembly
    0x272eae0: push   rbx
    0x272eae1: mov    rbx,rdi
    0x272eae4: add    rbx,0x78
    0x272eae8: mov    rdi,rbx
    0x272eaeb: call   1e8df60 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::IsValid() const@plt>
    0x272eaf0: test   al,al
    0x272eaf2: je     272eb05
    0x272eaf4: mov    rdi,rbx
    0x272eaf7: call   1e63aa0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Get() const@plt>
    0x272eafc: mov    rdi,rax
    0x272eaff: pop    rbx
    0x272eb00: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x272eb05: xor    eax,eax
    0x272eb07: pop    rbx
    0x272eb08: ret
    */
    xp2::unimplemented(0x272eae0);
}

// XP2 pending 0x272eb10
const char * EmergencyGoalText::GetShortGoalDescription() const {
    /* XP2 assembly
    0x272eb10: push   rbx
    0x272eb11: mov    rbx,rdi
    0x272eb14: add    rbx,0x48
    0x272eb18: mov    rdi,rbx
    0x272eb1b: call   1e8df60 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::IsValid() const@plt>
    0x272eb20: test   al,al
    0x272eb22: je     272eb35
    0x272eb24: mov    rdi,rbx
    0x272eb27: call   1e63aa0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Get() const@plt>
    0x272eb2c: mov    rdi,rax
    0x272eb2f: pop    rbx
    0x272eb30: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x272eb35: xor    eax,eax
    0x272eb37: pop    rbx
    0x272eb38: ret
    */
    xp2::unimplemented(0x272eb10);
}

// XP2 pending 0x272eb40
const char * EmergencyGoalText::GetShortTargetGoalDescription() const {
    /* XP2 assembly
    0x272eb40: push   rbx
    0x272eb41: mov    rbx,rdi
    0x272eb44: add    rbx,0x58
    0x272eb48: mov    rdi,rbx
    0x272eb4b: call   1e8df60 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::IsValid() const@plt>
    0x272eb50: test   al,al
    0x272eb52: je     272eb65
    0x272eb54: mov    rdi,rbx
    0x272eb57: call   1e63aa0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Get() const@plt>
    0x272eb5c: mov    rdi,rax
    0x272eb5f: pop    rbx
    0x272eb60: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x272eb65: xor    eax,eax
    0x272eb67: pop    rbx
    0x272eb68: ret
    */
    xp2::unimplemented(0x272eb40);
}

// XP2 pending 0x272ec80
const char * EmergencyGoalText::GetListGoal() const {
    /* XP2 assembly
    0x272ec80: push   rbx
    0x272ec81: mov    rbx,rdi
    0x272ec84: add    rbx,0x38
    0x272ec88: mov    rdi,rbx
    0x272ec8b: call   1e8df60 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::IsValid() const@plt>
    0x272ec90: test   al,al
    0x272ec92: je     272eca5
    0x272ec94: mov    rdi,rbx
    0x272ec97: call   1e63aa0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Get() const@plt>
    0x272ec9c: mov    rdi,rax
    0x272ec9f: pop    rbx
    0x272eca0: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x272eca5: xor    eax,eax
    0x272eca7: pop    rbx
    0x272eca8: ret
    */
    xp2::unimplemented(0x272ec80);
}

// XP2 pending 0x272ecb0
const char * EmergencyGoalText::GetTargetListGoal() const {
    /* XP2 assembly
    0x272ecb0: push   rbx
    0x272ecb1: mov    rbx,rdi
    0x272ecb4: add    rbx,0x68
    0x272ecb8: mov    rdi,rbx
    0x272ecbb: call   1e8df60 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::IsValid() const@plt>
    0x272ecc0: test   al,al
    0x272ecc2: je     272ecd5
    0x272ecc4: mov    rdi,rbx
    0x272ecc7: call   1e63aa0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Get() const@plt>
    0x272eccc: mov    rdi,rax
    0x272eccf: pop    rbx
    0x272ecd0: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x272ecd5: xor    eax,eax
    0x272ecd7: pop    rbx
    0x272ecd8: ret
    */
    xp2::unimplemented(0x272ecb0);
}

} // namespace xp2::GameCore::Definition
