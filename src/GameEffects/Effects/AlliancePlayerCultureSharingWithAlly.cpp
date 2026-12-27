#include "FixedPointT.inl"
#include "GameEffects/Effects/AlliancePlayerCultureSharingWithAlly.hpp"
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
#include "au/GameEffects/Effects/AlliancePlayerCultureSharingWithAlly.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23aa1d0
const char * AlliancePlayerCultureSharingWithAlly::GetTypeName() { return "EFFECT_ALLIANCE_CULTURE_SHARING"; }

// Linux XP2 RVA 0x23aa1e0
void AlliancePlayerCultureSharingWithAlly::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23aa1f0
bool AlliancePlayerCultureSharingWithAlly::Initialize(const GameEffects::EffectParameters & parameters) {
    m_Owner = parameters.Owner;
    ArgumentProcessor args(parameters);
    m_Amount = args.GetNumericValue("Amount", 0).AsInt();
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AlliancePlayerCultureSharingWithAlly.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AlliancePlayerCultureSharingWithAlly>> autoregAlliancePlayerCultureSharingWithAlly;
}
