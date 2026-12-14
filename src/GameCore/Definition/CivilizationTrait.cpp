#include "GameCore/Definition/CivilizationTrait.hpp"
#include "c6/initialization/make_hash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f0130
void CivilizationTrait::SetCivilizationType(const char* civilizationType) {
    m_CivilizationType = civilizationType ? civilizationType : "";
    m_CivilizationTypeHash = civilizationType ? c6::initialization::MakeHash(civilizationType) : 0;
}

// Linux XP2 RVA 0x21f0170
void CivilizationTrait::SetTraitType(const char* traitType) {
    m_TraitType = traitType ? traitType : "";
    m_TraitTypeHash = traitType ? c6::initialization::MakeHash(traitType) : 0;
}

// Linux XP2 RVA 0x222a7f0
CivilizationTrait::CivilizationTrait() = default;

// Linux XP2 RVA 0x227a0f0
// Linux XP2 RVA 0x227a120
CivilizationTrait::~CivilizationTrait() = default;

// XP2 pending 0x231b430
void CivilizationTrait::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231b430: ret
    */
    xp2::unimplemented(0x231b430);
}

// Linux XP2 RVA 0x263d5b0
const char* CivilizationTrait::GetTraitType() const {
    return m_TraitType.c_str();
}

// Linux XP2 RVA 0x263d600
const char* CivilizationTrait::GetCivilizationType() const {
    return m_CivilizationType.c_str();
}

} // namespace GameCore::Definition
