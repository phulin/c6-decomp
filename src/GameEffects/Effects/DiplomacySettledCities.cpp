#include "GameEffects/Effects/DiplomacySettledCities.hpp"
#include "FixedPointT.inl"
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
#include "Localization/Functions.hpp"
#include "Localization/String.hpp"
#include "au/GameEffects/Effects/DiplomacySettledCities.cpp.h"
#include <cstdlib>

// Linux XP2 RVA 0x2367c10
bool GameEffects::Effects::DiplomacySettledCities::SupportsRemove() const {
    return false;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2367940
bool DiplomacySettledCities::DiplomacySimpleEffect_Initialize(const GameEffects::EffectParameters & parameters) {
    const ArgumentProcessor args(parameters);
    m_Penalty = args.GetNumericValue("Penalty", 3).AsInt();
    m_IncludeCapital = args.GetBooleanValue("IncludeCapital", false);
    m_Range = std::abs(args.GetNumericValue("Range", 8).AsInt());
    return true;
}

// Linux XP2 RVA 0x2367a50
bool DiplomacySettledCities::HasNewIncursions(GameCore::PlayerTypes otherPlayer, uint sinceTurn) const {
    const GameCore::PlayerTypes owner = GetOwner()->GetID();
    const int count = GameCore::Context::Globals::GetPlayer(owner).GetDiplomacy().GetIncursionsSince(
        otherPlayer, GameCore::PromiseTypes::PROMISE_DONT_SETTLE_NEAR_ME, sinceTurn, nullptr);
    return count > 0;
}

// Linux XP2 RVA 0x2367aa0
bool DiplomacySettledCities::CanSendStatement(GameCore::PlayerTypes otherPlayer, int modifierId) {
    const int currentTurn = GameCore::Context::Globals::GetGame()->GetCurrentGameTurn();
    const int gameStartTurn = GameCore::Context::Globals::GetGame()->GetGameStartTurn();
    const uint messageSentTurn = GetOwner()->GetDiplomacy().GetBlackboard().Get<uint>(
        modifierId, MESSAGE_SENT_TURN, static_cast<int>(otherPlayer));
    if (!GetOwner()->IsHuman() && GetOwner()->GetDiplomacy().HasMet(otherPlayer) &&
        (!messageSentTurn || currentTurn - static_cast<int>(messageSentTurn) > GetMessageThrottleTurns()) &&
        currentTurn != gameStartTurn && HasNewIncursions(otherPlayer, messageSentTurn))
        return true;
    return false;
}

// Linux XP2 RVA 0x2367b80
bool DiplomacySettledCities::Apply(const GameEffects::PlayerReference & object, int modifierId) {
    const GameCore::PlayerTypes owner = GetOwner()->GetID();
    const GameCore::PlayerTypes otherPlayer = object->GetID();
    const int count = GameCore::Context::Globals::GetPlayer(owner).GetDiplomacy().GetIncursionsSince(
        otherPlayer, GameCore::PromiseTypes::PROMISE_DONT_SETTLE_NEAR_ME, 0, nullptr);
    int modifierValue = 0;
    if (count > 0)
        modifierValue = -count * m_Penalty;
    SetModifierValue(modifierValue);
    DiplomacySimpleEffect::Apply(object, modifierId);
    return true;
}

// Linux XP2 RVA 0x2367920
const char * DiplomacySettledCities::GetTypeName() { return "EFFECT_DIPLOMACY_SETTLED_CITIES"; }

// Linux XP2 RVA 0x2367930
void DiplomacySettledCities::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2434210
const char * DiplomacySettledCities::GetEffectNameTextKey(GameCore::PlayerTypes) const {
    return "LOC_TOOLTIP_SAMPLE_DIPLOMACY_SETTLED_CITIES";
}

// Linux XP2 RVA 0x2367c00
bool DiplomacySettledCities::Remove(const GameEffects::PlayerReference & object, int modifierId) { return true; }


// Linux XP2 RVA 0x2367c20
void DiplomacySettledCities::PushTextArguments(LocalizedString& str, int modifierId, ModifierObjectReference subject) const {
    DiplomacySimpleEffect::PushTextArguments(str, modifierId, subject);
    str << m_IncludeCapital << static_cast<int>(m_Penalty);
    str.NameArgument(str.GetArgumentCount() - 1, "IncludesCapital");
    str.NameArgument(str.GetArgumentCount(), "Penalty");
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/DiplomacySettledCities.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacySettledCities>> autoregDiplomacySettledCities;
}
