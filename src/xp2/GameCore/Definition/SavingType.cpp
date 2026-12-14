#include "xp2/GameCore/Definition/SavingType.hpp"

namespace xp2::GameCore::Definition {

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

// XP2 pending 0x226dbc0
SavingType::SavingType() {
    /* XP2 assembly
    0x226dbc0: push   r14
    0x226dbc2: push   rbx
    0x226dbc3: push   rax
    0x226dbc4: mov    rbx,rdi
    0x226dbc7: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x226dbcc: mov    rax,QWORD PTR [rip+0x189d9bd]        # 3b0b590 <vtable for GameCore::Definition::SavingType+0xe40e8>
    0x226dbd3: add    rax,0x10
    0x226dbd7: mov    QWORD PTR [rbx],rax
    0x226dbda: lea    rdi,[rbx+0x20]
    0x226dbde: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x226dbe3: add    rsp,0x8
    0x226dbe7: pop    rbx
    0x226dbe8: pop    r14
    0x226dbea: ret
    0x226dbeb: mov    r14,rax
    0x226dbee: mov    rdi,rbx
    0x226dbf1: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x226dbf6: mov    rdi,r14
    0x226dbf9: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x226dbc0);
}

// XP2 pending 0x226dc00
void SavingType::SetDatabaseRowId(int32_t rowId) {
    /* XP2 assembly
    0x226dc00: mov    DWORD PTR [rdi+0x10],esi
    0x226dc03: ret
    */
    xp2::unimplemented(0x226dc00);
}

// XP2 pending 0x2280170
// XP2 pending 0x22801a0
SavingType::~SavingType() {
    /* XP2 assembly
    0x2280170: push   rbx
    0x2280171: mov    rbx,rdi
    0x2280174: mov    rax,QWORD PTR [rip+0x188b415]        # 3b0b590 <vtable for GameCore::Definition::SavingType+0xe40e8>
    0x228017b: add    rax,0x10
    0x228017f: mov    QWORD PTR [rbx],rax
    0x2280182: lea    rdi,[rbx+0x20]
    0x2280186: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x228018b: mov    rdi,rbx
    0x228018e: pop    rbx
    0x228018f: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x22801a0: push   rbx
    0x22801a1: mov    rbx,rdi
    0x22801a4: call   1eb9b60 <GameCore::Definition::SavingType::~SavingType()@plt>
    0x22801a9: mov    rdi,rbx
    0x22801ac: pop    rbx
    0x22801ad: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2280170);
}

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

} // namespace xp2::GameCore::Definition
