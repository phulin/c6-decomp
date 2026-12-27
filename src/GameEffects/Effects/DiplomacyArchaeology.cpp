#include "FixedPointT.inl"
#include "GameEffects/Effects/DiplomacyArchaeology.hpp"
#include "GameCore/Definition/Civilization.hpp"
#include "GameCore/Definition/DiplomaticAction.hpp"
#include "GameCore/Definition/DiplomaticVisibilitySource.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Diplomacy/Manager.hpp"
#include "GameCore/Diplomacy/Statement/Warning.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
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
#include "au/GameEffects/Effects/DiplomacyArchaeology.cpp.h"

// Linux XP2 RVA 0x2365e30
bool GameEffects::Effects::DiplomacyArchaeology::SupportsRemove() const {
    return false;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2365be0
const char * DiplomacyArchaeology::GetTypeName() { return "EFFECT_DIPLOMACY_ARCHAEOLOGY"; }

// Linux XP2 RVA 0x2365bf0
void DiplomacyArchaeology::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2434040
const char * DiplomacyArchaeology::GetEffectNameTextKey(GameCore::PlayerTypes) const {
    return "LOC_TOOLTIP_SAMPLE_DIPLOMACY_ARCHAEOLOGY";
}

// Linux XP2 RVA 0x2365e20
bool DiplomacyArchaeology::Remove(const GameEffects::PlayerReference & object, int modifierId) { return true; }

// Linux XP2 RVA 0x2365c00
bool DiplomacyArchaeology::DiplomacySimpleEffect_Initialize(const GameEffects::EffectParameters & parameters) {
    const ArgumentProcessor args(parameters);
    m_ModifierPerTransgression = args.GetNumericValue("ModifierPerTransgression", -5).AsInt();
    return true;
}

// Linux XP2 RVA 0x2365c90
bool DiplomacyArchaeology::HasNewIncursions(GameCore::PlayerTypes otherPlayer, uint sinceTurn) const {
    const GameCore::PlayerTypes owner = GetOwner()->GetID();
    const int count = GameCore::Context::Globals::GetPlayer(owner).GetDiplomacy().GetIncursionsSince(
        otherPlayer, GameCore::PromiseTypes::PROMISE_DONT_DIG_UP_MY_ARTIFACTS, sinceTurn, nullptr);
    return count > 0;
}

// Linux XP2 RVA 0x2365ce0
bool DiplomacyArchaeology::CanSendStatement(GameCore::PlayerTypes otherPlayer, int modifierId) {
    const int currentTurn = GameCore::Context::Globals::GetGame()->GetCurrentGameTurn();
    const int lastMessageTurn = GetOwner()->GetDiplomacy().GetBlackboard()
                                    .Get<unsigned int>(modifierId, MESSAGE_SENT_TURN,
                                                       static_cast<int>(otherPlayer));
    if (!GetOwner()->IsHuman() && GetOwner()->GetDiplomacy().HasMet(otherPlayer)) {
        if (lastMessageTurn && currentTurn - lastMessageTurn <= GetMessageThrottleTurns())
            return false;
        if (HasNewIncursions(otherPlayer, lastMessageTurn))
            return true;
    }
    return false;
}

// Linux XP2 RVA 0x2365da0
bool DiplomacyArchaeology::Apply(const GameEffects::PlayerReference & object, int modifierId) {
    const GameCore::PlayerTypes owner = GetOwner()->GetID();
    const GameCore::PlayerTypes otherPlayer = object->GetID();
    const int count = GameCore::Context::Globals::GetPlayer(owner).GetDiplomacy().GetIncursionsSince(
        otherPlayer, GameCore::PromiseTypes::PROMISE_DONT_DIG_UP_MY_ARTIFACTS, 0, nullptr);
    if (count > 0)
        SetModifierValue(count * m_ModifierPerTransgression);
    DiplomacySimpleEffect::Apply(object, modifierId);
    return true;
}


// Linux XP2 RVA 0x2365e40
void DiplomacyArchaeology::PushTextArguments(LocalizedString& str, int modifierId, ModifierObjectReference subject) const {
    DiplomacySimpleEffect::PushTextArguments(str, modifierId, subject);
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/DiplomacyArchaeology.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyArchaeology>> autoregDiplomacyArchaeology;
}
