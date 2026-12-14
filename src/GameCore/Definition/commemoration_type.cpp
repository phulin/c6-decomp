#include "GameCore/Definition/commemoration_type.hpp"

namespace GameCore::Definition {

// XP2 pending 0x2112860
int32_t CommemorationType::GetDatabaseRowId() const {
    /* XP2 assembly
    0x2112860: mov    eax,DWORD PTR [rdi+0x10]
    0x2112863: ret
    */
    ::xp2::unimplemented(0x2112860);
}

// XP2 pending 0x21f0590
void CommemorationType::SetCategoryDescription(const char * categoryDescription) {
    /* XP2 assembly
    0x21f0590: push   r14
    0x21f0592: push   rbx
    0x21f0593: push   rax
    0x21f0594: mov    rbx,rdi
    0x21f0597: test   rsi,rsi
    0x21f059a: je     21f05c6
    0x21f059c: mov    r14,rsp
    0x21f059f: mov    rdi,r14
    0x21f05a2: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x21f05a7: add    rbx,0x48
    0x21f05ab: mov    rdi,rbx
    0x21f05ae: mov    rsi,r14
    0x21f05b1: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x21f05b6: mov    rdi,rsp
    0x21f05b9: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21f05be: add    rsp,0x8
    0x21f05c2: pop    rbx
    0x21f05c3: pop    r14
    0x21f05c5: ret
    0x21f05c6: add    rbx,0x48
    0x21f05ca: mov    rdi,rbx
    0x21f05cd: add    rsp,0x8
    0x21f05d1: pop    rbx
    0x21f05d2: pop    r14
    0x21f05d4: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x21f05d9: mov    rbx,rax
    0x21f05dc: mov    rdi,rsp
    0x21f05df: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21f05e4: mov    rdi,rbx
    0x21f05e7: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x21f0590);
}

// XP2 pending 0x21f05f0
void CommemorationType::SetCommemorationType(const char * commemorationType) {
    /* XP2 assembly
    0x21f05f0: push   r14
    0x21f05f2: push   rbx
    0x21f05f3: push   rax
    0x21f05f4: mov    rbx,rsi
    0x21f05f7: mov    r14,rdi
    0x21f05fa: lea    rdi,[r14+0x20]
    0x21f05fe: test   rbx,rbx
    0x21f0601: je     21f0615
    0x21f0603: mov    rsi,rbx
    0x21f0606: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21f060b: mov    rdi,rbx
    0x21f060e: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21f0613: jmp    21f061c
    0x21f0615: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x21f061a: xor    eax,eax
    0x21f061c: mov    DWORD PTR [r14+0x18],eax
    0x21f0620: add    rsp,0x8
    0x21f0624: pop    rbx
    0x21f0625: pop    r14
    0x21f0627: ret
    */
    ::xp2::unimplemented(0x21f05f0);
}

// XP2 pending 0x21f0630
void CommemorationType::SetDarkAgeBonusDescription(const char * darkAgeBonusDescription) {
    /* XP2 assembly
    0x21f0630: push   r14
    0x21f0632: push   rbx
    0x21f0633: push   rax
    0x21f0634: mov    rbx,rdi
    0x21f0637: test   rsi,rsi
    0x21f063a: je     21f0666
    0x21f063c: mov    r14,rsp
    0x21f063f: mov    rdi,r14
    0x21f0642: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x21f0647: add    rbx,0x58
    0x21f064b: mov    rdi,rbx
    0x21f064e: mov    rsi,r14
    0x21f0651: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x21f0656: mov    rdi,rsp
    0x21f0659: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21f065e: add    rsp,0x8
    0x21f0662: pop    rbx
    0x21f0663: pop    r14
    0x21f0665: ret
    0x21f0666: add    rbx,0x58
    0x21f066a: mov    rdi,rbx
    0x21f066d: add    rsp,0x8
    0x21f0671: pop    rbx
    0x21f0672: pop    r14
    0x21f0674: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x21f0679: mov    rbx,rax
    0x21f067c: mov    rdi,rsp
    0x21f067f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21f0684: mov    rdi,rbx
    0x21f0687: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x21f0630);
}

// XP2 pending 0x21f0690
void CommemorationType::SetGoldenAgeBonusDescription(const char * goldenAgeBonusDescription) {
    /* XP2 assembly
    0x21f0690: push   r14
    0x21f0692: push   rbx
    0x21f0693: push   rax
    0x21f0694: mov    rbx,rdi
    0x21f0697: test   rsi,rsi
    0x21f069a: je     21f06c6
    0x21f069c: mov    r14,rsp
    0x21f069f: mov    rdi,r14
    0x21f06a2: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x21f06a7: add    rbx,0x68
    0x21f06ab: mov    rdi,rbx
    0x21f06ae: mov    rsi,r14
    0x21f06b1: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x21f06b6: mov    rdi,rsp
    0x21f06b9: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21f06be: add    rsp,0x8
    0x21f06c2: pop    rbx
    0x21f06c3: pop    r14
    0x21f06c5: ret
    0x21f06c6: add    rbx,0x68
    0x21f06ca: mov    rdi,rbx
    0x21f06cd: add    rsp,0x8
    0x21f06d1: pop    rbx
    0x21f06d2: pop    r14
    0x21f06d4: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x21f06d9: mov    rbx,rax
    0x21f06dc: mov    rdi,rsp
    0x21f06df: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21f06e4: mov    rdi,rbx
    0x21f06e7: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x21f0690);
}

// XP2 pending 0x21f06f0
void CommemorationType::SetMaximumGameEra(const char * maximumGameEra) {
    /* XP2 assembly
    0x21f06f0: push   r14
    0x21f06f2: push   rbx
    0x21f06f3: push   rax
    0x21f06f4: mov    rbx,rdi
    0x21f06f7: test   rsi,rsi
    0x21f06fa: je     21f0726
    0x21f06fc: mov    r14,rsp
    0x21f06ff: mov    rdi,r14
    0x21f0702: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x21f0707: add    rbx,0x28
    0x21f070b: mov    rdi,rbx
    0x21f070e: mov    rsi,r14
    0x21f0711: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x21f0716: mov    rdi,rsp
    0x21f0719: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21f071e: add    rsp,0x8
    0x21f0722: pop    rbx
    0x21f0723: pop    r14
    0x21f0725: ret
    0x21f0726: add    rbx,0x28
    0x21f072a: mov    rdi,rbx
    0x21f072d: add    rsp,0x8
    0x21f0731: pop    rbx
    0x21f0732: pop    r14
    0x21f0734: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x21f0739: mov    rbx,rax
    0x21f073c: mov    rdi,rsp
    0x21f073f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21f0744: mov    rdi,rbx
    0x21f0747: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x21f06f0);
}

// XP2 pending 0x21f0750
void CommemorationType::SetMinimumGameEra(const char * minimumGameEra) {
    /* XP2 assembly
    0x21f0750: push   r14
    0x21f0752: push   rbx
    0x21f0753: push   rax
    0x21f0754: mov    rbx,rdi
    0x21f0757: test   rsi,rsi
    0x21f075a: je     21f0786
    0x21f075c: mov    r14,rsp
    0x21f075f: mov    rdi,r14
    0x21f0762: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x21f0767: add    rbx,0x38
    0x21f076b: mov    rdi,rbx
    0x21f076e: mov    rsi,r14
    0x21f0771: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x21f0776: mov    rdi,rsp
    0x21f0779: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21f077e: add    rsp,0x8
    0x21f0782: pop    rbx
    0x21f0783: pop    r14
    0x21f0785: ret
    0x21f0786: add    rbx,0x38
    0x21f078a: mov    rdi,rbx
    0x21f078d: add    rsp,0x8
    0x21f0791: pop    rbx
    0x21f0792: pop    r14
    0x21f0794: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x21f0799: mov    rbx,rax
    0x21f079c: mov    rdi,rsp
    0x21f079f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21f07a4: mov    rdi,rbx
    0x21f07a7: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x21f0750);
}

// XP2 pending 0x21f07b0
void CommemorationType::SetNormalAgeBonusDescription(const char * normalAgeBonusDescription) {
    /* XP2 assembly
    0x21f07b0: push   r14
    0x21f07b2: push   rbx
    0x21f07b3: push   rax
    0x21f07b4: mov    rbx,rdi
    0x21f07b7: test   rsi,rsi
    0x21f07ba: je     21f07e6
    0x21f07bc: mov    r14,rsp
    0x21f07bf: mov    rdi,r14
    0x21f07c2: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x21f07c7: add    rbx,0x78
    0x21f07cb: mov    rdi,rbx
    0x21f07ce: mov    rsi,r14
    0x21f07d1: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x21f07d6: mov    rdi,rsp
    0x21f07d9: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21f07de: add    rsp,0x8
    0x21f07e2: pop    rbx
    0x21f07e3: pop    r14
    0x21f07e5: ret
    0x21f07e6: add    rbx,0x78
    0x21f07ea: mov    rdi,rbx
    0x21f07ed: add    rsp,0x8
    0x21f07f1: pop    rbx
    0x21f07f2: pop    r14
    0x21f07f4: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x21f07f9: mov    rbx,rax
    0x21f07fc: mov    rdi,rsp
    0x21f07ff: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21f0804: mov    rdi,rbx
    0x21f0807: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x21f07b0);
}

// XP2 pending 0x222a990
void CommemorationType::Construct() {
    /* XP2 assembly
    0x222a990: push   rbp
    0x222a991: push   r15
    0x222a993: push   r14
    0x222a995: push   r13
    0x222a997: push   r12
    0x222a999: push   rbx
    0x222a99a: sub    rsp,0x18
    0x222a99e: mov    rbx,rdi
    0x222a9a1: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x222a9a6: mov    rax,QWORD PTR [rip+0x18e1123]        # 3b0bad0 <vtable for GameCore::Definition::CommemorationType+0xe7868>
    0x222a9ad: add    rax,0x10
    0x222a9b1: mov    QWORD PTR [rbx],rax
    0x222a9b4: lea    r14,[rbx+0x20]
    0x222a9b8: mov    rdi,r14
    0x222a9bb: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x222a9c0: lea    rbp,[rbx+0x28]
    0x222a9c4: mov    rdi,rbp
    0x222a9c7: mov    QWORD PTR [rsp+0x10],r14
    0x222a9cc: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x222a9d1: lea    r12,[rbx+0x38]
    0x222a9d5: mov    rdi,r12
    0x222a9d8: mov    QWORD PTR [rsp+0x8],rbp
    0x222a9dd: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x222a9e2: lea    r15,[rbx+0x48]
    0x222a9e6: mov    rdi,r15
    0x222a9e9: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x222a9ee: lea    r13,[rbx+0x58]
    0x222a9f2: mov    rdi,r13
    0x222a9f5: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x222a9fa: lea    r14,[rbx+0x68]
    0x222a9fe: mov    rdi,r14
    0x222aa01: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x222aa06: lea    rdi,[rbx+0x78]
    0x222aa0a: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x222aa0f: lea    rdi,[rbx+0x88]
    0x222aa16: call   1f94fa0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::CommemorationModifiers>::DefinitionReferenceCollection()@plt>
    0x222aa1b: add    rbx,0xa0
    0x222aa22: mov    rdi,rbx
    0x222aa25: add    rsp,0x18
    0x222aa29: pop    rbx
    0x222aa2a: pop    r12
    0x222aa2c: pop    r13
    0x222aa2e: pop    r14
    0x222aa30: pop    r15
    0x222aa32: pop    rbp
    0x222aa33: jmp    1fb63f0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::ComplimentModifiers>::DefinitionReferenceCollection()@plt>
    0x222aa38: mov    rbp,rax
    0x222aa3b: mov    rdi,r14
    0x222aa3e: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x222aa43: jmp    222aa48
    0x222aa45: mov    rbp,rax
    0x222aa48: mov    rdi,r13
    0x222aa4b: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x222aa50: jmp    222aa55
    0x222aa52: mov    rbp,rax
    0x222aa55: mov    rdi,r15
    0x222aa58: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x222aa5d: jmp    222aa62
    0x222aa5f: mov    rbp,rax
    0x222aa62: mov    rdi,r12
    0x222aa65: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x222aa6a: jmp    222aa6f
    0x222aa6c: mov    rbp,rax
    0x222aa6f: mov    rdi,QWORD PTR [rsp+0x8]
    0x222aa74: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x222aa79: mov    rdi,QWORD PTR [rsp+0x10]
    0x222aa7e: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x222aa83: mov    rdi,rbx
    0x222aa86: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x222aa8b: mov    rdi,rbp
    0x222aa8e: call   1f76d40 <_Unwind_Resume@plt>
    0x222aa93: mov    rbp,rax
    0x222aa96: jmp    222aa79
    0x222aa98: mov    rbp,rax
    0x222aa9b: jmp    222aa83
    */
    ::xp2::unimplemented(0x222a990);
}

// XP2 pending 0x222aaa0
void CommemorationType::SetDatabaseRowId(int32_t rowId) {
    /* XP2 assembly
    0x222aaa0: mov    DWORD PTR [rdi+0x10],esi
    0x222aaa3: ret
    */
    ::xp2::unimplemented(0x222aaa0);
}

// XP2 pending 0x227a220
// XP2 pending 0x227a2a0
void CommemorationType::Destruct() {
    /* XP2 assembly
    0x227a220: push   rbx
    0x227a221: mov    rbx,rdi
    0x227a224: mov    rax,QWORD PTR [rip+0x18918a5]        # 3b0bad0 <vtable for GameCore::Definition::CommemorationType+0xe7868>
    0x227a22b: add    rax,0x10
    0x227a22f: mov    QWORD PTR [rbx],rax
    0x227a232: lea    rdi,[rbx+0xa0]
    0x227a239: call   1e715e0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::ComplimentModifiers>::~DefinitionReferenceCollection()@plt>
    0x227a23e: lea    rdi,[rbx+0x88]
    0x227a245: call   1faa910 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::CommemorationModifiers>::~DefinitionReferenceCollection()@plt>
    0x227a24a: lea    rdi,[rbx+0x78]
    0x227a24e: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227a253: lea    rdi,[rbx+0x68]
    0x227a257: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227a25c: lea    rdi,[rbx+0x58]
    0x227a260: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227a265: lea    rdi,[rbx+0x48]
    0x227a269: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227a26e: lea    rdi,[rbx+0x38]
    0x227a272: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227a277: lea    rdi,[rbx+0x28]
    0x227a27b: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227a280: lea    rdi,[rbx+0x20]
    0x227a284: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227a289: mov    rdi,rbx
    0x227a28c: pop    rbx
    0x227a28d: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x227a2a0: push   rbx
    0x227a2a1: mov    rbx,rdi
    0x227a2a4: call   1ef5da0 <GameCore::Definition::CommemorationType::~CommemorationType()@plt>
    0x227a2a9: mov    rdi,rbx
    0x227a2ac: pop    rbx
    0x227a2ad: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x227a220);
}

// XP2 pending 0x228b660
void CommemorationType::SetCommemorationCollection(GameCore::Definition::CommemorationModifiersReferenceCollection && commemorationCollection) {
    /* XP2 assembly
    0x228b660: add    rdi,0x88
    0x228b667: jmp    1fb53f0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::CommemorationModifiers>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::CommemorationModifiers>&&)@plt>
    */
    ::xp2::unimplemented(0x228b660);
}

// XP2 pending 0x228b9e0
void CommemorationType::SetComplimentCollection(GameCore::Definition::ComplimentModifiersReferenceCollection && complimentCollection) {
    /* XP2 assembly
    0x228b9e0: add    rdi,0xa0
    0x228b9e7: jmp    1ebddd0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::ComplimentModifiers>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::ComplimentModifiers>&&)@plt>
    */
    ::xp2::unimplemented(0x228b9e0);
}

// XP2 pending 0x228baa0
void CommemorationType::SetMaximumGameEraReference(const GameCore::Definition::Era * maximumGameEraReference) {
    /* XP2 assembly
    0x228baa0: mov    QWORD PTR [rdi+0xb8],rsi
    0x228baa7: ret
    */
    ::xp2::unimplemented(0x228baa0);
}

// XP2 pending 0x228bad0
void CommemorationType::SetMinimumGameEraReference(const GameCore::Definition::Era * minimumGameEraReference) {
    /* XP2 assembly
    0x228bad0: mov    QWORD PTR [rdi+0xc0],rsi
    0x228bad7: ret
    */
    ::xp2::unimplemented(0x228bad0);
}

// XP2 pending 0x22b9970
void CommemorationType::SetCollectionIndex(uint32_t index) {
    /* XP2 assembly
    0x22b9970: mov    DWORD PTR [rdi+0x14],esi
    0x22b9973: ret
    */
    ::xp2::unimplemented(0x22b9970);
}

// XP2 pending 0x231b4d0
void CommemorationType::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231b4d0: push   r14
    0x231b4d2: push   rbx
    0x231b4d3: push   rax
    0x231b4d4: mov    r14,rsi
    0x231b4d7: mov    rbx,rdi
    0x231b4da: call   1f11cf0 <GameCore::Definition::CommemorationType::GetTypeName() const@plt>
    0x231b4df: mov    rdi,rbx
    0x231b4e2: mov    rsi,r14
    0x231b4e5: mov    rdx,rax
    0x231b4e8: add    rsp,0x8
    0x231b4ec: pop    rbx
    0x231b4ed: pop    r14
    0x231b4ef: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    ::xp2::unimplemented(0x231b4d0);
}

// XP2 pending 0x231b500
const char * CommemorationType::GetTypeName() const {
    /* XP2 assembly
    0x231b500: add    rdi,0x20
    0x231b504: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    ::xp2::unimplemented(0x231b500);
}

} // namespace GameCore::Definition
