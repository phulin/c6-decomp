#include "FixedPointT.inl"
#include "GameCore/Player/Instance.hpp"
#include "GameEffects/Effects/AdjustGrievanceGeneration.hpp"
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
#include "au/GameEffects/Effects/AdjustGrievanceGeneration.cpp.h"

// Linux XP2 RVA 0x23d16e0
bool GameEffects::Effects::AdjustGrievanceGeneration::SupportsRemove() const {
    return true;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23d15e0
const char * AdjustGrievanceGeneration::GetTypeName() { return "EFFECT_ADJUST_PLAYER_GRIEVANCE_GENERATION"; }

// Linux XP2 RVA 0x23d15f0
void AdjustGrievanceGeneration::GetTypeInfo(GameEffects::TypeInfo & info) {
    info.Argument("Amount")
        .ArgumentType("int")
        .IsRequired();
}

// Linux XP2 RVA 0x23d1620
bool AdjustGrievanceGeneration::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = args.GetNumericValue("Amount", 0).AsInt();
    return true;
}

// Linux XP2 RVA 0x23d16a0
bool AdjustGrievanceGeneration::Apply(GameEffects::PlayerReference object) {
    object->EditDiplomacy().ChangeGrievanceGenerationModifier(m_Amount);
    return true;
}

// Linux XP2 RVA 0x23d16c0
bool AdjustGrievanceGeneration::Remove(GameEffects::PlayerReference object) {
    object->EditDiplomacy().ChangeGrievanceGenerationModifier(static_cast<int>(0u - m_Amount));
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustGrievanceGeneration.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGrievanceGeneration>> autoregAdjustGrievanceGeneration;
}
