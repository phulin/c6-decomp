#include "GameEffects/Effects/AddPlayerProjectAvailability.hpp"
#include "GameCore/City/BuildQueue.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Feature.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definition/Project.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/IndexList.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Unit/Operations/Pillage.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/AddPlayerProjectAvailability.cpp.h"

// Linux XP2 RVA 0x2344150
bool GameEffects::Effects::AddPlayerProjectAvailability::SupportsRemove() const {
    return true;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2344080
const char * AddPlayerProjectAvailability::GetTypeName() { return "EFFECT_ADD_PLAYER_PROJECT_AVAILABILITY"; }

// Linux XP2 RVA 0x2344090
void AddPlayerProjectAvailability::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23440a0
bool AddPlayerProjectAvailability::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_ProjectType = GameCore::ProjectTypes(
        args.GetDefinitionIndex("ProjectType", GameCore::Definitions::GetProjectDefinitions(), UINT32_MAX));
    return true;
}

// Linux XP2 RVA 0x2344110
bool AddPlayerProjectAvailability::Apply(GameEffects::PlayerReference object) {
    object->AddSpecialAllowedProject(m_ProjectType);
    return true;
}

// Linux XP2 RVA 0x2344130
bool AddPlayerProjectAvailability::Remove(GameEffects::PlayerReference object) {
    object->RemoveSpecialAllowedProject(m_ProjectType);
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AddPlayerProjectAvailability.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AddPlayerProjectAvailability>> autoregAddPlayerProjectAvailability;
}
