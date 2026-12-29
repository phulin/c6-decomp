#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Effects_ActivateVolcanoes.h"

#include <cassert>
#include <cstring>

int main() {
    GameCore::HashID hash(2871u);
    assert(hash.IsValid());
    assert(static_cast<uint>(hash) == 2871u);
    hash.SetInvalid();
    assert(!hash.IsValid());
    assert(static_cast<uint>(hash) == UINT32_MAX);

    const GameCore::Map::SparseComponentIDGridEntry entry(0xabcdu, nullptr);
    assert(entry.GetID() == 0xabcdu);
    assert(entry.GetGrid() == nullptr);

    assert(std::strcmp(GameEffects::Effects::ActivateVolcanoes::GetTypeName(),
                       "EFFECT_ACTIVATE_VOLCANOES") == 0);
}
