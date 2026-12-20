#include "GameEffects/Effects/GrantPromotion.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definition/UnitAbility.hpp"
#include "GameCore/Definition/UnitPromotion.hpp"
#include "GameCore/Map/Improvement/Builder.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Unit/Experience.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/Unit/Upgrade/Manager.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

// Linux XP2 RVA 0x236c910
bool GameEffects::Effects::GrantPromotion::SupportsRemove() const {
    return false;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x236c770
const char * GrantPromotion::GetTypeName() { return "EFFECT_GRANT_PROMOTION"; }

// Linux XP2 RVA 0x236c780
void GrantPromotion::GetTypeInfo(GameEffects::TypeInfo & info) {
    info.Argument("PromotionType")
        .ArgumentType("database")
        .DatabaseKind("KIND_UNITPROMOTION")
        .IsRequired();
}

} // namespace GameEffects::Effects
