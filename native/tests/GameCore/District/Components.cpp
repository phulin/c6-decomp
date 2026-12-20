#include "GameCore/District/Combat.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/ParentPtr.inl"

#include <cassert>
#include <memory>
#include <type_traits>

int main() {
    using namespace GameCore::District;
    Combat combat;
    // The generated standard-layout class has the parent as its first member.
    static_assert(std::is_standard_layout<Combat>::value);
    const auto& parent = *reinterpret_cast<const GameCore::ParentPtr<Instance>*>(&combat);
    assert(parent.IsNULL());

    // Initialize only stores the pointer. No district state is accessed here.
    std::allocator<Instance> allocator;
    auto* storage = allocator.allocate(1);
    combat.Initialize(storage);
    assert(parent.get() == storage);
    combat.Initialize(nullptr);
    assert(parent.IsNULL());
    allocator.deallocate(storage, 1);
}
