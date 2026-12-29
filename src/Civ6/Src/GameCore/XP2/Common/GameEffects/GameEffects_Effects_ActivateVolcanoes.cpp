#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Effects_ActivateVolcanoes.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Feature_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_RandomEvents.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Terrain_Builder.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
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
        for (int i = target; active > i; ++i) {
            manager.SetVolcanoInactive(false);
        }
    }
    return true;
}

// Linux XP2 RVA 0x23cc7d0
bool ActivateVolcanoes::Remove(GameEffects::GameReference object) { return false; }

} // namespace GameEffects::Effects

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::ActivateVolcanoes>> autoregActivateVolcanoes;
}
