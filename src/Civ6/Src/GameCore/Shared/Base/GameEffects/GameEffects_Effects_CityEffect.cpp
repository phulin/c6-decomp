#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_CityEffect.h"
#include "au/GameEffects/Effects/CityEffect.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x235ebc0
bool CityEffect::Remove(GameEffects::CityReference city) { return false; }

// Linux XP2 RVA 0x235eb40
bool CityEffect::Apply(const GameEffects::ModifierObjectReference & object, int) {
    auto* subject = object->QueryInterface<ICityInterface>();
    auto* target = subject ? subject->EditCity() : nullptr;
    if (target) return Apply(target);
    return false;
}

// Linux XP2 RVA 0x235eb80
bool CityEffect::Remove(const GameEffects::ModifierObjectReference & object, int) {
    auto* subject = object->QueryInterface<ICityInterface>();
    auto* target = subject ? subject->EditCity() : nullptr;
    if (target) return Remove(target);
    return false;
}

} // namespace GameEffects::Effects
