#include "GameCore/Player/ComponentID.hpp"

#include <stdexcept>
#include <type_traits>

void component_ids() {
    using GameCore::Player::ComponentID;
    using GameCore::PlayerTypes;
    static_assert(sizeof(ComponentID) == 8 && alignof(ComponentID) == 8);
    static_assert(std::is_same_v<decltype(ComponentID{}.GetOwner()), PlayerTypes>);
    static_assert(std::is_same_v<decltype(ComponentID{}.GetType()), ComponentID::Type>);
    const ComponentID empty;
    if (empty.GetBits() != 0xffffffff0000ffffULL || empty.GetType() != ComponentID::UNDEFINED ||
        empty.GetID() != ComponentID::INVALID_ID || ComponentID(nullptr) != empty)
        throw std::runtime_error("default and null components");

    const ComponentID typed(PlayerTypes(0x18001), 0xfedcba98u, ComponentID::Type(0x1abcd));
    const ComponentID packed(0xfedcba98abcd8001ULL);
    if (typed != packed || packed.GetBits() != 0xfedcba98abcd8001ULL || packed.GetOwner() != PlayerTypes(-32767) ||
        packed.GetType() != ComponentID::Type(-21555) || packed.GetID() != 0xfedcba98u)
        throw std::runtime_error("component narrowing, packed order and signed fields");

    const ComponentID zero(std::uint64_t{0});
    const ComponentID highOwner(PlayerTypes(-1), 0, ComponentID::UNDEFINED);
    const ComponentID unit(PlayerTypes(0), 0, ComponentID::UNIT);
    if (!(zero < highOwner && highOwner < unit && unit < packed) || packed < packed || packed < zero)
        throw std::runtime_error("unsigned packed order includes all fields");

    ComponentID copied(typed), pointed(&typed), assigned;
    if (&(assigned = typed) != &assigned || &(assigned = assigned) != &assigned ||
        copied != typed || pointed != typed || assigned != typed)
        throw std::runtime_error("component value and pointer copies");
    copied.Reset();
    pointed.SetID(0);
    if (assigned != typed || !copied.IsInvalid() || copied.GetType() != typed.GetType() || pointed == typed)
        throw std::runtime_error("component copies own their fields");
}

// XP2 test 0x2d56260 ComponentID::toString
