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
        int difference = target - active;
        do {
            manager.SetVolcanoActive(false);
        } while (--difference != 0);
    } else if (target < active) {
        int difference = active - target;
        do {
            manager.SetVolcanoInactive(false);
        } while (--difference != 0);
    }
    return true;
}

// Linux XP2 RVA 0x23cc7d0
bool ActivateVolcanoes::Remove(GameEffects::GameReference object) { return false; }

} // namespace GameEffects::Effects
