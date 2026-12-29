#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_UnitEffect.h"
#include "au/GameEffects/Effects/UnitEffect.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2371c60
bool UnitEffect::Remove(GameEffects::UnitReference unit) { return false; }

// Linux XP2 RVA 0x2371be0
bool UnitEffect::Apply(const GameEffects::ModifierObjectReference & object, int) {
    auto* subject = object->QueryInterface<IUnitInterface>();
    auto* target = subject ? subject->EditUnit() : nullptr;
    if (target) return Apply(target);
    return false;
}

// Linux XP2 RVA 0x2371c20
bool UnitEffect::Remove(const GameEffects::ModifierObjectReference & object, int) {
    auto* subject = object->QueryInterface<IUnitInterface>();
    auto* target = subject ? subject->EditUnit() : nullptr;
    if (target) return Remove(target);
    return false;
}

} // namespace GameEffects::Effects
