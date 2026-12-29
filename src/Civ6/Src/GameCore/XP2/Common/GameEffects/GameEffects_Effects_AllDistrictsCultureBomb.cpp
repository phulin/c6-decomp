#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Effects_AllDistrictsCultureBomb.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "au/GameEffects/Effects/AllDistrictsCultureBomb.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23d8ac0
const char * AllDistrictsCultureBomb::GetTypeName() { return "EFFECT_ADJUST_ALL_DISTRICTS_CULTURE_BOMB"; }

// Linux XP2 RVA 0x23d8ad0
void AllDistrictsCultureBomb::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23d8ae0
bool AllDistrictsCultureBomb::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    return true;
}

// Linux XP2 RVA 0x23d8b00
bool AllDistrictsCultureBomb::Apply(GameEffects::PlayerReference object) {
    const auto & districts = GameCore::Definitions::GetDistrictDefinitions();
    auto it = districts.begin();
    const auto end = districts.end();
    while (it != end) {
        if (!(*it)->IsInternalOnly() && !(*it)->IsCityCenter()) {
            const auto districtType = GameCore::DistrictTypes((*it)->GetCollectionIndex());
            object->EditCulture().AddCultureBombTrigger(districtType, true);
        }
        ++it;
    }
    return true;
}

// Linux XP2 RVA 0x23d8b80
bool AllDistrictsCultureBomb::Remove(GameEffects::PlayerReference object) {
    const auto & districts = GameCore::Definitions::GetDistrictDefinitions();
    auto it = districts.begin();
    const auto end = districts.end();
    while (it != end) {
        if (!(*it)->IsInternalOnly() && !(*it)->IsCityCenter()) {
            const auto districtType = GameCore::DistrictTypes((*it)->GetCollectionIndex());
            object->EditCulture().RemoveCultureBombTrigger(districtType, true);
        }
        ++it;
    }
    return true;
}

} // namespace GameEffects::Effects

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AllDistrictsCultureBomb>> autoregAllDistrictsCultureBomb;
}
