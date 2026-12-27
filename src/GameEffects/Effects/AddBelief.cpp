#include "FixedPointT.inl"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Religion.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/IPlayerInterface.hpp"
#include "GameEffects/Effects/AddBelief.hpp"
#include "FixedPointT.hpp"
#include "GameCore/Map/Terrain/Builder.hpp"
#include "GameCore/Unit/Operations/FoundReligion.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/AddBelief.cpp.h"

// Linux XP2 RVA 0x23439d0
bool GameEffects::Effects::AddBelief::SupportsRemove() const {
    return false;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23438c0
const char * AddBelief::GetTypeName() { return "EFFECT_ADD_BELIEF"; }

// Linux XP2 RVA 0x23438d0
void AddBelief::GetTypeInfo(GameEffects::TypeInfo & info) {
    info.CommonName("AddBelief");
    info.Description("Awards an extra belief to a player's religion");
    info.SubjectInterface<GameEffects::IPlayerInterface>();
    info.GameCapability("CAPABILITY_RELIGION");
}

// Linux XP2 RVA 0x2343910
bool AddBelief::Initialize(const GameEffects::EffectParameters & parameters) {
    GameEffects::ArgumentProcessor args(parameters);
    m_iAmount = args.GetNumericValue("Amount", 1).AsInt();
    return true;
}

// Linux XP2 RVA 0x23439c0
bool AddBelief::Remove(GameEffects::PlayerReference object) { return false; }

// Linux XP2 RVA 0x23439a0
bool AddBelief::Apply(GameEffects::PlayerReference object) {
    object->EditReligion().ChangeNumBeliefsEarned(m_iAmount);
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AddBelief.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AddBelief>> autoregAddBelief;
}
