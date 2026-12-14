#include "GameCore/Definition/district_citizen_yield_change.hpp"
#include "c6/initialization/make_hash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f57d0
void District_CitizenYieldChange::SetDistrictType(const char* districtType) {
    m_DistrictType = districtType ? districtType : "";
}

// Linux XP2 RVA 0x21f57f0
void District_CitizenYieldChange::SetYieldType(const char* yieldType) {
    m_YieldType = yieldType ? yieldType : "";
    m_YieldTypeHash = yieldType ? c6::initialization::MakeHash(yieldType) : 0;
}

// XP2 pending 0x2230690
void District_CitizenYieldChange::Construct() {
    /* XP2 assembly
    0x2230690: push   r15
    0x2230692: push   r14
    0x2230694: push   rbx
    0x2230695: mov    rbx,rdi
    0x2230698: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x223069d: mov    rax,QWORD PTR [rip+0x18e902c]        # 3b196d0 <vtable for GameCore::Definition::District_CitizenYieldChange+0xf4d68>
    0x22306a4: add    rax,0x10
    0x22306a8: mov    QWORD PTR [rbx],rax
    0x22306ab: lea    r14,[rbx+0x20]
    0x22306af: mov    rdi,r14
    0x22306b2: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x22306b7: lea    rdi,[rbx+0x28]
    0x22306bb: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x22306c0: pop    rbx
    0x22306c1: pop    r14
    0x22306c3: pop    r15
    0x22306c5: ret
    0x22306c6: mov    r15,rax
    0x22306c9: mov    rdi,r14
    0x22306cc: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22306d1: jmp    22306d6
    0x22306d3: mov    r15,rax
    0x22306d6: mov    rdi,rbx
    0x22306d9: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x22306de: mov    rdi,r15
    0x22306e1: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2230690);
}

// XP2 pending 0x227b1e0
// XP2 pending 0x227b210
void District_CitizenYieldChange::Destruct() {
    /* XP2 assembly
    0x227b1e0: push   rbx
    0x227b1e1: mov    rbx,rdi
    0x227b1e4: mov    rax,QWORD PTR [rip+0x189e4e5]        # 3b196d0 <vtable for GameCore::Definition::District_CitizenYieldChange+0xf4d68>
    0x227b1eb: add    rax,0x10
    0x227b1ef: mov    QWORD PTR [rbx],rax
    0x227b1f2: lea    rdi,[rbx+0x28]
    0x227b1f6: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227b1fb: lea    rdi,[rbx+0x20]
    0x227b1ff: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227b204: mov    rdi,rbx
    0x227b207: pop    rbx
    0x227b208: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x227b210: push   rbx
    0x227b211: mov    rbx,rdi
    0x227b214: call   1e586b0 <GameCore::Definition::District_CitizenYieldChange::~District_CitizenYieldChange()@plt>
    0x227b219: mov    rdi,rbx
    0x227b21c: pop    rbx
    0x227b21d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x227b1e0);
}

// XP2 pending 0x231bab0
void District_CitizenYieldChange::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231bab0: ret
    */
    ::xp2::unimplemented(0x231bab0);
}

} // namespace GameCore::Definition
