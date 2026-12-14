#include "GameCore/Definition/project_xp1.hpp"

namespace GameCore::Definition {

// XP2 pending 0x2206f00
void Project_XP1::SetProjectType(const char * projectType) {
    /* XP2 assembly
    0x2206f00: push   r14
    0x2206f02: push   rbx
    0x2206f03: push   rax
    0x2206f04: mov    rbx,rsi
    0x2206f07: mov    r14,rdi
    0x2206f0a: lea    rdi,[r14+0x20]
    0x2206f0e: test   rbx,rbx
    0x2206f11: je     2206f25
    0x2206f13: mov    rsi,rbx
    0x2206f16: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2206f1b: mov    rdi,rbx
    0x2206f1e: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2206f23: jmp    2206f2c
    0x2206f25: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x2206f2a: xor    eax,eax
    0x2206f2c: mov    DWORD PTR [r14+0x18],eax
    0x2206f30: add    rsp,0x8
    0x2206f34: pop    rbx
    0x2206f35: pop    r14
    0x2206f37: ret
    */
    ::xp2::unimplemented(0x2206f00);
}

// XP2 pending 0x2243810
void Project_XP1::Construct() {
    /* XP2 assembly
    0x2243810: push   r14
    0x2243812: push   rbx
    0x2243813: push   rax
    0x2243814: mov    rbx,rdi
    0x2243817: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x224381c: mov    rax,QWORD PTR [rip+0x18d220d]        # 3b15a30 <vtable for GameCore::Definition::Project_XP1+0xef0c8>
    0x2243823: add    rax,0x10
    0x2243827: mov    QWORD PTR [rbx],rax
    0x224382a: lea    rdi,[rbx+0x20]
    0x224382e: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2243833: add    rsp,0x8
    0x2243837: pop    rbx
    0x2243838: pop    r14
    0x224383a: ret
    0x224383b: mov    r14,rax
    0x224383e: mov    rdi,rbx
    0x2243841: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x2243846: mov    rdi,r14
    0x2243849: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2243810);
}

// XP2 pending 0x2243850
void Project_XP1::SetDatabaseRowId(int32_t rowId) {
    /* XP2 assembly
    0x2243850: mov    DWORD PTR [rdi+0x10],esi
    0x2243853: ret
    */
    ::xp2::unimplemented(0x2243850);
}

// XP2 pending 0x2243860
void Project_XP1::SetIdentityPerCitizenChange(float identityPerCitizenChange) {
    /* XP2 assembly
    0x2243860: movss  DWORD PTR [rdi+0x1c],xmm0
    0x2243865: ret
    */
    ::xp2::unimplemented(0x2243860);
}

// XP2 pending 0x2243870
void Project_XP1::SetIsUnlocksFromEffect(bool unlocksFromEffect) {
    /* XP2 assembly
    0x2243870: mov    al,BYTE PTR [rdi+0x28]
    0x2243873: and    al,0xfe
    0x2243875: or     al,sil
    0x2243878: mov    BYTE PTR [rdi+0x28],al
    0x224387b: ret
    */
    ::xp2::unimplemented(0x2243870);
}

// XP2 pending 0x227ee00
// XP2 pending 0x227ee30
void Project_XP1::Destruct() {
    /* XP2 assembly
    0x227ee00: push   rbx
    0x227ee01: mov    rbx,rdi
    0x227ee04: mov    rax,QWORD PTR [rip+0x1896c25]        # 3b15a30 <vtable for GameCore::Definition::Project_XP1+0xef0c8>
    0x227ee0b: add    rax,0x10
    0x227ee0f: mov    QWORD PTR [rbx],rax
    0x227ee12: lea    rdi,[rbx+0x20]
    0x227ee16: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227ee1b: mov    rdi,rbx
    0x227ee1e: pop    rbx
    0x227ee1f: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x227ee30: push   rbx
    0x227ee31: mov    rbx,rdi
    0x227ee34: call   1e1a5d0 <GameCore::Definition::Project_XP1::~Project_XP1()@plt>
    0x227ee39: mov    rdi,rbx
    0x227ee3c: pop    rbx
    0x227ee3d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x227ee00);
}

// XP2 pending 0x22f2a90
void Project_XP1::SetCollectionIndex(uint32_t index) {
    /* XP2 assembly
    0x22f2a90: mov    DWORD PTR [rdi+0x14],esi
    0x22f2a93: ret
    */
    ::xp2::unimplemented(0x22f2a90);
}

// XP2 pending 0x231d640
void Project_XP1::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231d640: push   r14
    0x231d642: push   rbx
    0x231d643: push   rax
    0x231d644: mov    r14,rsi
    0x231d647: mov    rbx,rdi
    0x231d64a: call   1facb30 <GameCore::Definition::Project_XP1::GetTypeName() const@plt>
    0x231d64f: mov    rdi,rbx
    0x231d652: mov    rsi,r14
    0x231d655: mov    rdx,rax
    0x231d658: add    rsp,0x8
    0x231d65c: pop    rbx
    0x231d65d: pop    r14
    0x231d65f: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    ::xp2::unimplemented(0x231d640);
}

// XP2 pending 0x231d670
const char * Project_XP1::GetTypeName() const {
    /* XP2 assembly
    0x231d670: add    rdi,0x20
    0x231d674: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    ::xp2::unimplemented(0x231d670);
}

} // namespace GameCore::Definition
