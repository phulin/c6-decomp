#include "GameCore/Definition/Feature_UnitMovement.hpp"
#include "c6/initialization/make_hash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f9570
void Feature_UnitMovement::SetFeatureType(const char* featureType) {
    m_FeatureType = featureType ? featureType : "";
    m_FeatureTypeHash = featureType ? c6::initialization::MakeHash(featureType) : 0;
}

// Linux XP2 RVA 0x2234dc0
Feature_UnitMovement::Feature_UnitMovement() = default;

// Linux XP2 RVA 0x227bfa0
// Linux XP2 RVA 0x227bfd0
Feature_UnitMovement::~Feature_UnitMovement() = default;

// XP2 pending 0x231bfd0
void Feature_UnitMovement::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231bfd0: push   r14
    0x231bfd2: push   rbx
    0x231bfd3: push   rax
    0x231bfd4: mov    r14,rsi
    0x231bfd7: mov    rbx,rdi
    0x231bfda: call   1ef7fb0 <GameCore::Definition::Feature_UnitMovement::GetTypeName() const@plt>
    0x231bfdf: mov    rdi,rbx
    0x231bfe2: mov    rsi,r14
    0x231bfe5: mov    rdx,rax
    0x231bfe8: add    rsp,0x8
    0x231bfec: pop    rbx
    0x231bfed: pop    r14
    0x231bfef: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    xp2::unimplemented(0x231bfd0);
}

// Linux XP2 RVA 0x231c000
const char* Feature_UnitMovement::GetTypeName() const {
    return m_FeatureType.c_str();
}

} // namespace GameCore::Definition
