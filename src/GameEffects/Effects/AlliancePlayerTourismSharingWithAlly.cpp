#include "FixedPointT.inl"
#include "GameEffects/Effects/AlliancePlayerTourismSharingWithAlly.hpp"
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
#include "au/GameEffects/Effects/AlliancePlayerTourismSharingWithAlly.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23aa910
const char * AlliancePlayerTourismSharingWithAlly::GetTypeName() { return "EFFECT_ALLIANCE_TOURISM_SHARING"; }

// Linux XP2 RVA 0x23aa920
void AlliancePlayerTourismSharingWithAlly::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23aa930
bool AlliancePlayerTourismSharingWithAlly::Initialize(const GameEffects::EffectParameters & parameters) {
    m_Owner = parameters.Owner;
    ArgumentProcessor args(parameters);
    m_Amount = args.GetNumericValue("Amount", 0).AsInt();
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AlliancePlayerTourismSharingWithAlly.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AlliancePlayerTourismSharingWithAlly>> autoregAlliancePlayerTourismSharingWithAlly;
}
