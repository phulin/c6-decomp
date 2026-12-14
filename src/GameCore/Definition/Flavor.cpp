#include "GameCore/Definition/Flavor.hpp"
#include "c6/initialization/make_hash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f9970
void Flavor::SetFlavorType(const char* flavorType) {
    m_FlavorType = flavorType ? flavorType : "";
    m_FlavorTypeHash = flavorType ? c6::initialization::MakeHash(flavorType) : 0;
}

// Linux XP2 RVA 0x2235050
Flavor::Flavor() = default;

// Linux XP2 RVA 0x227c090
// Linux XP2 RVA 0x227c0c0
Flavor::~Flavor() = default;

// XP2 pending 0x231c0a0
void Flavor::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231c0a0: push   r14
    0x231c0a2: push   rbx
    0x231c0a3: push   rax
    0x231c0a4: mov    r14,rsi
    0x231c0a7: mov    rbx,rdi
    0x231c0aa: call   1f0dce0 <GameCore::Definition::Flavor::GetTypeName() const@plt>
    0x231c0af: mov    rdi,rbx
    0x231c0b2: mov    rsi,r14
    0x231c0b5: mov    rdx,rax
    0x231c0b8: add    rsp,0x8
    0x231c0bc: pop    rbx
    0x231c0bd: pop    r14
    0x231c0bf: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    xp2::unimplemented(0x231c0a0);
}

// Linux XP2 RVA 0x231c0d0
const char* Flavor::GetTypeName() const {
    return m_FlavorType.c_str();
}

} // namespace GameCore::Definition
