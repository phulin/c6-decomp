#include "GameCore/Definition/continent.hpp"
#include "c6/initialization/make_hash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f0ef0
void Continent::SetContinentType(const char* continentType) {
    m_ContinentType = continentType ? continentType : "";
    m_ContinentTypeHash = continentType ? c6::initialization::MakeHash(continentType) : 0;
}

// Linux XP2 RVA 0x21f0f30
void Continent::SetDescription(const char* description) {
    if (description) m_Description = description;
    else m_Description.reset();
}

// XP2 pending 0x222b430
void Continent::Construct() {
    /* XP2 assembly
    0x222b430: push   r15
    0x222b432: push   r14
    0x222b434: push   rbx
    0x222b435: mov    rbx,rdi
    0x222b438: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x222b43d: mov    rax,QWORD PTR [rip+0x18f078c]        # 3b1bbd0 <vtable for GameCore::Definition::Continent+0xf78a8>
    0x222b444: add    rax,0x10
    0x222b448: mov    QWORD PTR [rbx],rax
    0x222b44b: lea    r14,[rbx+0x20]
    0x222b44f: mov    rdi,r14
    0x222b452: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x222b457: lea    rdi,[rbx+0x28]
    0x222b45b: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x222b460: pop    rbx
    0x222b461: pop    r14
    0x222b463: pop    r15
    0x222b465: ret
    0x222b466: mov    r15,rax
    0x222b469: mov    rdi,r14
    0x222b46c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x222b471: jmp    222b476
    0x222b473: mov    r15,rax
    0x222b476: mov    rdi,rbx
    0x222b479: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x222b47e: mov    rdi,r15
    0x222b481: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x222b430);
}

// XP2 pending 0x227a3d0
// XP2 pending 0x227a400
void Continent::Destruct() {
    /* XP2 assembly
    0x227a3d0: push   rbx
    0x227a3d1: mov    rbx,rdi
    0x227a3d4: mov    rax,QWORD PTR [rip+0x18a17f5]        # 3b1bbd0 <vtable for GameCore::Definition::Continent+0xf78a8>
    0x227a3db: add    rax,0x10
    0x227a3df: mov    QWORD PTR [rbx],rax
    0x227a3e2: lea    rdi,[rbx+0x28]
    0x227a3e6: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227a3eb: lea    rdi,[rbx+0x20]
    0x227a3ef: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227a3f4: mov    rdi,rbx
    0x227a3f7: pop    rbx
    0x227a3f8: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x227a400: push   rbx
    0x227a401: mov    rbx,rdi
    0x227a404: call   1ecafc0 <GameCore::Definition::Continent::~Continent()@plt>
    0x227a409: mov    rdi,rbx
    0x227a40c: pop    rbx
    0x227a40d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x227a3d0);
}

// XP2 pending 0x231b570
void Continent::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231b570: push   r14
    0x231b572: push   rbx
    0x231b573: push   rax
    0x231b574: mov    r14,rsi
    0x231b577: mov    rbx,rdi
    0x231b57a: call   1ed6470 <GameCore::Definition::Continent::GetTypeName() const@plt>
    0x231b57f: mov    rdi,rbx
    0x231b582: mov    rsi,r14
    0x231b585: mov    rdx,rax
    0x231b588: add    rsp,0x8
    0x231b58c: pop    rbx
    0x231b58d: pop    r14
    0x231b58f: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    ::xp2::unimplemented(0x231b570);
}

// Linux XP2 RVA 0x231b5a0
const char* Continent::GetTypeName() const {
    return m_ContinentType.c_str();
}

} // namespace GameCore::Definition
