#include "FixedPointT.inl"
#include "GameEffects/Effects/DiplomacyEspionage.hpp"
#include "GameCore/Definition/Civilization.hpp"
#include "GameCore/Definition/DiplomaticAction.hpp"
#include "GameCore/Definition/DiplomaticVisibilitySource.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Diplomacy/Manager.hpp"
#include "GameCore/Diplomacy/Statement/Warning.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/DiplomacyBlackboard.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Techs.hpp"
#include "GameCore/Player/Trade.hpp"
#include "GameCore/PromiseTypes.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/Effects/DiplomacyConvertCity.hpp"
#include "GameEffects/Effects/DiplomacyCulturalId.hpp"
#include "GameEffects/Effects/DiplomacyTension.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/DiplomacyEspionage.cpp.h"

// Linux XP2 RVA 0x2366e50
bool GameEffects::Effects::DiplomacyEspionage::SupportsRemove() const {
    return false;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2366ca0
bool DiplomacyEspionage::HasNewIncursions(GameCore::PlayerTypes otherPlayer, uint sinceTurn) const {
    const auto owner = GetOwner();
    const GameCore::PlayerTypes ownerPlayer = owner->GetID();
    const auto & diplomacy = GameCore::Context::Globals::GetPlayer(ownerPlayer).GetDiplomacy();
    return diplomacy.GetIncursionsSince(otherPlayer, GameCore::PromiseTypes::PROMISE_DONT_SPY_ON_ME,
                                        sinceTurn, nullptr) > 0;
}

// Linux XP2 RVA 0x2366cf0
bool DiplomacyEspionage::CanSendStatement(GameCore::PlayerTypes otherPlayer, int modifierId) {
    const int currentTurn = GameCore::Context::Globals::GetGame()->GetCurrentGameTurn();
    const unsigned int messageSentTurn = GetOwner()->GetDiplomacy().GetBlackboard().Get<unsigned int>(
        modifierId, MESSAGE_SENT_TURN, static_cast<int>(otherPlayer));
    if (!GetOwner()->IsHuman() && GetOwner()->GetDiplomacy().HasMet(otherPlayer) &&
        (!messageSentTurn || currentTurn - static_cast<int>(messageSentTurn) > GetMessageThrottleTurns()) &&
        HasNewIncursions(otherPlayer, messageSentTurn))
        return true;
    return false;
}

// Linux XP2 RVA 0x2366db0
bool DiplomacyEspionage::Apply(const GameEffects::PlayerReference & object, int modifierId) {
    const GameCore::PlayerTypes otherPlayer = object->GetID();
    const auto owner = GetOwner();
    const GameCore::PlayerTypes ownerPlayer = owner->GetID();
    const auto & diplomacy = GameCore::Context::Globals::GetPlayer(ownerPlayer).GetDiplomacy();
    if (diplomacy.GetIncursionsSince(otherPlayer, GameCore::PromiseTypes::PROMISE_DONT_SPY_ON_ME,
                                     0, nullptr) > 0) {
        AccumulateExtraValue(m_ModifierPerTransgression, otherPlayer);
        DiplomacySimpleEffect::Apply(object, modifierId);
        DiplomacySimpleEffect::Remove(object, modifierId);
    }
    return true;
}

// Linux XP2 RVA 0x2366bf0
const char * DiplomacyEspionage::GetTypeName() { return "EFFECT_DIPLOMACY_ESPIONAGE"; }

// Linux XP2 RVA 0x2366c00
void DiplomacyEspionage::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x24340f0
const char * DiplomacyEspionage::GetEffectNameTextKey(GameCore::PlayerTypes) const {
    return "LOC_TOOLTIP_SAMPLE_DIPLOMACY_ESPIONAGE";
}

// Linux XP2 RVA 0x2366e40
bool DiplomacyEspionage::Remove(const GameEffects::PlayerReference & object, int modifierId) { return true; }

// Linux XP2 RVA 0x2366c10
bool DiplomacyEspionage::DiplomacySimpleEffect_Initialize(const GameEffects::EffectParameters & parameters) {
    const ArgumentProcessor args(parameters);
    m_ModifierPerTransgression = args.GetNumericValue("ModifierPerTransgression", -5).AsInt();
    return true;
}


// Linux XP2 RVA 0x2366e60
void DiplomacyEspionage::PushTextArguments(LocalizedString& str, int modifierId, ModifierObjectReference subject) const {
    DiplomacySimpleEffect::PushTextArguments(str, modifierId, subject);
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/DiplomacyEspionage.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyEspionage>> autoregDiplomacyEspionage;
}
