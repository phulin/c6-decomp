#include "GameEffects/Effects/AllDistrictsCultureBomb.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Player/Culture.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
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

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AllDistrictsCultureBomb.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AllDistrictsCultureBomb>> autoregAllDistrictsCultureBomb;
}
