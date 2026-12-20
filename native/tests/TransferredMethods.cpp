#include "GameCore/HashID.hpp"
#include "GameCore/Map/SparseComponentIDGridEntry.hpp"
#include "GameEffects/Effects/ActivateVolcanoes.hpp"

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
