#include "GameCore/Definition/project_prereq.hpp"

namespace GameCore::Definition {

// XP2 pending 0x21d5fe0
const GameCore::Definition::Project * ProjectPrereq::GetProjectReference() const {
    /* XP2 assembly
    0x21d5fe0: mov    rax,QWORD PTR [rdi+0x38]
    0x21d5fe4: ret
    */
    ::xp2::unimplemented(0x21d5fe0);
}

// XP2 pending 0x2206700
void ProjectPrereq::SetPrereqProjectType(const char * prereqProjectType) {
    /* XP2 assembly
    0x2206700: add    rdi,0x20
    0x2206704: test   rsi,rsi
    0x2206707: je     220670e
    0x2206709: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x220670e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    ::xp2::unimplemented(0x2206700);
}

// XP2 pending 0x2206720
void ProjectPrereq::SetProjectType(const char * projectType) {
    /* XP2 assembly
    0x2206720: add    rdi,0x28
    0x2206724: test   rsi,rsi
    0x2206727: je     220672e
    0x2206729: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x220672e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    ::xp2::unimplemented(0x2206720);
}

// XP2 pending 0x2242d60
void ProjectPrereq::Construct() {
    /* XP2 assembly
    0x2242d60: push   r15
    0x2242d62: push   r14
    0x2242d64: push   rbx
    0x2242d65: mov    rbx,rdi
    0x2242d68: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x2242d6d: mov    rax,QWORD PTR [rip+0x18c3cd4]        # 3b06a48 <vtable for GameCore::Definition::ProjectPrereq+0xe0220>
    0x2242d74: add    rax,0x10
    0x2242d78: mov    QWORD PTR [rbx],rax
    0x2242d7b: lea    r14,[rbx+0x20]
    0x2242d7f: mov    rdi,r14
    0x2242d82: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2242d87: lea    rdi,[rbx+0x28]
    0x2242d8b: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2242d90: pop    rbx
    0x2242d91: pop    r14
    0x2242d93: pop    r15
    0x2242d95: ret
    0x2242d96: mov    r15,rax
    0x2242d99: mov    rdi,r14
    0x2242d9c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2242da1: jmp    2242da6
    0x2242da3: mov    r15,rax
    0x2242da6: mov    rdi,rbx
    0x2242da9: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x2242dae: mov    rdi,r15
    0x2242db1: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2242d60);
}

// XP2 pending 0x2242dc0
void ProjectPrereq::SetDatabaseRowId(int32_t rowId) {
    /* XP2 assembly
    0x2242dc0: mov    DWORD PTR [rdi+0x10],esi
    0x2242dc3: ret
    */
    ::xp2::unimplemented(0x2242dc0);
}

// XP2 pending 0x2242dd0
void ProjectPrereq::SetMinimumPlayerInstances(int32_t minimumPlayerInstances) {
    /* XP2 assembly
    0x2242dd0: mov    DWORD PTR [rdi+0x18],esi
    0x2242dd3: ret
    */
    ::xp2::unimplemented(0x2242dd0);
}

// XP2 pending 0x227ec50
// XP2 pending 0x227ec80
void ProjectPrereq::Destruct() {
    /* XP2 assembly
    0x227ec50: push   rbx
    0x227ec51: mov    rbx,rdi
    0x227ec54: mov    rax,QWORD PTR [rip+0x1887ded]        # 3b06a48 <vtable for GameCore::Definition::ProjectPrereq+0xe0220>
    0x227ec5b: add    rax,0x10
    0x227ec5f: mov    QWORD PTR [rbx],rax
    0x227ec62: lea    rdi,[rbx+0x28]
    0x227ec66: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227ec6b: lea    rdi,[rbx+0x20]
    0x227ec6f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227ec74: mov    rdi,rbx
    0x227ec77: pop    rbx
    0x227ec78: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x227ec80: push   rbx
    0x227ec81: mov    rbx,rdi
    0x227ec84: call   1ecd310 <GameCore::Definition::ProjectPrereq::~ProjectPrereq()@plt>
    0x227ec89: mov    rdi,rbx
    0x227ec8c: pop    rbx
    0x227ec8d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x227ec50);
}

// XP2 pending 0x229aca0
int32_t ProjectPrereq::GetDatabaseRowId() const {
    /* XP2 assembly
    0x229aca0: mov    eax,DWORD PTR [rdi+0x10]
    0x229aca3: ret
    */
    ::xp2::unimplemented(0x229aca0);
}

// XP2 pending 0x229b810
void ProjectPrereq::SetPrereqProjectReference(const GameCore::Definition::Project * prereqProjectReference) {
    /* XP2 assembly
    0x229b810: mov    QWORD PTR [rdi+0x30],rsi
    0x229b814: ret
    */
    ::xp2::unimplemented(0x229b810);
}

// XP2 pending 0x229b840
void ProjectPrereq::SetProjectReference(const GameCore::Definition::Project * projectReference) {
    /* XP2 assembly
    0x229b840: mov    QWORD PTR [rdi+0x38],rsi
    0x229b844: ret
    */
    ::xp2::unimplemented(0x229b840);
}

// XP2 pending 0x22f3db0
void ProjectPrereq::SetCollectionIndex(uint32_t index) {
    /* XP2 assembly
    0x22f3db0: mov    DWORD PTR [rdi+0x14],esi
    0x22f3db3: ret
    */
    ::xp2::unimplemented(0x22f3db0);
}

// XP2 pending 0x231d6d0
void ProjectPrereq::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231d6d0: ret
    */
    ::xp2::unimplemented(0x231d6d0);
}

} // namespace GameCore::Definition
