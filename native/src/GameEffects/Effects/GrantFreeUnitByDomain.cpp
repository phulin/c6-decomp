#include "GameEffects/Effects/GrantFreeUnitByDomain.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

// Linux XP2 RVA 0x236b370
bool GameEffects::Effects::GrantFreeUnitByDomain::SupportsRemove() const {
    return false;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x236b100
const char * GrantFreeUnitByDomain::GetTypeName() { return "EFFECT_GRANT_UNIT_BY_DOMAIN"; }

// Linux XP2 RVA 0x236b110
void GrantFreeUnitByDomain::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x236b120
bool GrantFreeUnitByDomain::Initialize(const GameEffects::EffectParameters & parameters) {
    m_Domain = GameEffects::ArgumentProcessor(parameters).GetStringValue("UnitDomain", "");
    return true;
}

// Linux XP2 RVA 0x236b360
bool GrantFreeUnitByDomain::Remove(GameEffects::UnitReference object) { return false; }

} // namespace GameEffects::Effects
