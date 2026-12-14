#include "GameCore/Definition/game_speed_turn.hpp"

namespace GameCore::Definition {

// XP2 pending 0x21f9fd0
void GameSpeed_Turn::SetGameSpeedType(const char * gameSpeedType) {
    /* XP2 assembly
    0x21f9fd0: add    rdi,0x20
    0x21f9fd4: test   rsi,rsi
    0x21f9fd7: je     21f9fde
    0x21f9fd9: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21f9fde: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    ::xp2::unimplemented(0x21f9fd0);
}

// XP2 pending 0x2235630
void GameSpeed_Turn::Construct() {
    /* XP2 assembly
    0x2235630: push   r14
    0x2235632: push   rbx
    0x2235633: push   rax
    0x2235634: mov    rbx,rdi
    0x2235637: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x223563c: mov    rax,QWORD PTR [rip+0x18d2a95]        # 3b080d8 <vtable for GameCore::Definition::GameSpeed_Turn+0xe2ff0>
    0x2235643: add    rax,0x10
    0x2235647: mov    QWORD PTR [rbx],rax
    0x223564a: lea    rdi,[rbx+0x20]
    0x223564e: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2235653: add    rsp,0x8
    0x2235657: pop    rbx
    0x2235658: pop    r14
    0x223565a: ret
    0x223565b: mov    r14,rax
    0x223565e: mov    rdi,rbx
    0x2235661: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x2235666: mov    rdi,r14
    0x2235669: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2235630);
}

// XP2 pending 0x2235670
void GameSpeed_Turn::SetDatabaseRowId(int32_t rowId) {
    /* XP2 assembly
    0x2235670: mov    DWORD PTR [rdi+0x10],esi
    0x2235673: ret
    */
    ::xp2::unimplemented(0x2235670);
}

// XP2 pending 0x2235680
void GameSpeed_Turn::SetMonthIncrement(int32_t monthIncrement) {
    /* XP2 assembly
    0x2235680: mov    DWORD PTR [rdi+0x18],esi
    0x2235683: ret
    */
    ::xp2::unimplemented(0x2235680);
}

// XP2 pending 0x2235690
void GameSpeed_Turn::SetTurnsPerIncrement(int32_t turnsPerIncrement) {
    /* XP2 assembly
    0x2235690: mov    DWORD PTR [rdi+0x1c],esi
    0x2235693: ret
    */
    ::xp2::unimplemented(0x2235690);
}

// XP2 pending 0x227c2c0
// XP2 pending 0x227c2f0
void GameSpeed_Turn::Destruct() {
    /* XP2 assembly
    0x227c2c0: push   rbx
    0x227c2c1: mov    rbx,rdi
    0x227c2c4: mov    rax,QWORD PTR [rip+0x188be0d]        # 3b080d8 <vtable for GameCore::Definition::GameSpeed_Turn+0xe2ff0>
    0x227c2cb: add    rax,0x10
    0x227c2cf: mov    QWORD PTR [rbx],rax
    0x227c2d2: lea    rdi,[rbx+0x20]
    0x227c2d6: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227c2db: mov    rdi,rbx
    0x227c2de: pop    rbx
    0x227c2df: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x227c2f0: push   rbx
    0x227c2f1: mov    rbx,rdi
    0x227c2f4: call   1ee71d0 <GameCore::Definition::GameSpeed_Turn::~GameSpeed_Turn()@plt>
    0x227c2f9: mov    rdi,rbx
    0x227c2fc: pop    rbx
    0x227c2fd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x227c2c0);
}

// XP2 pending 0x2293ea0
int32_t GameSpeed_Turn::GetDatabaseRowId() const {
    /* XP2 assembly
    0x2293ea0: mov    eax,DWORD PTR [rdi+0x10]
    0x2293ea3: ret
    */
    ::xp2::unimplemented(0x2293ea0);
}

// XP2 pending 0x22945b0
void GameSpeed_Turn::SetGameSpeedReference(const GameCore::Definition::GameSpeed * gameSpeedReference) {
    /* XP2 assembly
    0x22945b0: mov    QWORD PTR [rdi+0x28],rsi
    0x22945b4: ret
    */
    ::xp2::unimplemented(0x22945b0);
}

// XP2 pending 0x22cf0f0
void GameSpeed_Turn::SetCollectionIndex(uint32_t index) {
    /* XP2 assembly
    0x22cf0f0: mov    DWORD PTR [rdi+0x14],esi
    0x22cf0f3: ret
    */
    ::xp2::unimplemented(0x22cf0f0);
}

// XP2 pending 0x231c190
void GameSpeed_Turn::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231c190: ret
    */
    ::xp2::unimplemented(0x231c190);
}

} // namespace GameCore::Definition
