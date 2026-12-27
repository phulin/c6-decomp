#include "FixedPointT.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "GameEffects/Effects/AdjustPlayerSuzerainFavorByBonusType.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/EmergencyAlliance.hpp"
#include "GameCore/Definition/GovernmentSlot.hpp"
#include "GameCore/Definition/MinorCivBonus.hpp"
#include "GameCore/Definition/Policy.hpp"
#include "GameCore/Emergency/Manager.hpp"
#include "GameCore/Player/Culture.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameCore/Player/Treasury.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/AdjustPlayerSuzerainFavorByBonusType.cpp.h"

// Linux XP2 RVA 0x23d52d0
bool GameEffects::Effects::AdjustPlayerSuzerainFavorByBonusType::SupportsRemove() const {
    return true;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23d5190
const char * AdjustPlayerSuzerainFavorByBonusType::GetTypeName() { return "EFFECT_ADJUST_PLAYER_SUZERAIN_FAVOR_BY_BONUS_TYPE"; }

// Linux XP2 RVA 0x23d51a0
void AdjustPlayerSuzerainFavorByBonusType::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23d51b0
bool AdjustPlayerSuzerainFavorByBonusType::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_iAmount = args.GetNumericValue("Amount", 0).AsInt();
    m_eMinorCivType = GameCore::MinorCivBonusTypes(args.GetDefinitionIndex(
        "MinorCivBonusType", GameCore::Definitions::GetMinorCivBonusDefinitions(), UINT32_MAX));
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustPlayerSuzerainFavorByBonusType.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerSuzerainFavorByBonusType>> autoregAdjustPlayerSuzerainFavorByBonusType;
}
