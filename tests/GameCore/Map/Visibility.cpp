#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"

#include <cassert>
#include <type_traits>
#include <utility>

int main() {
    using namespace GameCore::Map::Player::Visibility;
    using Layer = std::remove_reference_t<decltype(std::declval<Instance&>().AddLayer(COMBINED, 0))>;
    Layer layer(17, 3);
    layer.Initialize(0, 5);
    assert(!layer.IsInitialized());
    layer.Initialize(10, 5);
    assert(layer.IsInitialized() && layer.GetSize() == 10);
    for (unsigned i = 0; i < layer.GetSize(); ++i) assert(layer.GetCount(i) == 0);

    layer.Clear(-2);
    layer.Initialize(10, 2);
    assert(layer.GetCount(9) == -2);
    Layer moved(std::move(layer));
    assert(!layer.IsInitialized() && layer.GetSize() == 0);
    assert(moved.m_id == 17 && moved.GetIndex() == 3);
    assert(moved.GetSize() == 10 && moved.GetCount(9) == -2);

    moved.Initialize(6, 3);
    assert(moved.GetSize() == 6 && moved.GetCount(5) == 0);
    moved.Destroy();
    assert(!moved.IsInitialized() && moved.GetSize() == 0);
    moved.Destroy();
    assert(!moved.IsInitialized());
}
