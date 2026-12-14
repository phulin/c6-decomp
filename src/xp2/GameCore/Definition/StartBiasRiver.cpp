#include "xp2/GameCore/Definition/StartBiasRiver.hpp"

namespace xp2::GameCore::Definition {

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

// XP2 pending 0x226ea10
StartBiasRiver::StartBiasRiver() {
    /* XP2 assembly
    0x226ea10: push   r14
    0x226ea12: push   rbx
    0x226ea13: push   rax
    0x226ea14: mov    rbx,rdi
    0x226ea17: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x226ea1c: mov    rax,QWORD PTR [rip+0x18a3ddd]        # 3b12800 <vtable for GameCore::Definition::StartBiasRiver+0xeb118>
    0x226ea23: add    rax,0x10
    0x226ea27: mov    QWORD PTR [rbx],rax
    0x226ea2a: lea    rdi,[rbx+0x20]
    0x226ea2e: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x226ea33: add    rsp,0x8
    0x226ea37: pop    rbx
    0x226ea38: pop    r14
    0x226ea3a: ret
    0x226ea3b: mov    r14,rax
    0x226ea3e: mov    rdi,rbx
    0x226ea41: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x226ea46: mov    rdi,r14
    0x226ea49: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x226ea10);
}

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

// XP2 pending 0x22804f0
// XP2 pending 0x2280520
StartBiasRiver::~StartBiasRiver() {
    /* XP2 assembly
    0x22804f0: push   rbx
    0x22804f1: mov    rbx,rdi
    0x22804f4: mov    rax,QWORD PTR [rip+0x1892305]        # 3b12800 <vtable for GameCore::Definition::StartBiasRiver+0xeb118>
    0x22804fb: add    rax,0x10
    0x22804ff: mov    QWORD PTR [rbx],rax
    0x2280502: lea    rdi,[rbx+0x20]
    0x2280506: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x228050b: mov    rdi,rbx
    0x228050e: pop    rbx
    0x228050f: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x2280520: push   rbx
    0x2280521: mov    rbx,rdi
    0x2280524: call   1f9e680 <GameCore::Definition::StartBiasRiver::~StartBiasRiver()@plt>
    0x2280529: mov    rdi,rbx
    0x228052c: pop    rbx
    0x228052d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x22804f0);
}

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

} // namespace xp2::GameCore::Definition
