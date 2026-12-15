#include "GameCore/Definition/Building_XP2.hpp"
#include "XP2/Types.hpp"

namespace GameCore::Definition {

// XP2 pending 0x20a12b0
const GameCore::Definition::Building * Building_XP2::GetBuildingReference() const {
    /* XP2 assembly
    0x20a12b0: mov    rax,QWORD PTR [rdi+0x50]
    0x20a12b4: ret
    */
    ::xp2::unimplemented(0x20a12b0);
}

// XP2 pending 0x2227980
void Building_XP2::Construct() {
    /* XP2 assembly
    0x2227980: push   r15
    0x2227982: push   r14
    0x2227984: push   rbx
    0x2227985: mov    rbx,rdi
    0x2227988: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x222798d: mov    rax,QWORD PTR [rip+0x18f12bc]        # 3b18c50 <vtable for GameCore::Definition::Building_XP2+0xf4ea8>
    0x2227994: add    rax,0x10
    0x2227998: mov    QWORD PTR [rbx],rax
    0x222799b: lea    r14,[rbx+0x30]
    0x222799f: mov    rdi,r14
    0x22279a2: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x22279a7: lea    rdi,[rbx+0x38]
    0x22279ab: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x22279b0: pop    rbx
    0x22279b1: pop    r14
    0x22279b3: pop    r15
    0x22279b5: ret
    0x22279b6: mov    r15,rax
    0x22279b9: mov    rdi,r14
    0x22279bc: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22279c1: jmp    22279c6
    0x22279c3: mov    r15,rax
    0x22279c6: mov    rdi,rbx
    0x22279c9: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x22279ce: mov    rdi,r15
    0x22279d1: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2227980);
}

// XP2 pending 0x22796d0
// XP2 pending 0x2279700
void Building_XP2::Destruct() {
    /* XP2 assembly
    0x22796d0: push   rbx
    0x22796d1: mov    rbx,rdi
    0x22796d4: mov    rax,QWORD PTR [rip+0x189f575]        # 3b18c50 <vtable for GameCore::Definition::Building_XP2+0xf4ea8>
    0x22796db: add    rax,0x10
    0x22796df: mov    QWORD PTR [rbx],rax
    0x22796e2: lea    rdi,[rbx+0x38]
    0x22796e6: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x22796eb: lea    rdi,[rbx+0x30]
    0x22796ef: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22796f4: mov    rdi,rbx
    0x22796f7: pop    rbx
    0x22796f8: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x2279700: push   rbx
    0x2279701: mov    rbx,rdi
    0x2279704: call   1ef9920 <GameCore::Definition::Building_XP2::~Building_XP2()@plt>
    0x2279709: mov    rdi,rbx
    0x227970c: pop    rbx
    0x227970d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x22796d0);
}

} // namespace GameCore::Definition
