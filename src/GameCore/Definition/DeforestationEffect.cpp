#include "GameCore/Definition/DeforestationEffect.hpp"
#include "GameCore/Utilities/MakeHash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f1f20
void DeforestationEffect::SetDeforestationEffectType(const char* deforestationEffectType) {
    m_DeforestationEffectType = deforestationEffectType ? deforestationEffectType : "";
    m_DeforestationEffectTypeHash = deforestationEffectType ? GameCore::Utilities::MakeHash(deforestationEffectType) : 0;
}

// Linux XP2 RVA 0x21f1f60
void DeforestationEffect::SetName(const char* name) {
    if (name) m_Name = name;
    else m_Name.reset();
}

// Linux XP2 RVA 0x222b6a0
DeforestationEffect::DeforestationEffect() = default;

// Linux XP2 RVA 0x227a530
// Linux XP2 RVA 0x227a560
DeforestationEffect::~DeforestationEffect() = default;

// Linux XP2 RVA 0x231b6c0
void DeforestationEffect::ResolveProperties(Database::IDatabaseQuery1* query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231b6f0
const char* DeforestationEffect::GetTypeName() const {
    return m_DeforestationEffectType.c_str();
}

// Linux XP2 RVA 0x295e7b0
const char* DeforestationEffect::GetName() const {
    return m_Name ? m_Name->c_str() : nullptr;
}

} // namespace GameCore::Definition
