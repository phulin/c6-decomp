#include "xp2/GameCore/Definition/GameSpeed_Duration.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x21f9d20
void GameSpeed_Duration::SetGameSpeedScalingType(const char * gameSpeedScalingType) {
    /* XP2 assembly
    0x21f9d20: add    rdi,0x20
    0x21f9d24: test   rsi,rsi
    0x21f9d27: je     21f9d2e
    0x21f9d29: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21f9d2e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    xp2::unimplemented(0x21f9d20);
}

// XP2 pending 0x22353e0
GameSpeed_Duration::GameSpeed_Duration() {
    /* XP2 assembly
    0x22353e0: push   r14
    0x22353e2: push   rbx
    0x22353e3: push   rax
    0x22353e4: mov    rbx,rdi
    0x22353e7: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x22353ec: mov    rax,QWORD PTR [rip+0x18e7f6d]        # 3b1d360 <vtable for GameCore::Definition::GameSpeed_Duration+0xf82f8>
    0x22353f3: add    rax,0x10
    0x22353f7: mov    QWORD PTR [rbx],rax
    0x22353fa: lea    rdi,[rbx+0x20]
    0x22353fe: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2235403: add    rsp,0x8
    0x2235407: pop    rbx
    0x2235408: pop    r14
    0x223540a: ret
    0x223540b: mov    r14,rax
    0x223540e: mov    rdi,rbx
    0x2235411: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x2235416: mov    rdi,r14
    0x2235419: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x22353e0);
}

// XP2 pending 0x2235420
void GameSpeed_Duration::SetDatabaseRowId(int32_t rowId) {
    /* XP2 assembly
    0x2235420: mov    DWORD PTR [rdi+0x10],esi
    0x2235423: ret
    */
    xp2::unimplemented(0x2235420);
}

// XP2 pending 0x2235430
void GameSpeed_Duration::SetNumberOfTurnsOnStandard(int32_t numberOfTurnsOnStandard) {
    /* XP2 assembly
    0x2235430: mov    DWORD PTR [rdi+0x18],esi
    0x2235433: ret
    */
    xp2::unimplemented(0x2235430);
}

// XP2 pending 0x2235440
void GameSpeed_Duration::SetNumberOfTurnsScaled(int32_t numberOfTurnsScaled) {
    /* XP2 assembly
    0x2235440: mov    DWORD PTR [rdi+0x1c],esi
    0x2235443: ret
    */
    xp2::unimplemented(0x2235440);
}

// XP2 pending 0x227c1d0
// XP2 pending 0x227c200
GameSpeed_Duration::~GameSpeed_Duration() {
    /* XP2 assembly
    0x227c1d0: push   rbx
    0x227c1d1: mov    rbx,rdi
    0x227c1d4: mov    rax,QWORD PTR [rip+0x18a1185]        # 3b1d360 <vtable for GameCore::Definition::GameSpeed_Duration+0xf82f8>
    0x227c1db: add    rax,0x10
    0x227c1df: mov    QWORD PTR [rbx],rax
    0x227c1e2: lea    rdi,[rbx+0x20]
    0x227c1e6: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227c1eb: mov    rdi,rbx
    0x227c1ee: pop    rbx
    0x227c1ef: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x227c200: push   rbx
    0x227c201: mov    rbx,rdi
    0x227c204: call   1e13160 <GameCore::Definition::GameSpeed_Duration::~GameSpeed_Duration()@plt>
    0x227c209: mov    rdi,rbx
    0x227c20c: pop    rbx
    0x227c20d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x227c1d0);
}

// XP2 pending 0x2294240
int32_t GameSpeed_Duration::GetDatabaseRowId() const {
    /* XP2 assembly
    0x2294240: mov    eax,DWORD PTR [rdi+0x10]
    0x2294243: ret
    */
    xp2::unimplemented(0x2294240);
}

// XP2 pending 0x22ce5c0
void GameSpeed_Duration::SetCollectionIndex(uint32_t index) {
    /* XP2 assembly
    0x22ce5c0: mov    DWORD PTR [rdi+0x14],esi
    0x22ce5c3: ret
    */
    xp2::unimplemented(0x22ce5c0);
}

// XP2 pending 0x231c140
void GameSpeed_Duration::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231c140: ret
    */
    xp2::unimplemented(0x231c140);
}

} // namespace xp2::GameCore::Definition
