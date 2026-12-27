#include "GameCore/Definition/DefinitionReferenceCollection.inl"
#include "FixedPointT.inl"
#include "GameCore/Definition/Resolution.inl"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/ResolutionEffect.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "GameEffects/Effects/AdjustPlayerFavorRefundForSuccessfulResolution.hpp"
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
#include "GameEffects/ArgumentProcessor.inl"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/AdjustPlayerFavorRefundForSuccessfulResolution.cpp.h"

// Linux XP2 RVA 0x23d3a20
bool GameEffects::Effects::AdjustPlayerFavorRefundForSuccessfulResolution::SupportsRemove() const {
    return true;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23d3820
const char * AdjustPlayerFavorRefundForSuccessfulResolution::GetTypeName() { return "EFFECT_ADJUST_PLAYER_FAVOR_REFUND_FOR_SUCCESSFUL_RESOLUTION"; }

// Linux XP2 RVA 0x23d3830
void AdjustPlayerFavorRefundForSuccessfulResolution::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23d3840
bool AdjustPlayerFavorRefundForSuccessfulResolution::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_eResolution = GameCore::ResolutionTypes(args.GetDefinitionIndex(
        "ResolutionType", GameCore::Definitions::GetResolutionDefinitions(), UINT32_MAX));
    m_iWhichEffect = args.GetNumericValue("WhichEffect", 0).AsInt();
    // The scan falls through to Percent even for an absent resolution or option.
    if (const auto* row = GameCore::Definitions::GetResolutionDefinitions().Find(unsigned(m_eResolution))) {
        for (const auto& effect : row->GetEffects())
            if (effect->GetWhichEffect() == m_iWhichEffect) break;
    }
    m_iPercent = args.GetNumericValue("Percent", 0).AsInt();
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustPlayerFavorRefundForSuccessfulResolution.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerFavorRefundForSuccessfulResolution>> autoregAdjustPlayerFavorRefundForSuccessfulResolution;
}
