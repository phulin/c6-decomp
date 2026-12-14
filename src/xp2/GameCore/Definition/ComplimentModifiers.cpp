#include "xp2/GameCore/Definition/ComplimentModifiers.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x21f0a90
void ComplimentModifiers::SetCommemorationType(const char * commemorationType) {
    /* XP2 assembly
    0x21f0a90: add    rdi,0x18
    0x21f0a94: test   rsi,rsi
    0x21f0a97: je     21f0a9e
    0x21f0a99: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21f0a9e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    xp2::unimplemented(0x21f0a90);
}

// XP2 pending 0x21f0ab0
void ComplimentModifiers::SetModifierId(const char * modifierId) {
    /* XP2 assembly
    0x21f0ab0: add    rdi,0x20
    0x21f0ab4: test   rsi,rsi
    0x21f0ab7: je     21f0abe
    0x21f0ab9: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21f0abe: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    xp2::unimplemented(0x21f0ab0);
}

// XP2 pending 0x222af10
ComplimentModifiers::ComplimentModifiers() {
    /* XP2 assembly
    0x222af10: push   r15
    0x222af12: push   r14
    0x222af14: push   rbx
    0x222af15: mov    rbx,rdi
    0x222af18: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x222af1d: mov    rax,QWORD PTR [rip+0x18db38c]        # 3b062b0 <vtable for GameCore::Definition::ComplimentModifiers+0xe2008>
    0x222af24: add    rax,0x10
    0x222af28: mov    QWORD PTR [rbx],rax
    0x222af2b: lea    r14,[rbx+0x18]
    0x222af2f: mov    rdi,r14
    0x222af32: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x222af37: lea    rdi,[rbx+0x20]
    0x222af3b: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x222af40: pop    rbx
    0x222af41: pop    r14
    0x222af43: pop    r15
    0x222af45: ret
    0x222af46: mov    r15,rax
    0x222af49: mov    rdi,r14
    0x222af4c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x222af51: jmp    222af56
    0x222af53: mov    r15,rax
    0x222af56: mov    rdi,rbx
    0x222af59: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x222af5e: mov    rdi,r15
    0x222af61: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x222af10);
}

// XP2 pending 0x222af70
void ComplimentModifiers::SetDatabaseRowId(int32_t rowId) {
    /* XP2 assembly
    0x222af70: mov    DWORD PTR [rdi+0x10],esi
    0x222af73: ret
    */
    xp2::unimplemented(0x222af70);
}

// XP2 pending 0x227a320
// XP2 pending 0x227a350
ComplimentModifiers::~ComplimentModifiers() {
    /* XP2 assembly
    0x227a320: push   rbx
    0x227a321: mov    rbx,rdi
    0x227a324: mov    rax,QWORD PTR [rip+0x188bf85]        # 3b062b0 <vtable for GameCore::Definition::ComplimentModifiers+0xe2008>
    0x227a32b: add    rax,0x10
    0x227a32f: mov    QWORD PTR [rbx],rax
    0x227a332: lea    rdi,[rbx+0x20]
    0x227a336: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227a33b: lea    rdi,[rbx+0x18]
    0x227a33f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227a344: mov    rdi,rbx
    0x227a347: pop    rbx
    0x227a348: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x227a350: push   rbx
    0x227a351: mov    rbx,rdi
    0x227a354: call   1e94330 <GameCore::Definition::ComplimentModifiers::~ComplimentModifiers()@plt>
    0x227a359: mov    rdi,rbx
    0x227a35c: pop    rbx
    0x227a35d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x227a320);
}

// XP2 pending 0x228b7a0
int32_t ComplimentModifiers::GetDatabaseRowId() const {
    /* XP2 assembly
    0x228b7a0: mov    eax,DWORD PTR [rdi+0x10]
    0x228b7a3: ret
    */
    xp2::unimplemented(0x228b7a0);
}

// XP2 pending 0x22ba170
void ComplimentModifiers::SetCollectionIndex(uint32_t index) {
    /* XP2 assembly
    0x22ba170: mov    DWORD PTR [rdi+0x14],esi
    0x22ba173: ret
    */
    xp2::unimplemented(0x22ba170);
}

// XP2 pending 0x231b530
void ComplimentModifiers::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231b530: ret
    */
    xp2::unimplemented(0x231b530);
}

} // namespace xp2::GameCore::Definition
