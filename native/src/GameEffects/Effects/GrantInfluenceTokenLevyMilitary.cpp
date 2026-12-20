#include "GameEffects/Effects/GrantInfluenceTokenLevyMilitary.hpp"
#include "GameCore/Congress/Manager.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Project.hpp"
#include "GameCore/Definition/UnitPromotionClass.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

// Linux XP2 RVA 0x23dcee0
bool GameEffects::Effects::GrantInfluenceTokenLevyMilitary::SupportsRemove() const {
    return false;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23dcdf0
const char * GrantInfluenceTokenLevyMilitary::GetTypeName() { return "EFFECT_GRANT_INFLUENCE_TOKEN_LEVY_MILITARY"; }

// Linux XP2 RVA 0x23dce00
void GrantInfluenceTokenLevyMilitary::GetTypeInfo(GameEffects::TypeInfo & info) {
    info.Argument("Amount")
        .ArgumentType("int")
        .IsRequired();
}

} // namespace GameEffects::Effects
