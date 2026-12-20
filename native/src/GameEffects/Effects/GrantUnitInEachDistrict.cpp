#include "GameEffects/Effects/GrantUnitInEachDistrict.hpp"
#include "GameCore/City/Districts.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definition/UnitPromotionClass.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Unit/Operations/TeleportTo.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

// Linux XP2 RVA 0x236e380
bool GameEffects::Effects::GrantUnitInEachDistrict::SupportsRemove() const {
    return false;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x236dfa0
const char * GrantUnitInEachDistrict::GetTypeName() { return "EFFECT_GRANT_UNIT_IN_EACH_DISTRICT"; }

// Linux XP2 RVA 0x236dfb0
void GrantUnitInEachDistrict::GetTypeInfo(GameEffects::TypeInfo & info) {
    info.Argument("IgnoreDefensible")
        .ArgumentType("bool")
        .DefaultValue("True");
    info.Argument("UnitType")
        .ArgumentType("database")
        .DatabaseKind("KIND_UNIT")
        .IsRequired();
    info.Argument("UniqueOverride")
        .Description("Whether or not to override with unique units")
        .ArgumentType("bool")
        .DefaultValue("False");
}

} // namespace GameEffects::Effects
