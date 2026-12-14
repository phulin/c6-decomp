#include "xp2/GameCore/Definition/CommemorationModifiers.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x21f0490
void CommemorationModifiers::SetCommemorationType(const char * commemorationType) {
    /* XP2 assembly
    0x21f0490: add    rdi,0x18
    0x21f0494: test   rsi,rsi
    0x21f0497: je     21f049e
    0x21f0499: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21f049e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    xp2::unimplemented(0x21f0490);
}

// XP2 pending 0x21f04b0
void CommemorationModifiers::SetModifierId(const char * modifierId) {
    /* XP2 assembly
    0x21f04b0: add    rdi,0x20
    0x21f04b4: test   rsi,rsi
    0x21f04b7: je     21f04be
    0x21f04b9: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21f04be: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    xp2::unimplemented(0x21f04b0);
}

// XP2 pending 0x222a920
CommemorationModifiers::CommemorationModifiers() {
    /* XP2 assembly
    0x222a920: push   r15
    0x222a922: push   r14
    0x222a924: push   rbx
    0x222a925: mov    rbx,rdi
    0x222a928: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x222a92d: mov    rax,QWORD PTR [rip+0x18ef5b4]        # 3b19ee8 <vtable for GameCore::Definition::CommemorationModifiers+0xf5cc0>
    0x222a934: add    rax,0x10
    0x222a938: mov    QWORD PTR [rbx],rax
    0x222a93b: lea    r14,[rbx+0x18]
    0x222a93f: mov    rdi,r14
    0x222a942: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x222a947: lea    rdi,[rbx+0x20]
    0x222a94b: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x222a950: pop    rbx
    0x222a951: pop    r14
    0x222a953: pop    r15
    0x222a955: ret
    0x222a956: mov    r15,rax
    0x222a959: mov    rdi,r14
    0x222a95c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x222a961: jmp    222a966
    0x222a963: mov    r15,rax
    0x222a966: mov    rdi,rbx
    0x222a969: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x222a96e: mov    rdi,r15
    0x222a971: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x222a920);
}

// XP2 pending 0x222a980
void CommemorationModifiers::SetDatabaseRowId(int32_t rowId) {
    /* XP2 assembly
    0x222a980: mov    DWORD PTR [rdi+0x10],esi
    0x222a983: ret
    */
    xp2::unimplemented(0x222a980);
}

// XP2 pending 0x227a1b0
// XP2 pending 0x227a1e0
CommemorationModifiers::~CommemorationModifiers() {
    /* XP2 assembly
    0x227a1b0: push   rbx
    0x227a1b1: mov    rbx,rdi
    0x227a1b4: mov    rax,QWORD PTR [rip+0x189fd2d]        # 3b19ee8 <vtable for GameCore::Definition::CommemorationModifiers+0xf5cc0>
    0x227a1bb: add    rax,0x10
    0x227a1bf: mov    QWORD PTR [rbx],rax
    0x227a1c2: lea    rdi,[rbx+0x20]
    0x227a1c6: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227a1cb: lea    rdi,[rbx+0x18]
    0x227a1cf: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227a1d4: mov    rdi,rbx
    0x227a1d7: pop    rbx
    0x227a1d8: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x227a1e0: push   rbx
    0x227a1e1: mov    rbx,rdi
    0x227a1e4: call   1f05920 <GameCore::Definition::CommemorationModifiers::~CommemorationModifiers()@plt>
    0x227a1e9: mov    rdi,rbx
    0x227a1ec: pop    rbx
    0x227a1ed: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x227a1b0);
}

// XP2 pending 0x228b420
int32_t CommemorationModifiers::GetDatabaseRowId() const {
    /* XP2 assembly
    0x228b420: mov    eax,DWORD PTR [rdi+0x10]
    0x228b423: ret
    */
    xp2::unimplemented(0x228b420);
}

// XP2 pending 0x22b9650
void CommemorationModifiers::SetCollectionIndex(uint32_t index) {
    /* XP2 assembly
    0x22b9650: mov    DWORD PTR [rdi+0x14],esi
    0x22b9653: ret
    */
    xp2::unimplemented(0x22b9650);
}

// XP2 pending 0x231b4c0
void CommemorationModifiers::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231b4c0: ret
    */
    xp2::unimplemented(0x231b4c0);
}

} // namespace xp2::GameCore::Definition
