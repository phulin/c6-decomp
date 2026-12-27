#include "FixedPointT.inl"
#include "GameEffects/Effects/AlliancePlayerEnvoyPointsPerAllyTributary.hpp"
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
#include "au/GameEffects/Effects/AlliancePlayerEnvoyPointsPerAllyTributary.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23aa340
const char * AlliancePlayerEnvoyPointsPerAllyTributary::GetTypeName() { return "EFFECT_ALLIANCE_ENVOY_POINTS_FROM_ALLY_TRIBUTARIES"; }

// Linux XP2 RVA 0x23aa350
void AlliancePlayerEnvoyPointsPerAllyTributary::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23aa360
bool AlliancePlayerEnvoyPointsPerAllyTributary::Initialize(const GameEffects::EffectParameters & parameters) {
    m_Owner = parameters.Owner;
    ArgumentProcessor args(parameters);
    m_Amount = args.GetNumericValue("Amount", 0).AsInt();
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AlliancePlayerEnvoyPointsPerAllyTributary.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AlliancePlayerEnvoyPointsPerAllyTributary>> autoregAlliancePlayerEnvoyPointsPerAllyTributary;
}
