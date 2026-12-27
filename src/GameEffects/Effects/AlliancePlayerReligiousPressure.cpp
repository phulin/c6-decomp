#include "FixedPointT.inl"
#include "GameEffects/Effects/AlliancePlayerReligiousPressure.hpp"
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
#include "au/GameEffects/Effects/AlliancePlayerReligiousPressure.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23aa4b0
const char * AlliancePlayerReligiousPressure::GetTypeName() { return "EFFECT_ALLIANCE_PRESSURE_FROM_NO_ALLY_RELIGION"; }

// Linux XP2 RVA 0x23aa4c0
void AlliancePlayerReligiousPressure::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23aa4d0
bool AlliancePlayerReligiousPressure::Initialize(const GameEffects::EffectParameters & parameters) {
    m_Owner = parameters.Owner;
    ArgumentProcessor args(parameters);
    m_Amount = args.GetNumericValue("Amount", 0).AsInt();
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AlliancePlayerReligiousPressure.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AlliancePlayerReligiousPressure>> autoregAlliancePlayerReligiousPressure;
}
