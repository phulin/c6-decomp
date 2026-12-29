#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_GameEffect.h"
#include "au/GameEffects/Effects/GameEffect.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2369900
bool GameEffect::Remove(GameEffects::GameReference game) { return false; }

// Linux XP2 RVA 0x2369880
bool GameEffect::Apply(const GameEffects::ModifierObjectReference & object, int) {
    auto* subject = object->QueryInterface<IGameInterface>();
    auto* target = subject ? subject->EditGame() : nullptr;
    if (target) return Apply(target);
    return false;
}

// Linux XP2 RVA 0x23698c0
bool GameEffect::Remove(const GameEffects::ModifierObjectReference & object, int) {
    auto* subject = object->QueryInterface<IGameInterface>();
    auto* target = subject ? subject->EditGame() : nullptr;
    if (target) return Remove(target);
    return false;
}

} // namespace GameEffects::Effects
