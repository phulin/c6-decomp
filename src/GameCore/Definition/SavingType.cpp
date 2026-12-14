#include "GameCore/Definition/SavingType.hpp"

namespace GameCore::Definition {

// XP2 pending 0x210d550
uint32_t SavingType::GetCollectionIndex() const {
    /* XP2 assembly
    0x210d550: mov    eax,DWORD PTR [rdi+0x14]
    0x210d553: ret
    */
    xp2::unimplemented(0x210d550);
}

// XP2 pending 0x210d560
int32_t SavingType::GetDatabaseRowId() const {
    /* XP2 assembly
    0x210d560: mov    eax,DWORD PTR [rdi+0x10]
    0x210d563: ret
    */
    xp2::unimplemented(0x210d560);
}

// XP2 pending 0x2216ec0
void SavingType::SetSavingType(const char * savingType) {
    /* XP2 assembly
    0x2216ec0: push   r14
    0x2216ec2: push   rbx
    0x2216ec3: push   rax
    0x2216ec4: mov    rbx,rsi
    0x2216ec7: mov    r14,rdi
    0x2216eca: lea    rdi,[r14+0x20]
    0x2216ece: test   rbx,rbx
    0x2216ed1: je     2216ee5
    0x2216ed3: mov    rsi,rbx
    0x2216ed6: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2216edb: mov    rdi,rbx
    0x2216ede: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2216ee3: jmp    2216eec
    0x2216ee5: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x2216eea: xor    eax,eax
    0x2216eec: mov    DWORD PTR [r14+0x18],eax
    0x2216ef0: add    rsp,0x8
    0x2216ef4: pop    rbx
    0x2216ef5: pop    r14
    0x2216ef7: ret
    */
    xp2::unimplemented(0x2216ec0);
}

// Linux XP2 RVA 0x226dbc0
SavingType::SavingType() = default;

// XP2 pending 0x226dc00
void SavingType::SetDatabaseRowId(int32_t rowId) {
    /* XP2 assembly
    0x226dc00: mov    DWORD PTR [rdi+0x10],esi
    0x226dc03: ret
    */
    xp2::unimplemented(0x226dc00);
}

// Linux XP2 RVA 0x2280170
// Linux XP2 RVA 0x22801a0
SavingType::~SavingType() = default;

// XP2 pending 0x23020d0
void SavingType::SetCollectionIndex(uint32_t index) {
    /* XP2 assembly
    0x23020d0: mov    DWORD PTR [rdi+0x14],esi
    0x23020d3: ret
    */
    xp2::unimplemented(0x23020d0);
}

// XP2 pending 0x23025f0
uint32_t SavingType::GetTypeHash() const {
    /* XP2 assembly
    0x23025f0: mov    eax,DWORD PTR [rdi+0x18]
    0x23025f3: ret
    */
    xp2::unimplemented(0x23025f0);
}

// XP2 pending 0x231e1c0
void SavingType::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231e1c0: push   r14
    0x231e1c2: push   rbx
    0x231e1c3: push   rax
    0x231e1c4: mov    r14,rsi
    0x231e1c7: mov    rbx,rdi
    0x231e1ca: call   1ecb380 <GameCore::Definition::SavingType::GetTypeName() const@plt>
    0x231e1cf: mov    rdi,rbx
    0x231e1d2: mov    rsi,r14
    0x231e1d5: mov    rdx,rax
    0x231e1d8: add    rsp,0x8
    0x231e1dc: pop    rbx
    0x231e1dd: pop    r14
    0x231e1df: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    xp2::unimplemented(0x231e1c0);
}

// XP2 pending 0x231e1f0
const char * SavingType::GetTypeName() const {
    /* XP2 assembly
    0x231e1f0: add    rdi,0x20
    0x231e1f4: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    xp2::unimplemented(0x231e1f0);
}

} // namespace GameCore::Definition
