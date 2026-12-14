#include "xp2/GameCore/Definition/AgendaTrait.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x21e8410
void AgendaTrait::SetAgendaType(const char * agendaType) {
    /* XP2 assembly
    0x21e8410: add    rdi,0x18
    0x21e8414: test   rsi,rsi
    0x21e8417: je     21e841e
    0x21e8419: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21e841e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    xp2::unimplemented(0x21e8410);
}

// XP2 pending 0x21e8430
void AgendaTrait::SetTraitType(const char * traitType) {
    /* XP2 assembly
    0x21e8430: add    rdi,0x20
    0x21e8434: test   rsi,rsi
    0x21e8437: je     21e843e
    0x21e8439: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21e843e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    xp2::unimplemented(0x21e8430);
}

// XP2 pending 0x2221130
AgendaTrait::AgendaTrait() {
    /* XP2 assembly
    0x2221130: push   r15
    0x2221132: push   r14
    0x2221134: push   rbx
    0x2221135: mov    rbx,rdi
    0x2221138: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x222113d: mov    rax,QWORD PTR [rip+0x18e5c94]        # 3b06dd8 <vtable for GameCore::Definition::AgendaTrait+0xe38f0>
    0x2221144: add    rax,0x10
    0x2221148: mov    QWORD PTR [rbx],rax
    0x222114b: lea    r14,[rbx+0x18]
    0x222114f: mov    rdi,r14
    0x2221152: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2221157: lea    rdi,[rbx+0x20]
    0x222115b: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2221160: pop    rbx
    0x2221161: pop    r14
    0x2221163: pop    r15
    0x2221165: ret
    0x2221166: mov    r15,rax
    0x2221169: mov    rdi,r14
    0x222116c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2221171: jmp    2221176
    0x2221173: mov    r15,rax
    0x2221176: mov    rdi,rbx
    0x2221179: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x222117e: mov    rdi,r15
    0x2221181: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2221130);
}

// XP2 pending 0x2221190
void AgendaTrait::SetDatabaseRowId(int32_t rowId) {
    /* XP2 assembly
    0x2221190: mov    DWORD PTR [rdi+0x10],esi
    0x2221193: ret
    */
    xp2::unimplemented(0x2221190);
}

// XP2 pending 0x2278340
// XP2 pending 0x2278370
AgendaTrait::~AgendaTrait() {
    /* XP2 assembly
    0x2278340: push   rbx
    0x2278341: mov    rbx,rdi
    0x2278344: mov    rax,QWORD PTR [rip+0x188ea8d]        # 3b06dd8 <vtable for GameCore::Definition::AgendaTrait+0xe38f0>
    0x227834b: add    rax,0x10
    0x227834f: mov    QWORD PTR [rbx],rax
    0x2278352: lea    rdi,[rbx+0x20]
    0x2278356: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227835b: lea    rdi,[rbx+0x18]
    0x227835f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2278364: mov    rdi,rbx
    0x2278367: pop    rbx
    0x2278368: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x2278370: push   rbx
    0x2278371: mov    rbx,rdi
    0x2278374: call   1f137e0 <GameCore::Definition::AgendaTrait::~AgendaTrait()@plt>
    0x2278379: mov    rdi,rbx
    0x227837c: pop    rbx
    0x227837d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2278340);
}

// XP2 pending 0x22a8150
void AgendaTrait::SetCollectionIndex(uint32_t index) {
    /* XP2 assembly
    0x22a8150: mov    DWORD PTR [rdi+0x14],esi
    0x22a8153: ret
    */
    xp2::unimplemented(0x22a8150);
}

// XP2 pending 0x231aa40
void AgendaTrait::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231aa40: ret
    */
    xp2::unimplemented(0x231aa40);
}

} // namespace xp2::GameCore::Definition
