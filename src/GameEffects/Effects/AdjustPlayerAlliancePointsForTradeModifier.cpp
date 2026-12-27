#include "FixedPointT.inl"
#include "GameCore/Player/Instance.hpp"
#include "GameEffects/Effects/AdjustPlayerAlliancePointsForTradeModifier.hpp"
#include "GameCore/City/Culture.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Game/Eras.hpp"
#include "GameCore/Player/Culture.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/AdjustPlayerAlliancePointsForTradeModifier.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23a58c0
const char * AdjustPlayerAlliancePointsForTradeModifier::GetTypeName() { return "EFFECT_ADJUST_ALLIANCE_POINTS_FOR_TRADE_MODIFIER"; }

// Linux XP2 RVA 0x23a58d0
void AdjustPlayerAlliancePointsForTradeModifier::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23a58e0
bool AdjustPlayerAlliancePointsForTradeModifier::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_AlliancePoints = args.GetNumericValue("Amount", 0).AsInt();
    return true;
}

// Linux XP2 RVA 0x23a5960
bool AdjustPlayerAlliancePointsForTradeModifier::Apply(GameEffects::PlayerReference object) {
    object->EditDiplomacy().ChangeAlliancePointsForTradeModifier(m_AlliancePoints);
    return true;
}

// Linux XP2 RVA 0x23a5980
bool AdjustPlayerAlliancePointsForTradeModifier::Remove(GameEffects::PlayerReference object) {
    object->EditDiplomacy().ChangeAlliancePointsForTradeModifier(static_cast<int>(0u - m_AlliancePoints));
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustPlayerAlliancePointsForTradeModifier.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerAlliancePointsForTradeModifier>> autoregAdjustPlayerAlliancePointsForTradeModifier;
}
