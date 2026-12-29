#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_PlayerEffect.h"
#include "au/GameEffects/Effects/PlayerEffect.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2370e40
bool PlayerEffect::Remove(GameEffects::PlayerReference player) { return false; }

// Linux XP2 RVA 0x2370dc0
bool PlayerEffect::Apply(const GameEffects::ModifierObjectReference & object, int) {
    auto* subject = object->QueryInterface<IPlayerInterface>();
    auto* target = subject ? subject->EditPlayer() : nullptr;
    if (target) return Apply(target);
    return false;
}

// Linux XP2 RVA 0x2370e00
bool PlayerEffect::Remove(const GameEffects::ModifierObjectReference & object, int) {
    auto* subject = object->QueryInterface<IPlayerInterface>();
    auto* target = subject ? subject->EditPlayer() : nullptr;
    if (target) return Remove(target);
    return false;
}

} // namespace GameEffects::Effects
