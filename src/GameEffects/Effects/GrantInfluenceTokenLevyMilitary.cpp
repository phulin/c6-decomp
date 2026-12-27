#include "FixedPointT.inl"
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
#include "au/GameEffects/Effects/GrantInfluenceTokenLevyMilitary.cpp.h"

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

// Linux XP2 RVA 0x23dce30
bool GrantInfluenceTokenLevyMilitary::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = args.GetNumericValue("Amount", 0).AsInt();
    return true;
}

// Linux XP2 RVA 0x23dced0
bool GrantInfluenceTokenLevyMilitary::Remove(GameEffects::PlayerReference object) { return false; }

// Linux XP2 RVA 0x23dceb0
bool GrantInfluenceTokenLevyMilitary::Apply(GameEffects::PlayerReference object) {
    object->ChangeModifiedLevyTokens(m_Amount);
    return false;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/GrantInfluenceTokenLevyMilitary.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantInfluenceTokenLevyMilitary>> autoregGrantInfluenceTokenLevyMilitary;
}
