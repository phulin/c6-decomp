#include "FixedPointT.inl"
#include "GameCore/Player/Instance.hpp"
#include "GameEffects/Effects/AdjustPlayerJointWarPlunder.hpp"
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
#include "au/GameEffects/Effects/AdjustPlayerJointWarPlunder.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x234f260
const char * AdjustPlayerJointWarPlunder::GetTypeName() { return "EFFECT_ADJUST_PLAYER_JOINTWAR_PLUNDER"; }

// Linux XP2 RVA 0x234f270
void AdjustPlayerJointWarPlunder::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x234f280
bool AdjustPlayerJointWarPlunder::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Multiplier = args.GetNumericValue("Multiplier", 0).AsInt();
    return true;
}

// Linux XP2 RVA 0x234f300
bool AdjustPlayerJointWarPlunder::Apply(GameEffects::PlayerReference object) {
    object->EditDiplomacy().ChangeJointWarPlunderMultiplier(m_Multiplier);
    return true;
}

// Linux XP2 RVA 0x234f320
bool AdjustPlayerJointWarPlunder::Remove(GameEffects::PlayerReference object) {
    object->EditDiplomacy().ChangeJointWarPlunderMultiplier(static_cast<int>(0u - m_Multiplier));
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustPlayerJointWarPlunder.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerJointWarPlunder>> autoregAdjustPlayerJointWarPlunder;
}
