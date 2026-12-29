#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_Diplomacy_SettledCities.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civilization.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticAction.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticVisibilitySource.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement_Warning.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_DiplomacyBlackboard.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Trade.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_Diplomacy_ConvertCity.h"
#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Effects_DiplomacyCulturalId.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Effects_Diplomacy_Tension.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "Reconstruction/src/Localization/Functions.hpp"
#include "Reconstruction/inc/Localization/String.hpp"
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
    return DiplomacySimpleEffect::Apply(object, modifierId);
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

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacySettledCities>> autoregDiplomacySettledCities;
}
