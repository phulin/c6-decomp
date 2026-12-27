#include "FixedPointT.inl"
#include "GameCore/Context/Globals.hpp"
#include "GameEffects/Effects/DiplomacyOneSidedTrades.hpp"
#include "GameCore/Definition/Civilization.hpp"
#include "GameCore/Definition/DiplomaticAction.hpp"
#include "GameCore/Definition/DiplomaticVisibilitySource.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Diplomacy/Manager.hpp"
#include "GameCore/Diplomacy/Statement/Warning.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/DiplomacyBlackboard.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Techs.hpp"
#include "GameCore/Player/Trade.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/Effects/DiplomacyConvertCity.hpp"
#include "GameEffects/Effects/DiplomacyCulturalId.hpp"
#include "GameEffects/Effects/DiplomacyTension.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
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

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/DiplomacyOneSidedTrades.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyOneSidedTrades>> autoregDiplomacyOneSidedTrades;
}
