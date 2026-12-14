#include "GameCore/Definition/StartBiasRiver.hpp"

namespace GameCore::Definition {

// XP2 pending 0x2217e80
void StartBiasRiver::SetCivilizationType(const char * civilizationType) {
    /* XP2 assembly
    0x2217e80: push   r14
    0x2217e82: push   rbx
    0x2217e83: push   rax
    0x2217e84: mov    rbx,rsi
    0x2217e87: mov    r14,rdi
    0x2217e8a: lea    rdi,[r14+0x20]
    0x2217e8e: test   rbx,rbx
    0x2217e91: je     2217ea5
    0x2217e93: mov    rsi,rbx
    0x2217e96: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2217e9b: mov    rdi,rbx
    0x2217e9e: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2217ea3: jmp    2217eac
    0x2217ea5: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x2217eaa: xor    eax,eax
    0x2217eac: mov    DWORD PTR [r14+0x18],eax
    0x2217eb0: add    rsp,0x8
    0x2217eb4: pop    rbx
    0x2217eb5: pop    r14
    0x2217eb7: ret
    */
    xp2::unimplemented(0x2217e80);
}

// Linux XP2 RVA 0x226ea10
StartBiasRiver::StartBiasRiver() = default;

// XP2 pending 0x226ea50
void StartBiasRiver::SetDatabaseRowId(int32_t rowId) {
    /* XP2 assembly
    0x226ea50: mov    DWORD PTR [rdi+0x10],esi
    0x226ea53: ret
    */
    xp2::unimplemented(0x226ea50);
}

// XP2 pending 0x226ea60
void StartBiasRiver::SetTier(int32_t tier) {
    /* XP2 assembly
    0x226ea60: mov    DWORD PTR [rdi+0x1c],esi
    0x226ea63: ret
    */
    xp2::unimplemented(0x226ea60);
}

// Linux XP2 RVA 0x22804f0
// Linux XP2 RVA 0x2280520
StartBiasRiver::~StartBiasRiver() = default;

// XP2 pending 0x228a920
int32_t StartBiasRiver::GetDatabaseRowId() const {
    /* XP2 assembly
    0x228a920: mov    eax,DWORD PTR [rdi+0x10]
    0x228a923: ret
    */
    xp2::unimplemented(0x228a920);
}

// XP2 pending 0x2305ac0
void StartBiasRiver::SetCollectionIndex(uint32_t index) {
    /* XP2 assembly
    0x2305ac0: mov    DWORD PTR [rdi+0x14],esi
    0x2305ac3: ret
    */
    xp2::unimplemented(0x2305ac0);
}

// XP2 pending 0x2305ff0
uint32_t StartBiasRiver::GetTypeHash() const {
    /* XP2 assembly
    0x2305ff0: mov    eax,DWORD PTR [rdi+0x18]
    0x2305ff3: ret
    */
    xp2::unimplemented(0x2305ff0);
}

// XP2 pending 0x231e4b0
void StartBiasRiver::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231e4b0: push   r14
    0x231e4b2: push   rbx
    0x231e4b3: push   rax
    0x231e4b4: mov    r14,rsi
    0x231e4b7: mov    rbx,rdi
    0x231e4ba: call   1e33f20 <GameCore::Definition::StartBiasRiver::GetTypeName() const@plt>
    0x231e4bf: mov    rdi,rbx
    0x231e4c2: mov    rsi,r14
    0x231e4c5: mov    rdx,rax
    0x231e4c8: add    rsp,0x8
    0x231e4cc: pop    rbx
    0x231e4cd: pop    r14
    0x231e4cf: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    xp2::unimplemented(0x231e4b0);
}

// XP2 pending 0x231e4e0
const char * StartBiasRiver::GetTypeName() const {
    /* XP2 assembly
    0x231e4e0: add    rdi,0x20
    0x231e4e4: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    xp2::unimplemented(0x231e4e0);
}

// XP2 pending 0x2321050
void StartBiasRiver::SetCivilizationReference(const GameCore::Definition::Civilization * civilizationReference) {
    /* XP2 assembly
    0x2321050: mov    QWORD PTR [rdi+0x28],rsi
    0x2321054: ret
    */
    xp2::unimplemented(0x2321050);
}

} // namespace GameCore::Definition
