#include "GameCore/Player/Diplomacy.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/Effects/AdjustPlayerNoOccupationPenalties.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/AdjustPlayerNoOccupationPenalties.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x234f500
const char * AdjustPlayerNoOccupationPenalties::GetTypeName() { return "EFFECT_ADJUST_PLAYER_NO_OCCUPATION_PENALTIES"; }

// Linux XP2 RVA 0x234f510
void AdjustPlayerNoOccupationPenalties::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x234f520
bool AdjustPlayerNoOccupationPenalties::Initialize(const GameEffects::EffectParameters & parameters) {
    GameEffects::ArgumentProcessor args(parameters);
    m_bNoPenalties = args.GetBooleanValue("NoPenalties", true);
    return true;
}

// Linux XP2 RVA 0x234f590
bool AdjustPlayerNoOccupationPenalties::Apply(GameEffects::PlayerReference object) {
    object->EditDiplomacy().SetNoOccupationPenalties(m_bNoPenalties);
    return true;
}

// Linux XP2 RVA 0x234f5b0
bool AdjustPlayerNoOccupationPenalties::Remove(GameEffects::PlayerReference object) {
    object->EditDiplomacy().SetNoOccupationPenalties(!m_bNoPenalties);
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustPlayerNoOccupationPenalties.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerNoOccupationPenalties>> autoregAdjustPlayerNoOccupationPenalties;
}
