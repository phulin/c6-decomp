#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"

#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_Diplomacy_Archaeology.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civilization.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticAction.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticVisibilitySource.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"

#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"

#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Manager.h"

#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement_Warning.h"

#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.h"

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

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2365be0
const char * DiplomacyArchaeology::GetTypeName() { return "EFFECT_DIPLOMACY_ARCHAEOLOGY"; }

// Linux XP2 RVA 0x2365bf0
void DiplomacyArchaeology::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2365c00
bool DiplomacyArchaeology::DiplomacySimpleEffect_Initialize(const GameEffects::EffectParameters & parameters) {
    const ArgumentProcessor args(parameters);
    m_ModifierPerTransgression = args.GetNumericValue("ModifierPerTransgression", -5).AsInt();
    return true;
}

} // namespace GameEffects::Effects

namespace {

GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyArchaeology>> autoregDiplomacyArchaeology;

} // namespace

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2365c90
bool DiplomacyArchaeology::HasNewIncursions(GameCore::PlayerTypes otherPlayer, uint sinceTurn) const {
    const GameCore::PlayerTypes owner = GetOwner()->GetID();
    const int count = GameCore::Context::Globals::GetPlayer(owner).GetDiplomacy().GetIncursionsSince(
        otherPlayer, GameCore::PromiseTypes::PROMISE_DONT_DIG_UP_MY_ARTIFACTS, sinceTurn, nullptr);
    if (count > 0) return true;
    return false;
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
    return DiplomacySimpleEffect::Apply(object, modifierId);
}

// Linux XP2 RVA 0x2365e20
bool DiplomacyArchaeology::Remove(const GameEffects::PlayerReference & object, int modifierId) { return true; }

} // namespace GameEffects::Effects

// Linux XP2 RVA 0x2365e30
bool GameEffects::Effects::DiplomacyArchaeology::SupportsRemove() const {
    return false;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2365e40
void DiplomacyArchaeology::PushTextArguments(LocalizedString& str, int modifierId, ModifierObjectReference subject) const {
    DiplomacySimpleEffect::PushTextArguments(str, modifierId, subject);
}

} // namespace GameEffects::Effects
