#include "xp2/GameCore/Definition/Strategy_YieldPriority.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x21dd570
const GameCore::Definition::Yield * Strategy_YieldPriority::GetYieldReference() const {
    /* XP2 assembly
    0x21dd570: mov    rax,QWORD PTR [rdi+0x58]
    0x21dd574: ret
    */
    xp2::unimplemented(0x21dd570);
}

// XP2 pending 0x21dd580
int32_t Strategy_YieldPriority::GetPercentageDelta() const {
    /* XP2 assembly
    0x21dd580: mov    eax,DWORD PTR [rdi+0x18]
    0x21dd583: ret
    */
    xp2::unimplemented(0x21dd580);
}

// XP2 pending 0x21dd590
const GameCore::Definition::PseudoYield * Strategy_YieldPriority::GetPseudoYieldReference() const {
    /* XP2 assembly
    0x21dd590: mov    rax,QWORD PTR [rdi+0x50]
    0x21dd594: ret
    */
    xp2::unimplemented(0x21dd590);
}

// XP2 pending 0x2219160
void Strategy_YieldPriority::SetPseudoYieldType(const char * pseudoYieldType) {
    /* XP2 assembly
    0x2219160: push   r14
    0x2219162: push   rbx
    0x2219163: push   rax
    0x2219164: mov    rbx,rdi
    0x2219167: test   rsi,rsi
    0x221916a: je     2219196
    0x221916c: mov    r14,rsp
    0x221916f: mov    rdi,r14
    0x2219172: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2219177: add    rbx,0x20
    0x221917b: mov    rdi,rbx
    0x221917e: mov    rsi,r14
    0x2219181: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x2219186: mov    rdi,rsp
    0x2219189: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x221918e: add    rsp,0x8
    0x2219192: pop    rbx
    0x2219193: pop    r14
    0x2219195: ret
    0x2219196: add    rbx,0x20
    0x221919a: mov    rdi,rbx
    0x221919d: add    rsp,0x8
    0x22191a1: pop    rbx
    0x22191a2: pop    r14
    0x22191a4: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x22191a9: mov    rbx,rax
    0x22191ac: mov    rdi,rsp
    0x22191af: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22191b4: mov    rdi,rbx
    0x22191b7: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2219160);
}

// XP2 pending 0x22191c0
void Strategy_YieldPriority::SetStrategyType(const char * strategyType) {
    /* XP2 assembly
    0x22191c0: push   r14
    0x22191c2: push   rbx
    0x22191c3: push   rax
    0x22191c4: mov    rbx,rdi
    0x22191c7: test   rsi,rsi
    0x22191ca: je     22191f6
    0x22191cc: mov    r14,rsp
    0x22191cf: mov    rdi,r14
    0x22191d2: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x22191d7: add    rbx,0x30
    0x22191db: mov    rdi,rbx
    0x22191de: mov    rsi,r14
    0x22191e1: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x22191e6: mov    rdi,rsp
    0x22191e9: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22191ee: add    rsp,0x8
    0x22191f2: pop    rbx
    0x22191f3: pop    r14
    0x22191f5: ret
    0x22191f6: add    rbx,0x30
    0x22191fa: mov    rdi,rbx
    0x22191fd: add    rsp,0x8
    0x2219201: pop    rbx
    0x2219202: pop    r14
    0x2219204: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x2219209: mov    rbx,rax
    0x221920c: mov    rdi,rsp
    0x221920f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2219214: mov    rdi,rbx
    0x2219217: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x22191c0);
}

// XP2 pending 0x2219220
void Strategy_YieldPriority::SetYieldType(const char * yieldType) {
    /* XP2 assembly
    0x2219220: push   r14
    0x2219222: push   rbx
    0x2219223: push   rax
    0x2219224: mov    rbx,rdi
    0x2219227: test   rsi,rsi
    0x221922a: je     2219256
    0x221922c: mov    r14,rsp
    0x221922f: mov    rdi,r14
    0x2219232: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2219237: add    rbx,0x40
    0x221923b: mov    rdi,rbx
    0x221923e: mov    rsi,r14
    0x2219241: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x2219246: mov    rdi,rsp
    0x2219249: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x221924e: add    rsp,0x8
    0x2219252: pop    rbx
    0x2219253: pop    r14
    0x2219255: ret
    0x2219256: add    rbx,0x40
    0x221925a: mov    rdi,rbx
    0x221925d: add    rsp,0x8
    0x2219261: pop    rbx
    0x2219262: pop    r14
    0x2219264: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x2219269: mov    rbx,rax
    0x221926c: mov    rdi,rsp
    0x221926f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2219274: mov    rdi,rbx
    0x2219277: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2219220);
}

// XP2 pending 0x22706d0
Strategy_YieldPriority::Strategy_YieldPriority() {
    /* XP2 assembly
    0x22706d0: push   r15
    0x22706d2: push   r14
    0x22706d4: push   r12
    0x22706d6: push   rbx
    0x22706d7: push   rax
    0x22706d8: mov    rbx,rdi
    0x22706db: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x22706e0: mov    rax,QWORD PTR [rip+0x18af121]        # 3b1f808 <vtable for GameCore::Definition::Strategy_YieldPriority+0xf7e20>
    0x22706e7: add    rax,0x10
    0x22706eb: mov    QWORD PTR [rbx],rax
    0x22706ee: lea    r14,[rbx+0x20]
    0x22706f2: mov    rdi,r14
    0x22706f5: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x22706fa: lea    r12,[rbx+0x30]
    0x22706fe: mov    rdi,r12
    0x2270701: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x2270706: lea    rdi,[rbx+0x40]
    0x227070a: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x227070f: add    rsp,0x8
    0x2270713: pop    rbx
    0x2270714: pop    r12
    0x2270716: pop    r14
    0x2270718: pop    r15
    0x227071a: ret
    0x227071b: mov    r15,rax
    0x227071e: mov    rdi,r12
    0x2270721: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2270726: jmp    227072b
    0x2270728: mov    r15,rax
    0x227072b: mov    rdi,r14
    0x227072e: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2270733: jmp    2270738
    0x2270735: mov    r15,rax
    0x2270738: mov    rdi,rbx
    0x227073b: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x2270740: mov    rdi,r15
    0x2270743: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x22706d0);
}

// XP2 pending 0x2270750
void Strategy_YieldPriority::SetDatabaseRowId(int32_t rowId) {
    /* XP2 assembly
    0x2270750: mov    DWORD PTR [rdi+0x10],esi
    0x2270753: ret
    */
    xp2::unimplemented(0x2270750);
}

// XP2 pending 0x2270760
void Strategy_YieldPriority::SetPercentageDelta(int32_t percentageDelta) {
    /* XP2 assembly
    0x2270760: mov    DWORD PTR [rdi+0x18],esi
    0x2270763: ret
    */
    xp2::unimplemented(0x2270760);
}

// XP2 pending 0x22809b0
// XP2 pending 0x22809f0
Strategy_YieldPriority::~Strategy_YieldPriority() {
    /* XP2 assembly
    0x22809b0: push   rbx
    0x22809b1: mov    rbx,rdi
    0x22809b4: mov    rax,QWORD PTR [rip+0x189ee4d]        # 3b1f808 <vtable for GameCore::Definition::Strategy_YieldPriority+0xf7e20>
    0x22809bb: add    rax,0x10
    0x22809bf: mov    QWORD PTR [rbx],rax
    0x22809c2: lea    rdi,[rbx+0x40]
    0x22809c6: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x22809cb: lea    rdi,[rbx+0x30]
    0x22809cf: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x22809d4: lea    rdi,[rbx+0x20]
    0x22809d8: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x22809dd: mov    rdi,rbx
    0x22809e0: pop    rbx
    0x22809e1: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x22809f0: push   rbx
    0x22809f1: mov    rbx,rdi
    0x22809f4: call   1e31a80 <GameCore::Definition::Strategy_YieldPriority::~Strategy_YieldPriority()@plt>
    0x22809f9: mov    rdi,rbx
    0x22809fc: pop    rbx
    0x22809fd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x22809b0);
}

// XP2 pending 0x2309040
void Strategy_YieldPriority::SetCollectionIndex(uint32_t index) {
    /* XP2 assembly
    0x2309040: mov    DWORD PTR [rdi+0x14],esi
    0x2309043: ret
    */
    xp2::unimplemented(0x2309040);
}

// XP2 pending 0x231e7a0
void Strategy_YieldPriority::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231e7a0: ret
    */
    xp2::unimplemented(0x231e7a0);
}

// XP2 pending 0x2321b60
int32_t Strategy_YieldPriority::GetDatabaseRowId() const {
    /* XP2 assembly
    0x2321b60: mov    eax,DWORD PTR [rdi+0x10]
    0x2321b63: ret
    */
    xp2::unimplemented(0x2321b60);
}

// XP2 pending 0x2321e90
void Strategy_YieldPriority::SetPseudoYieldReference(const GameCore::Definition::PseudoYield * pseudoYieldReference) {
    /* XP2 assembly
    0x2321e90: mov    QWORD PTR [rdi+0x50],rsi
    0x2321e94: ret
    */
    xp2::unimplemented(0x2321e90);
}

// XP2 pending 0x2321ec0
void Strategy_YieldPriority::SetYieldReference(const GameCore::Definition::Yield * yieldReference) {
    /* XP2 assembly
    0x2321ec0: mov    QWORD PTR [rdi+0x58],rsi
    0x2321ec4: ret
    */
    xp2::unimplemented(0x2321ec0);
}

} // namespace xp2::GameCore::Definition
