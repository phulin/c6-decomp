#include "FixedPointT.inl"
#include "GameCore/Governor/Instance.hpp"
#include "GameEffects/Effects/GovernorAdjustIdentityPerTitle.hpp"
#include "GameCore/City/Gold.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/GovernorPromotion.hpp"
#include "GameCore/Definition/IProperties.hpp"
#include "GameCore/Definition/SecretSociety.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Game/SecretSocietyManager.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Governors.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/Objects/Governor.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "RecycledIDContainer.hpp"
#include "au/GameEffects/Effects/GovernorAdjustIdentityPerTitle.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23ade20
const char * GovernorAdjustIdentityPerTitle::GetTypeName() { return "EFFECT_GOVERNOR_ADJUST_IDENITITY_PER_TITLE"; }

// Linux XP2 RVA 0x23ade30
void GovernorAdjustIdentityPerTitle::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23ade40
bool GovernorAdjustIdentityPerTitle::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    iIdentity = args.GetNumericValue("Amount", 0).AsInt();
    return true;
}

// Linux XP2 RVA 0x23adec0
bool GovernorAdjustIdentityPerTitle::Apply(GameEffects::GovernorReference object) {
    object->ChangeIdentityPerTitle(iIdentity);
    return true;
}

// Linux XP2 RVA 0x23adee0
bool GovernorAdjustIdentityPerTitle::Remove(GameEffects::GovernorReference object) {
    object->ChangeIdentityPerTitle(static_cast<int>(0u - iIdentity));
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/GovernorAdjustIdentityPerTitle.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::GovernorAdjustIdentityPerTitle>> autoregGovernorAdjustIdentityPerTitle;
}
