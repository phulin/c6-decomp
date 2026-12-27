#include "FixedPointT.inl"
#include "GameEffects/Effects/GovernorAdjustCityTokensGranted.hpp"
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
#include "au/GameEffects/Effects/GovernorAdjustCityTokensGranted.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23adae0
const char * GovernorAdjustCityTokensGranted::GetTypeName() { return "EFFECT_GOVERNOR_ADJUST_CITY_TOKENS_GRANTED"; }

// Linux XP2 RVA 0x23adaf0
void GovernorAdjustCityTokensGranted::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23adb00
bool GovernorAdjustCityTokensGranted::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    iNumTokens = args.GetNumericValue("Amount", 0).AsInt();
    return true;
}

// Linux XP2 RVA 0x23adb80
bool GovernorAdjustCityTokensGranted::Apply(GameEffects::GovernorReference object) {
    auto * assignedCity = object->EditAssignedCity();
    if (assignedCity) {
        auto & player = GameCore::Player::Manager::GetInstance().GetPlayer(assignedCity->GetOwner());
        auto & influence = player.EditInfluence();
        if (influence.CanReceiveInfluenceFrom(object->GetOwner()))
            influence.ChangeVirtualTokensReceived(object->GetOwner(), iNumTokens);
    }
    return true;
}

// Linux XP2 RVA 0x23adc00
bool GovernorAdjustCityTokensGranted::Remove(GameEffects::GovernorReference object) {
    auto * assignedCity = object->EditAssignedCity();
    if (assignedCity) {
        auto & player = GameCore::Player::Manager::GetInstance().GetPlayer(assignedCity->GetOwner());
        auto & influence = player.EditInfluence();
        if (influence.CanReceiveInfluenceFrom(object->GetOwner()))
            influence.ChangeVirtualTokensReceived(object->GetOwner(), -iNumTokens);
    }
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/GovernorAdjustCityTokensGranted.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::GovernorAdjustCityTokensGranted>> autoregGovernorAdjustCityTokensGranted;
}
