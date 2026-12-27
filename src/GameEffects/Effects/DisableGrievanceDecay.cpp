#include "GameCore/Player/Instance.hpp"
#include "GameEffects/Effects/DisableGrievanceDecay.hpp"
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
#include "au/GameEffects/Effects/DisableGrievanceDecay.cpp.h"

// Linux XP2 RVA 0x23dc810
bool GameEffects::Effects::DisableGrievanceDecay::SupportsRemove() const {
    return true;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23dc710
const char * DisableGrievanceDecay::GetTypeName() { return "EFFECT_DISABLE_PLAYER_GRIEVANCE_DECAY"; }

// Linux XP2 RVA 0x23dc720
void DisableGrievanceDecay::GetTypeInfo(GameEffects::TypeInfo & info) {
    info.Argument("Disable")
        .ArgumentType("bool")
        .IsRequired();
}

// Linux XP2 RVA 0x23dc750
bool DisableGrievanceDecay::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Disable = args.GetBooleanValue("Disable", true);
    return true;
}

// Linux XP2 RVA 0x23dc7c0
bool DisableGrievanceDecay::Apply(GameEffects::PlayerReference object) {
    object->EditDiplomacy().SetGrievanceDecayDisabled(m_Disable);
    return true;
}

// Linux XP2 RVA 0x23dc7e0
bool DisableGrievanceDecay::Remove(GameEffects::PlayerReference object) {
    object->EditDiplomacy().SetGrievanceDecayDisabled(!m_Disable);
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/DisableGrievanceDecay.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::DisableGrievanceDecay>> autoregDisableGrievanceDecay;
}
