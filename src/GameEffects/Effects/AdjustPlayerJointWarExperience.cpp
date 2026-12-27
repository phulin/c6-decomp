#include "FixedPointT.inl"
#include "GameCore/Player/Instance.hpp"
#include "GameEffects/Effects/AdjustPlayerJointWarExperience.hpp"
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
#include "au/GameEffects/Effects/AdjustPlayerJointWarExperience.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x234f180
const char * AdjustPlayerJointWarExperience::GetTypeName() { return "EFFECT_ADJUST_PLAYER_JOINTWAR_EXPERIENCE"; }

// Linux XP2 RVA 0x234f190
void AdjustPlayerJointWarExperience::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x234f1a0
bool AdjustPlayerJointWarExperience::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Range = args.GetNumericValue("Range", 0).AsInt();
    return true;
}

// Linux XP2 RVA 0x234f220
bool AdjustPlayerJointWarExperience::Apply(GameEffects::PlayerReference object) {
    object->EditDiplomacy().ChangeJointWarExperienceRange(m_Range);
    return true;
}

// Linux XP2 RVA 0x234f240
bool AdjustPlayerJointWarExperience::Remove(GameEffects::PlayerReference object) {
    object->EditDiplomacy().ChangeJointWarExperienceRange(static_cast<int>(0u - m_Range));
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustPlayerJointWarExperience.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerJointWarExperience>> autoregAdjustPlayerJointWarExperience;
}
