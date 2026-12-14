#include "xp2/GameCore/Definition/Resource_Condition.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2215980
void Resource_Condition::SetResourceType(const char * resourceType) {
    /* XP2 assembly
    0x2215980: push   r14
    0x2215982: push   rbx
    0x2215983: push   rax
    0x2215984: mov    rbx,rsi
    0x2215987: mov    r14,rdi
    0x221598a: lea    rdi,[r14+0x20]
    0x221598e: test   rbx,rbx
    0x2215991: je     22159a5
    0x2215993: mov    rsi,rbx
    0x2215996: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x221599b: mov    rdi,rbx
    0x221599e: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x22159a3: jmp    22159ac
    0x22159a5: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x22159aa: xor    eax,eax
    0x22159ac: mov    DWORD PTR [r14+0x18],eax
    0x22159b0: add    rsp,0x8
    0x22159b4: pop    rbx
    0x22159b5: pop    r14
    0x22159b7: ret
    */
    xp2::unimplemented(0x2215980);
}

// XP2 pending 0x226c4b0
Resource_Condition::Resource_Condition() {
    /* XP2 assembly
    0x226c4b0: push   r14
    0x226c4b2: push   rbx
    0x226c4b3: push   rax
    0x226c4b4: mov    rbx,rdi
    0x226c4b7: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x226c4bc: mov    rax,QWORD PTR [rip+0x189ba1d]        # 3b07ee0 <vtable for GameCore::Definition::Resource_Condition+0xe0d78>
    0x226c4c3: add    rax,0x10
    0x226c4c7: mov    QWORD PTR [rbx],rax
    0x226c4ca: lea    rdi,[rbx+0x20]
    0x226c4ce: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x226c4d3: add    rsp,0x8
    0x226c4d7: pop    rbx
    0x226c4d8: pop    r14
    0x226c4da: ret
    0x226c4db: mov    r14,rax
    0x226c4de: mov    rdi,rbx
    0x226c4e1: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x226c4e6: mov    rdi,r14
    0x226c4e9: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x226c4b0);
}

// XP2 pending 0x226c4f0
void Resource_Condition::SetDatabaseRowId(int32_t rowId) {
    /* XP2 assembly
    0x226c4f0: mov    DWORD PTR [rdi+0x10],esi
    0x226c4f3: ret
    */
    xp2::unimplemented(0x226c4f0);
}

// XP2 pending 0x226c500
void Resource_Condition::SetIsUnlocksFromEffect(bool unlocksFromEffect) {
    /* XP2 assembly
    0x226c500: mov    al,BYTE PTR [rdi+0x28]
    0x226c503: and    al,0xfe
    0x226c505: or     al,sil
    0x226c508: mov    BYTE PTR [rdi+0x28],al
    0x226c50b: ret
    */
    xp2::unimplemented(0x226c500);
}

// XP2 pending 0x227fd80
// XP2 pending 0x227fdb0
Resource_Condition::~Resource_Condition() {
    /* XP2 assembly
    0x227fd80: push   rbx
    0x227fd81: mov    rbx,rdi
    0x227fd84: mov    rax,QWORD PTR [rip+0x1888155]        # 3b07ee0 <vtable for GameCore::Definition::Resource_Condition+0xe0d78>
    0x227fd8b: add    rax,0x10
    0x227fd8f: mov    QWORD PTR [rbx],rax
    0x227fd92: lea    rdi,[rbx+0x20]
    0x227fd96: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227fd9b: mov    rdi,rbx
    0x227fd9e: pop    rbx
    0x227fd9f: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x227fdb0: push   rbx
    0x227fdb1: mov    rbx,rdi
    0x227fdb4: call   1ecf730 <GameCore::Definition::Resource_Condition::~Resource_Condition()@plt>
    0x227fdb9: mov    rdi,rbx
    0x227fdbc: pop    rbx
    0x227fdbd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x227fd80);
}

// XP2 pending 0x22fd4c0
void Resource_Condition::SetCollectionIndex(uint32_t index) {
    /* XP2 assembly
    0x22fd4c0: mov    DWORD PTR [rdi+0x14],esi
    0x22fd4c3: ret
    */
    xp2::unimplemented(0x22fd4c0);
}

// XP2 pending 0x22fd9f0
uint32_t Resource_Condition::GetTypeHash() const {
    /* XP2 assembly
    0x22fd9f0: mov    eax,DWORD PTR [rdi+0x18]
    0x22fd9f3: ret
    */
    xp2::unimplemented(0x22fd9f0);
}

// XP2 pending 0x231ddd0
void Resource_Condition::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231ddd0: push   r14
    0x231ddd2: push   rbx
    0x231ddd3: push   rax
    0x231ddd4: mov    r14,rsi
    0x231ddd7: mov    rbx,rdi
    0x231ddda: call   1ee9c80 <GameCore::Definition::Resource_Condition::GetTypeName() const@plt>
    0x231dddf: mov    rdi,rbx
    0x231dde2: mov    rsi,r14
    0x231dde5: mov    rdx,rax
    0x231dde8: add    rsp,0x8
    0x231ddec: pop    rbx
    0x231dded: pop    r14
    0x231ddef: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    xp2::unimplemented(0x231ddd0);
}

// XP2 pending 0x231de00
const char * Resource_Condition::GetTypeName() const {
    /* XP2 assembly
    0x231de00: add    rdi,0x20
    0x231de04: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    xp2::unimplemented(0x231de00);
}

// XP2 pending 0x2320480
int32_t Resource_Condition::GetDatabaseRowId() const {
    /* XP2 assembly
    0x2320480: mov    eax,DWORD PTR [rdi+0x10]
    0x2320483: ret
    */
    xp2::unimplemented(0x2320480);
}

// XP2 pending 0x23204a0
void Resource_Condition::SetResourceReference(const GameCore::Definition::Resource * resourceReference) {
    /* XP2 assembly
    0x23204a0: mov    QWORD PTR [rdi+0x30],rsi
    0x23204a4: ret
    */
    xp2::unimplemented(0x23204a0);
}

} // namespace xp2::GameCore::Definition
