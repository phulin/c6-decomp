#include "xp2/GameCore/Definition/AgendaPreferredLeader.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x21e81e0
void AgendaPreferredLeader::SetAgendaType(const char * agendaType) {
    /* XP2 assembly
    0x21e81e0: add    rdi,0x20
    0x21e81e4: test   rsi,rsi
    0x21e81e7: je     21e81ee
    0x21e81e9: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21e81ee: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    xp2::unimplemented(0x21e81e0);
}

// XP2 pending 0x21e8200
void AgendaPreferredLeader::SetLeaderType(const char * leaderType) {
    /* XP2 assembly
    0x21e8200: add    rdi,0x28
    0x21e8204: test   rsi,rsi
    0x21e8207: je     21e820e
    0x21e8209: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21e820e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    xp2::unimplemented(0x21e8200);
}

// XP2 pending 0x2220d20
AgendaPreferredLeader::AgendaPreferredLeader() {
    /* XP2 assembly
    0x2220d20: push   r15
    0x2220d22: push   r14
    0x2220d24: push   rbx
    0x2220d25: mov    rbx,rdi
    0x2220d28: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x2220d2d: mov    rax,QWORD PTR [rip+0x18f51fc]        # 3b15f30 <vtable for GameCore::Definition::AgendaPreferredLeader+0xf2ac8>
    0x2220d34: add    rax,0x10
    0x2220d38: mov    QWORD PTR [rbx],rax
    0x2220d3b: lea    r14,[rbx+0x20]
    0x2220d3f: mov    rdi,r14
    0x2220d42: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2220d47: lea    rdi,[rbx+0x28]
    0x2220d4b: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2220d50: pop    rbx
    0x2220d51: pop    r14
    0x2220d53: pop    r15
    0x2220d55: ret
    0x2220d56: mov    r15,rax
    0x2220d59: mov    rdi,r14
    0x2220d5c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2220d61: jmp    2220d66
    0x2220d63: mov    r15,rax
    0x2220d66: mov    rdi,rbx
    0x2220d69: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x2220d6e: mov    rdi,r15
    0x2220d71: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2220d20);
}

// XP2 pending 0x2220d80
void AgendaPreferredLeader::SetDatabaseRowId(int32_t rowId) {
    /* XP2 assembly
    0x2220d80: mov    DWORD PTR [rdi+0x10],esi
    0x2220d83: ret
    */
    xp2::unimplemented(0x2220d80);
}

// XP2 pending 0x2220d90
void AgendaPreferredLeader::SetPercentageChance(int32_t percentageChance) {
    /* XP2 assembly
    0x2220d90: mov    DWORD PTR [rdi+0x18],esi
    0x2220d93: ret
    */
    xp2::unimplemented(0x2220d90);
}

// XP2 pending 0x22782a0
// XP2 pending 0x22782d0
AgendaPreferredLeader::~AgendaPreferredLeader() {
    /* XP2 assembly
    0x22782a0: push   rbx
    0x22782a1: mov    rbx,rdi
    0x22782a4: mov    rax,QWORD PTR [rip+0x189dc85]        # 3b15f30 <vtable for GameCore::Definition::AgendaPreferredLeader+0xf2ac8>
    0x22782ab: add    rax,0x10
    0x22782af: mov    QWORD PTR [rbx],rax
    0x22782b2: lea    rdi,[rbx+0x28]
    0x22782b6: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22782bb: lea    rdi,[rbx+0x20]
    0x22782bf: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22782c4: mov    rdi,rbx
    0x22782c7: pop    rbx
    0x22782c8: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x22782d0: push   rbx
    0x22782d1: mov    rbx,rdi
    0x22782d4: call   1e714b0 <GameCore::Definition::AgendaPreferredLeader::~AgendaPreferredLeader()@plt>
    0x22782d9: mov    rdi,rbx
    0x22782dc: pop    rbx
    0x22782dd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x22782a0);
}

// XP2 pending 0x2282d10
int32_t AgendaPreferredLeader::GetDatabaseRowId() const {
    /* XP2 assembly
    0x2282d10: mov    eax,DWORD PTR [rdi+0x10]
    0x2282d13: ret
    */
    xp2::unimplemented(0x2282d10);
}

// XP2 pending 0x2282d90
void AgendaPreferredLeader::SetLeaderReference(const GameCore::Definition::Leader * leaderReference) {
    /* XP2 assembly
    0x2282d90: mov    QWORD PTR [rdi+0x30],rsi
    0x2282d94: ret
    */
    xp2::unimplemented(0x2282d90);
}

// XP2 pending 0x2282dc0
void AgendaPreferredLeader::SetRandomAgendaReference(const GameCore::Definition::RandomAgenda * randomAgendaReference) {
    /* XP2 assembly
    0x2282dc0: mov    QWORD PTR [rdi+0x38],rsi
    0x2282dc4: ret
    */
    xp2::unimplemented(0x2282dc0);
}

// XP2 pending 0x22a7620
void AgendaPreferredLeader::SetCollectionIndex(uint32_t index) {
    /* XP2 assembly
    0x22a7620: mov    DWORD PTR [rdi+0x14],esi
    0x22a7623: ret
    */
    xp2::unimplemented(0x22a7620);
}

// XP2 pending 0x231a9d0
void AgendaPreferredLeader::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231a9d0: ret
    */
    xp2::unimplemented(0x231a9d0);
}

} // namespace xp2::GameCore::Definition
