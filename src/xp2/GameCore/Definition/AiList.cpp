#include "xp2/GameCore/Definition/AiList.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x21dd600
const char * AiList::GetListType() const {
    /* XP2 assembly
    0x21dd600: add    rdi,0x18
    0x21dd604: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    xp2::unimplemented(0x21dd600);
}

// XP2 pending 0x21dd610
const char * AiList::GetSystem() const {
    /* XP2 assembly
    0x21dd610: add    rdi,0x20
    0x21dd614: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    xp2::unimplemented(0x21dd610);
}

// XP2 pending 0x21e8850
void AiList::SetAgendaType(const char * agendaType) {
    /* XP2 assembly
    0x21e8850: push   r14
    0x21e8852: push   rbx
    0x21e8853: push   rax
    0x21e8854: mov    rbx,rdi
    0x21e8857: test   rsi,rsi
    0x21e885a: je     21e8886
    0x21e885c: mov    r14,rsp
    0x21e885f: mov    rdi,r14
    0x21e8862: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x21e8867: add    rbx,0x28
    0x21e886b: mov    rdi,rbx
    0x21e886e: mov    rsi,r14
    0x21e8871: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x21e8876: mov    rdi,rsp
    0x21e8879: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21e887e: add    rsp,0x8
    0x21e8882: pop    rbx
    0x21e8883: pop    r14
    0x21e8885: ret
    0x21e8886: add    rbx,0x28
    0x21e888a: mov    rdi,rbx
    0x21e888d: add    rsp,0x8
    0x21e8891: pop    rbx
    0x21e8892: pop    r14
    0x21e8894: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x21e8899: mov    rbx,rax
    0x21e889c: mov    rdi,rsp
    0x21e889f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21e88a4: mov    rdi,rbx
    0x21e88a7: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x21e8850);
}

// XP2 pending 0x21e88b0
void AiList::SetLeaderType(const char * leaderType) {
    /* XP2 assembly
    0x21e88b0: push   r14
    0x21e88b2: push   rbx
    0x21e88b3: push   rax
    0x21e88b4: mov    rbx,rdi
    0x21e88b7: test   rsi,rsi
    0x21e88ba: je     21e88e6
    0x21e88bc: mov    r14,rsp
    0x21e88bf: mov    rdi,r14
    0x21e88c2: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x21e88c7: add    rbx,0x38
    0x21e88cb: mov    rdi,rbx
    0x21e88ce: mov    rsi,r14
    0x21e88d1: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x21e88d6: mov    rdi,rsp
    0x21e88d9: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21e88de: add    rsp,0x8
    0x21e88e2: pop    rbx
    0x21e88e3: pop    r14
    0x21e88e5: ret
    0x21e88e6: add    rbx,0x38
    0x21e88ea: mov    rdi,rbx
    0x21e88ed: add    rsp,0x8
    0x21e88f1: pop    rbx
    0x21e88f2: pop    r14
    0x21e88f4: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x21e88f9: mov    rbx,rax
    0x21e88fc: mov    rdi,rsp
    0x21e88ff: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21e8904: mov    rdi,rbx
    0x21e8907: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x21e88b0);
}

// XP2 pending 0x21e8910
void AiList::SetListType(const char * listType) {
    /* XP2 assembly
    0x21e8910: add    rdi,0x18
    0x21e8914: test   rsi,rsi
    0x21e8917: je     21e891e
    0x21e8919: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21e891e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    xp2::unimplemented(0x21e8910);
}

// XP2 pending 0x21e8930
void AiList::SetMaxDifficulty(const char * maxDifficulty) {
    /* XP2 assembly
    0x21e8930: push   r14
    0x21e8932: push   rbx
    0x21e8933: push   rax
    0x21e8934: mov    rbx,rdi
    0x21e8937: test   rsi,rsi
    0x21e893a: je     21e8966
    0x21e893c: mov    r14,rsp
    0x21e893f: mov    rdi,r14
    0x21e8942: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x21e8947: add    rbx,0x48
    0x21e894b: mov    rdi,rbx
    0x21e894e: mov    rsi,r14
    0x21e8951: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x21e8956: mov    rdi,rsp
    0x21e8959: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21e895e: add    rsp,0x8
    0x21e8962: pop    rbx
    0x21e8963: pop    r14
    0x21e8965: ret
    0x21e8966: add    rbx,0x48
    0x21e896a: mov    rdi,rbx
    0x21e896d: add    rsp,0x8
    0x21e8971: pop    rbx
    0x21e8972: pop    r14
    0x21e8974: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x21e8979: mov    rbx,rax
    0x21e897c: mov    rdi,rsp
    0x21e897f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21e8984: mov    rdi,rbx
    0x21e8987: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x21e8930);
}

// XP2 pending 0x21e8990
void AiList::SetMinDifficulty(const char * minDifficulty) {
    /* XP2 assembly
    0x21e8990: push   r14
    0x21e8992: push   rbx
    0x21e8993: push   rax
    0x21e8994: mov    rbx,rdi
    0x21e8997: test   rsi,rsi
    0x21e899a: je     21e89c6
    0x21e899c: mov    r14,rsp
    0x21e899f: mov    rdi,r14
    0x21e89a2: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x21e89a7: add    rbx,0x58
    0x21e89ab: mov    rdi,rbx
    0x21e89ae: mov    rsi,r14
    0x21e89b1: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x21e89b6: mov    rdi,rsp
    0x21e89b9: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21e89be: add    rsp,0x8
    0x21e89c2: pop    rbx
    0x21e89c3: pop    r14
    0x21e89c5: ret
    0x21e89c6: add    rbx,0x58
    0x21e89ca: mov    rdi,rbx
    0x21e89cd: add    rsp,0x8
    0x21e89d1: pop    rbx
    0x21e89d2: pop    r14
    0x21e89d4: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x21e89d9: mov    rbx,rax
    0x21e89dc: mov    rdi,rsp
    0x21e89df: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21e89e4: mov    rdi,rbx
    0x21e89e7: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x21e8990);
}

// XP2 pending 0x21e89f0
void AiList::SetSystem(const char * system) {
    /* XP2 assembly
    0x21e89f0: add    rdi,0x20
    0x21e89f4: test   rsi,rsi
    0x21e89f7: je     21e89fe
    0x21e89f9: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21e89fe: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    xp2::unimplemented(0x21e89f0);
}

// XP2 pending 0x22214d0
AiList::AiList() {
    /* XP2 assembly
    0x22214d0: push   rbp
    0x22214d1: push   r15
    0x22214d3: push   r14
    0x22214d5: push   r13
    0x22214d7: push   r12
    0x22214d9: push   rbx
    0x22214da: push   rax
    0x22214db: mov    rbx,rdi
    0x22214de: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x22214e3: mov    rax,QWORD PTR [rip+0x18eabae]        # 3b0c098 <vtable for GameCore::Definition::AiList+0xe8af0>
    0x22214ea: add    rax,0x10
    0x22214ee: mov    QWORD PTR [rbx],rax
    0x22214f1: lea    r14,[rbx+0x18]
    0x22214f5: mov    rdi,r14
    0x22214f8: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x22214fd: lea    r15,[rbx+0x20]
    0x2221501: mov    rdi,r15
    0x2221504: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2221509: lea    r12,[rbx+0x28]
    0x222150d: mov    rdi,r12
    0x2221510: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x2221515: lea    rbp,[rbx+0x38]
    0x2221519: mov    rdi,rbp
    0x222151c: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x2221521: lea    r13,[rbx+0x48]
    0x2221525: mov    rdi,r13
    0x2221528: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x222152d: lea    rdi,[rbx+0x58]
    0x2221531: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x2221536: add    rsp,0x8
    0x222153a: pop    rbx
    0x222153b: pop    r12
    0x222153d: pop    r13
    0x222153f: pop    r14
    0x2221541: pop    r15
    0x2221543: pop    rbp
    0x2221544: ret
    0x2221545: mov    QWORD PTR [rsp],rax
    0x2221549: mov    rdi,r13
    0x222154c: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2221551: jmp    2221557
    0x2221553: mov    QWORD PTR [rsp],rax
    0x2221557: mov    rdi,rbp
    0x222155a: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x222155f: jmp    2221565
    0x2221561: mov    QWORD PTR [rsp],rax
    0x2221565: mov    rdi,r12
    0x2221568: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x222156d: jmp    2221573
    0x222156f: mov    QWORD PTR [rsp],rax
    0x2221573: mov    rdi,r15
    0x2221576: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x222157b: jmp    2221581
    0x222157d: mov    QWORD PTR [rsp],rax
    0x2221581: mov    rdi,r14
    0x2221584: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2221589: mov    rdi,rbx
    0x222158c: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x2221591: mov    rdi,QWORD PTR [rsp]
    0x2221595: call   1f76d40 <_Unwind_Resume@plt>
    0x222159a: mov    QWORD PTR [rsp],rax
    0x222159e: jmp    2221589
    */
    xp2::unimplemented(0x22214d0);
}

// XP2 pending 0x22215a0
void AiList::SetDatabaseRowId(int32_t rowId) {
    /* XP2 assembly
    0x22215a0: mov    DWORD PTR [rdi+0x10],esi
    0x22215a3: ret
    */
    xp2::unimplemented(0x22215a0);
}

// XP2 pending 0x2278440
// XP2 pending 0x22784a0
AiList::~AiList() {
    /* XP2 assembly
    0x2278440: push   rbx
    0x2278441: mov    rbx,rdi
    0x2278444: mov    rax,QWORD PTR [rip+0x1893c4d]        # 3b0c098 <vtable for GameCore::Definition::AiList+0xe8af0>
    0x227844b: add    rax,0x10
    0x227844f: mov    QWORD PTR [rbx],rax
    0x2278452: lea    rdi,[rbx+0x58]
    0x2278456: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227845b: lea    rdi,[rbx+0x48]
    0x227845f: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2278464: lea    rdi,[rbx+0x38]
    0x2278468: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227846d: lea    rdi,[rbx+0x28]
    0x2278471: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2278476: lea    rdi,[rbx+0x20]
    0x227847a: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227847f: lea    rdi,[rbx+0x18]
    0x2278483: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2278488: mov    rdi,rbx
    0x227848b: pop    rbx
    0x227848c: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x22784a0: push   rbx
    0x22784a1: mov    rbx,rdi
    0x22784a4: call   1e4cd50 <GameCore::Definition::AiList::~AiList()@plt>
    0x22784a9: mov    rdi,rbx
    0x22784ac: pop    rbx
    0x22784ad: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2278440);
}

// XP2 pending 0x2282ee0
int32_t AiList::GetDatabaseRowId() const {
    /* XP2 assembly
    0x2282ee0: mov    eax,DWORD PTR [rdi+0x10]
    0x2282ee3: ret
    */
    xp2::unimplemented(0x2282ee0);
}

// XP2 pending 0x2282f60
void AiList::SetMaxDifficultyReference(const GameCore::Definition::Difficulty * maxDifficultyReference) {
    /* XP2 assembly
    0x2282f60: mov    QWORD PTR [rdi+0x68],rsi
    0x2282f64: ret
    */
    xp2::unimplemented(0x2282f60);
}

// XP2 pending 0x2282f90
void AiList::SetMinDifficultyReference(const GameCore::Definition::Difficulty * minDifficultyReference) {
    /* XP2 assembly
    0x2282f90: mov    QWORD PTR [rdi+0x70],rsi
    0x2282f94: ret
    */
    xp2::unimplemented(0x2282f90);
}

// XP2 pending 0x22a8f60
void AiList::SetCollectionIndex(uint32_t index) {
    /* XP2 assembly
    0x22a8f60: mov    DWORD PTR [rdi+0x14],esi
    0x22a8f63: ret
    */
    xp2::unimplemented(0x22a8f60);
}

// XP2 pending 0x231aac0
void AiList::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231aac0: ret
    */
    xp2::unimplemented(0x231aac0);
}

} // namespace xp2::GameCore::Definition
