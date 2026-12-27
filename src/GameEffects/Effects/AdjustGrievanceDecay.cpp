#include "FixedPointT.inl"
#include "GameCore/Player/Instance.hpp"
#include "GameEffects/Effects/AdjustGrievanceDecay.hpp"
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
#include "au/GameEffects/Effects/AdjustGrievanceDecay.cpp.h"

// Linux XP2 RVA 0x23d15d0
bool GameEffects::Effects::AdjustGrievanceDecay::SupportsRemove() const {
    return true;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23d14d0
const char * AdjustGrievanceDecay::GetTypeName() { return "EFFECT_ADJUST_PLAYER_GRIEVANCE_DECAY"; }

// Linux XP2 RVA 0x23d14e0
void AdjustGrievanceDecay::GetTypeInfo(GameEffects::TypeInfo & info) {
    info.Argument("Amount")
        .ArgumentType("int")
        .IsRequired();
}

// Linux XP2 RVA 0x23d1510
bool AdjustGrievanceDecay::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = args.GetNumericValue("Amount", 0).AsInt();
    return true;
}

// Linux XP2 RVA 0x23d1590
bool AdjustGrievanceDecay::Apply(GameEffects::PlayerReference object) {
    object->EditDiplomacy().ChangeGrievanceDecayModifier(m_Amount);
    return true;
}

// Linux XP2 RVA 0x23d15b0
bool AdjustGrievanceDecay::Remove(GameEffects::PlayerReference object) {
    object->EditDiplomacy().ChangeGrievanceDecayModifier(static_cast<int>(0u - m_Amount));
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustGrievanceDecay.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGrievanceDecay>> autoregAdjustGrievanceDecay;
}
