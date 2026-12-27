#include "FixedPointT.inl"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/Effects/ActivateVolcanoes.hpp"
#include "FixedPointT.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Map/Feature/Manager.hpp"
#include "GameCore/Game/RandomEvents.hpp"
#include "GameCore/Map/Terrain/Builder.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/ActivateVolcanoes.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23cc680
const char * ActivateVolcanoes::GetTypeName() { return "EFFECT_ACTIVATE_VOLCANOES"; }

// Linux XP2 RVA 0x23cc690
void ActivateVolcanoes::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23cc6a0
bool ActivateVolcanoes::Initialize(const GameEffects::EffectParameters & parameters) {
    GameEffects::ArgumentProcessor args(parameters);
    m_Percentage = args.GetNumericValue("PercentageActive", 100).AsInt();
    return true;
}

// Linux XP2 RVA 0x23cc730
bool ActivateVolcanoes::Apply(GameEffects::GameReference) {
    GameCore::Map::Feature::Manager & manager = GameCore::Map::Feature::Manager::Edit();
    int volcanoes = manager.GetNumNormalVolcanoes(false);
    int active = manager.GetNumActiveVolcanoes();
    int target = volcanoes * m_Percentage / 100;
    if (target > active) {
        for (int i = active; i < target; ++i) {
            manager.SetVolcanoActive(false);
        }
    } else if (target < active) {
        for (int i = target; i < active; ++i) {
            manager.SetVolcanoInactive(false);
        }
    }
    return true;
}

// Linux XP2 RVA 0x23cc7d0
bool ActivateVolcanoes::Remove(GameEffects::GameReference object) { return false; }

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/ActivateVolcanoes.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::ActivateVolcanoes>> autoregActivateVolcanoes;
}
