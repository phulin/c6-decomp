#include "GameCore/Definition/victory.hpp"

namespace GameCore::Definition {

// XP2 pending 0x206df30
int32_t Victory::GetCriticalPercentage() const {
    /* XP2 assembly
    0x206df30: mov    eax,DWORD PTR [rdi+0x1c]
    0x206df33: ret
    */
    ::xp2::unimplemented(0x206df30);
}

// XP2 pending 0x20a0f60
uint32_t Victory::GetVictoryTypeHash() const {
    /* XP2 assembly
    0x20a0f60: mov    eax,DWORD PTR [rdi+0x18]
    0x20a0f63: ret
    */
    ::xp2::unimplemented(0x20a0f60);
}

// XP2 pending 0x221ec10
void Victory::SetBlurb(const char * blurb) {
    /* XP2 assembly
    0x221ec10: add    rdi,0x20
    0x221ec14: test   rsi,rsi
    0x221ec17: je     221ec1e
    0x221ec19: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x221ec1e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    ::xp2::unimplemented(0x221ec10);
}

// XP2 pending 0x221ec30
void Victory::SetDescription(const char * description) {
    /* XP2 assembly
    0x221ec30: push   r14
    0x221ec32: push   rbx
    0x221ec33: push   rax
    0x221ec34: mov    rbx,rdi
    0x221ec37: test   rsi,rsi
    0x221ec3a: je     221ec66
    0x221ec3c: mov    r14,rsp
    0x221ec3f: mov    rdi,r14
    0x221ec42: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x221ec47: add    rbx,0x40
    0x221ec4b: mov    rdi,rbx
    0x221ec4e: mov    rsi,r14
    0x221ec51: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x221ec56: mov    rdi,rsp
    0x221ec59: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x221ec5e: add    rsp,0x8
    0x221ec62: pop    rbx
    0x221ec63: pop    r14
    0x221ec65: ret
    0x221ec66: add    rbx,0x40
    0x221ec6a: mov    rdi,rbx
    0x221ec6d: add    rsp,0x8
    0x221ec71: pop    rbx
    0x221ec72: pop    r14
    0x221ec74: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x221ec79: mov    rbx,rax
    0x221ec7c: mov    rdi,rsp
    0x221ec7f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x221ec84: mov    rdi,rbx
    0x221ec87: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x221ec30);
}

// XP2 pending 0x221ec90
void Victory::SetIcon(const char * icon) {
    /* XP2 assembly
    0x221ec90: push   r14
    0x221ec92: push   rbx
    0x221ec93: push   rax
    0x221ec94: mov    rbx,rdi
    0x221ec97: test   rsi,rsi
    0x221ec9a: je     221ecc6
    0x221ec9c: mov    r14,rsp
    0x221ec9f: mov    rdi,r14
    0x221eca2: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x221eca7: add    rbx,0x50
    0x221ecab: mov    rdi,rbx
    0x221ecae: mov    rsi,r14
    0x221ecb1: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x221ecb6: mov    rdi,rsp
    0x221ecb9: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x221ecbe: add    rsp,0x8
    0x221ecc2: pop    rbx
    0x221ecc3: pop    r14
    0x221ecc5: ret
    0x221ecc6: add    rbx,0x50
    0x221ecca: mov    rdi,rbx
    0x221eccd: add    rsp,0x8
    0x221ecd1: pop    rbx
    0x221ecd2: pop    r14
    0x221ecd4: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x221ecd9: mov    rbx,rax
    0x221ecdc: mov    rdi,rsp
    0x221ecdf: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x221ece4: mov    rdi,rbx
    0x221ece7: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x221ec90);
}

// XP2 pending 0x221ecf0
void Victory::SetName(const char * name) {
    /* XP2 assembly
    0x221ecf0: add    rdi,0x28
    0x221ecf4: test   rsi,rsi
    0x221ecf7: je     221ecfe
    0x221ecf9: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x221ecfe: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    ::xp2::unimplemented(0x221ecf0);
}

// XP2 pending 0x221ed10
void Victory::SetRequirementSetId(const char * requirementSetId) {
    /* XP2 assembly
    0x221ed10: add    rdi,0x30
    0x221ed14: test   rsi,rsi
    0x221ed17: je     221ed1e
    0x221ed19: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x221ed1e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    ::xp2::unimplemented(0x221ed10);
}

// XP2 pending 0x221ed30
void Victory::SetVictoryType(const char * victoryType) {
    /* XP2 assembly
    0x221ed30: push   r14
    0x221ed32: push   rbx
    0x221ed33: push   rax
    0x221ed34: mov    rbx,rsi
    0x221ed37: mov    r14,rdi
    0x221ed3a: lea    rdi,[r14+0x38]
    0x221ed3e: test   rbx,rbx
    0x221ed41: je     221ed55
    0x221ed43: mov    rsi,rbx
    0x221ed46: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x221ed4b: mov    rdi,rbx
    0x221ed4e: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x221ed53: jmp    221ed5c
    0x221ed55: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x221ed5a: xor    eax,eax
    0x221ed5c: mov    DWORD PTR [r14+0x18],eax
    0x221ed60: add    rsp,0x8
    0x221ed64: pop    rbx
    0x221ed65: pop    r14
    0x221ed67: ret
    */
    ::xp2::unimplemented(0x221ed30);
}

// XP2 pending 0x2277620
void Victory::Construct() {
    /* XP2 assembly
    0x2277620: push   rbp
    0x2277621: push   r15
    0x2277623: push   r14
    0x2277625: push   r13
    0x2277627: push   r12
    0x2277629: push   rbx
    0x227762a: push   rax
    0x227762b: mov    rbx,rdi
    0x227762e: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x2277633: mov    rax,QWORD PTR [rip+0x18a05be]        # 3b17bf8 <vtable for GameCore::Definition::Victory+0xef910>
    0x227763a: add    rax,0x10
    0x227763e: mov    QWORD PTR [rbx],rax
    0x2277641: lea    r14,[rbx+0x20]
    0x2277645: mov    rdi,r14
    0x2277648: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x227764d: lea    r15,[rbx+0x28]
    0x2277651: mov    rdi,r15
    0x2277654: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2277659: lea    r12,[rbx+0x30]
    0x227765d: mov    rdi,r12
    0x2277660: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2277665: lea    rbp,[rbx+0x38]
    0x2277669: mov    rdi,rbp
    0x227766c: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2277671: lea    r13,[rbx+0x40]
    0x2277675: mov    rdi,r13
    0x2277678: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x227767d: lea    rdi,[rbx+0x50]
    0x2277681: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x2277686: add    rbx,0x61
    0x227768a: mov    rdi,rbx
    0x227768d: add    rsp,0x8
    0x2277691: pop    rbx
    0x2277692: pop    r12
    0x2277694: pop    r13
    0x2277696: pop    r14
    0x2277698: pop    r15
    0x227769a: pop    rbp
    0x227769b: jmp    1ea2c90 <GameCore::Optional<bool>::Optional()@plt>
    0x22776a0: mov    QWORD PTR [rsp],rax
    0x22776a4: mov    rdi,r13
    0x22776a7: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x22776ac: jmp    22776b2
    0x22776ae: mov    QWORD PTR [rsp],rax
    0x22776b2: mov    rdi,rbp
    0x22776b5: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22776ba: jmp    22776c0
    0x22776bc: mov    QWORD PTR [rsp],rax
    0x22776c0: mov    rdi,r12
    0x22776c3: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22776c8: jmp    22776ce
    0x22776ca: mov    QWORD PTR [rsp],rax
    0x22776ce: mov    rdi,r15
    0x22776d1: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22776d6: jmp    22776dc
    0x22776d8: mov    QWORD PTR [rsp],rax
    0x22776dc: mov    rdi,r14
    0x22776df: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22776e4: mov    rdi,rbx
    0x22776e7: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x22776ec: mov    rdi,QWORD PTR [rsp]
    0x22776f0: call   1f76d40 <_Unwind_Resume@plt>
    0x22776f5: mov    QWORD PTR [rsp],rax
    0x22776f9: jmp    22776e4
    */
    ::xp2::unimplemented(0x2277620);
}

// XP2 pending 0x2277700
void Victory::SetDatabaseRowId(int32_t rowId) {
    /* XP2 assembly
    0x2277700: mov    DWORD PTR [rdi+0x10],esi
    0x2277703: ret
    */
    ::xp2::unimplemented(0x2277700);
}

// XP2 pending 0x2277710
void Victory::SetCriticalPercentage(int32_t criticalPercentage) {
    /* XP2 assembly
    0x2277710: mov    DWORD PTR [rdi+0x1c],esi
    0x2277713: ret
    */
    ::xp2::unimplemented(0x2277710);
}

// XP2 pending 0x2277720
void Victory::SetIsEnabledByDefault(bool enabledByDefault) {
    /* XP2 assembly
    0x2277720: mov    al,BYTE PTR [rdi+0x60]
    0x2277723: and    al,0xfe
    0x2277725: or     al,sil
    0x2277728: mov    BYTE PTR [rdi+0x60],al
    0x227772b: ret
    */
    ::xp2::unimplemented(0x2277720);
}

// XP2 pending 0x2277730
void Victory::SetIsOneMoreTurn(const ::xp2::Type<"GameCore::Optional<bool>"> & oneMoreTurn) {
    /* XP2 assembly
    0x2277730: add    rdi,0x61
    0x2277734: jmp    1eedc50 <GameCore::Optional<bool>::operator=(GameCore::Optional<bool> const&)@plt>
    */
    ::xp2::unimplemented(0x2277730);
}

// XP2 pending 0x2277740
void Victory::SetIsRequiresMultipleTeams(bool requiresMultipleTeams) {
    /* XP2 assembly
    0x2277740: mov    al,BYTE PTR [rdi+0x60]
    0x2277743: add    sil,sil
    0x2277746: and    al,0xfd
    0x2277748: or     al,sil
    0x227774b: mov    BYTE PTR [rdi+0x60],al
    0x227774e: ret
    */
    ::xp2::unimplemented(0x2277740);
}

// XP2 pending 0x2281c30
// XP2 pending 0x2281c90
void Victory::Destruct() {
    /* XP2 assembly
    0x2281c30: push   rbx
    0x2281c31: mov    rbx,rdi
    0x2281c34: mov    rax,QWORD PTR [rip+0x1895fbd]        # 3b17bf8 <vtable for GameCore::Definition::Victory+0xef910>
    0x2281c3b: add    rax,0x10
    0x2281c3f: mov    QWORD PTR [rbx],rax
    0x2281c42: lea    rdi,[rbx+0x50]
    0x2281c46: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2281c4b: lea    rdi,[rbx+0x40]
    0x2281c4f: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2281c54: lea    rdi,[rbx+0x38]
    0x2281c58: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2281c5d: lea    rdi,[rbx+0x30]
    0x2281c61: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2281c66: lea    rdi,[rbx+0x28]
    0x2281c6a: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2281c6f: lea    rdi,[rbx+0x20]
    0x2281c73: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2281c78: mov    rdi,rbx
    0x2281c7b: pop    rbx
    0x2281c7c: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x2281c90: push   rbx
    0x2281c91: mov    rbx,rdi
    0x2281c94: call   1f494b0 <GameCore::Definition::Victory::~Victory()@plt>
    0x2281c99: mov    rdi,rbx
    0x2281c9c: pop    rbx
    0x2281c9d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x2281c30);
}

// XP2 pending 0x2317080
void Victory::SetCollectionIndex(uint32_t index) {
    /* XP2 assembly
    0x2317080: mov    DWORD PTR [rdi+0x14],esi
    0x2317083: ret
    */
    ::xp2::unimplemented(0x2317080);
}

// XP2 pending 0x231f260
void Victory::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231f260: push   r14
    0x231f262: push   rbx
    0x231f263: push   rax
    0x231f264: mov    r14,rsi
    0x231f267: mov    rbx,rdi
    0x231f26a: call   1f94140 <GameCore::Definition::Victory::GetTypeName() const@plt>
    0x231f26f: mov    rdi,rbx
    0x231f272: mov    rsi,r14
    0x231f275: mov    rdx,rax
    0x231f278: add    rsp,0x8
    0x231f27c: pop    rbx
    0x231f27d: pop    r14
    0x231f27f: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    ::xp2::unimplemented(0x231f260);
}

// XP2 pending 0x2321aa0
int32_t Victory::GetDatabaseRowId() const {
    /* XP2 assembly
    0x2321aa0: mov    eax,DWORD PTR [rdi+0x10]
    0x2321aa3: ret
    */
    ::xp2::unimplemented(0x2321aa0);
}

// XP2 pending 0x2907470
const char * Victory::GetVictoryType() const {
    /* XP2 assembly
    0x2907470: add    rdi,0x38
    0x2907474: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    ::xp2::unimplemented(0x2907470);
}

// XP2 pending 0x295c900
const char * Victory::GetName() const {
    /* XP2 assembly
    0x295c900: add    rdi,0x28
    0x295c904: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    ::xp2::unimplemented(0x295c900);
}

} // namespace GameCore::Definition
