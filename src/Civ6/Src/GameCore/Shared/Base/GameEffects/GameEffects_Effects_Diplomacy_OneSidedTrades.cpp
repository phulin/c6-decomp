#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_Diplomacy_OneSidedTrades.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civilization.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticAction.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticVisibilitySource.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement_Warning.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_DiplomacyBlackboard.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Trade.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_Diplomacy_ConvertCity.h"
#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Effects_DiplomacyCulturalId.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Effects_Diplomacy_Tension.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "au/GameEffects/Effects/DiplomacyOneSidedTrades.cpp.h"

// Linux XP2 RVA 0x23678c0
bool GameEffects::Effects::DiplomacyOneSidedTrades::SupportsRemove() const {
    return false;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23677c0
bool DiplomacyOneSidedTrades::Apply(const GameEffects::PlayerReference& object, int modifierId) {
    const GameCore::PlayerTypes player = object->GetID();
    const int tradeValue = GameCore::Context::Globals::GetPlayer(player)
        .GetDiplomacy().GetBlackboard().GetOneSidedTradeValueTo(GetOwner()->GetID());

    if (tradeValue > 0 && m_TradeValuePerModifierPoint != 0) {
        const int currentValue = GetOwner()->GetDiplomacy().GetBlackboard()
            .GetDiplomaticModifierFrom(player, GameCore::DiplomaticVisibilityTypes::NO_VISIBILITY,
                                       modifierId).AsInt();
        const int modifierValue = tradeValue / m_TradeValuePerModifierPoint;
        const int remainingValue = GetMaxValue() - currentValue;
        SetModifierValue(remainingValue > modifierValue ? modifierValue : remainingValue);
        DiplomacySimpleEffect::Apply(object, modifierId);
        DiplomacySimpleEffect::Remove(object, modifierId);
    }

    return true;
}

// Linux XP2 RVA 0x2367710
const char * DiplomacyOneSidedTrades::GetTypeName() { return "EFFECT_DIPLOMACY_ONE_SIDED_TRADES"; }

// Linux XP2 RVA 0x2367720
void DiplomacyOneSidedTrades::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x24341e0
const char * DiplomacyOneSidedTrades::GetEffectNameTextKey(GameCore::PlayerTypes) const {
    return "LOC_TOOLTIP_SAMPLE_DIPLOMACY_ONE_SIDED_TRADES";
}

// Linux XP2 RVA 0x23678b0
bool DiplomacyOneSidedTrades::Remove(const GameEffects::PlayerReference & object, int modifierId) { return true; }

// Linux XP2 RVA 0x2367730
bool DiplomacyOneSidedTrades::DiplomacySimpleEffect_Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_TradeValuePerModifierPoint = args.GetNumericValue("TradeValuePerModifierPoint", 10).AsInt();
    return true;
}

// Linux XP2 RVA 0x23678d0
void DiplomacyOneSidedTrades::PushTextArguments(LocalizedString& str, int modifierId, ModifierObjectReference subject) const {
    DiplomacySimpleEffect::PushTextArguments(str, modifierId, subject);
}

} // namespace GameEffects::Effects

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyOneSidedTrades>> autoregDiplomacyOneSidedTrades;
}
