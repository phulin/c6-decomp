#include "FixedPointT.inl"
#include "GameEffects/Effects/GovernorAdjustCityTokensGrantedModifier.hpp"
#include "GameCore/City/Gold.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/GovernorPromotion.hpp"
#include "GameCore/Definition/IProperties.hpp"
#include "GameCore/Definition/SecretSociety.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Game/SecretSocietyManager.hpp"
#include "GameCore/Governor/Instance.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Influence.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Player/Governors.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/Objects/Governor.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "RecycledIDContainer.hpp"
#include "au/GameEffects/Effects/GovernorAdjustCityTokensGrantedModifier.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23adc80
const char * GovernorAdjustCityTokensGrantedModifier::GetTypeName() { return "EFFECT_GOVERNOR_ADJUST_CITY_TOKENS_GRANTED_MODIFIER"; }

// Linux XP2 RVA 0x23adc90
void GovernorAdjustCityTokensGrantedModifier::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23adca0
bool GovernorAdjustCityTokensGrantedModifier::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    iPercentageModifier = args.GetNumericValue("Percent", 0).AsInt();
    return true;
}

// Linux XP2 RVA 0x23add20
bool GovernorAdjustCityTokensGrantedModifier::Apply(GameEffects::GovernorReference object) {
    auto * assignedCity = object->EditAssignedCity();
    if (assignedCity) {
        auto & player = GameCore::Player::Manager::GetInstance().GetPlayer(assignedCity->GetOwner());
        auto & influence = player.EditInfluence();
        if (influence.CanReceiveInfluenceFrom(object->GetOwner())) {
            influence.ChangeTokensReceivedModifier(object->GetOwner(), iPercentageModifier);
        }
    }
    return true;
}

// Linux XP2 RVA 0x23adda0
bool GovernorAdjustCityTokensGrantedModifier::Remove(GameEffects::GovernorReference object) {
    auto * assignedCity = object->EditAssignedCity();
    if (assignedCity) {
        auto & player = GameCore::Player::Manager::GetInstance().GetPlayer(assignedCity->GetOwner());
        auto & influence = player.EditInfluence();
        if (influence.CanReceiveInfluenceFrom(object->GetOwner())) {
            influence.ChangeTokensReceivedModifier(object->GetOwner(), 0 - iPercentageModifier);
        }
    }
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/GovernorAdjustCityTokensGrantedModifier.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::GovernorAdjustCityTokensGrantedModifier>> autoregGovernorAdjustCityTokensGrantedModifier;
}
