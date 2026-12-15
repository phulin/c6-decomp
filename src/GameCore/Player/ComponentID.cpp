#include "GameCore/Player/ComponentID.hpp"

namespace GameCore::Player {

// Linux XP2 RVA 0x1fd0e30
std::int32_t ComponentID::GetPlayer() const noexcept { return owner; }

// Linux XP2 RVA 0x1fe6b70
std::int32_t ComponentID::GetOwner() const noexcept { return owner; }

// Linux XP2 RVA 0x1fd1080
std::uint32_t ComponentID::GetID() const noexcept { return id; }

// Linux XP2 RVA 0x2724910
void ComponentID::SetOwner(std::int32_t player) noexcept { owner = static_cast<std::int16_t>(player); }

// Linux XP2 RVA 0x277c7f0
void ComponentID::SetPlayer(std::int32_t player) noexcept { owner = static_cast<std::int16_t>(player); }

// Linux XP2 RVA 0x2724930
void ComponentID::SetID(std::uint32_t value) noexcept { id = value; }

// Linux XP2 RVA 0x2724940
void ComponentID::SetType(std::int32_t kind) noexcept { type = static_cast<std::int16_t>(kind); }

// Linux XP2 RVA 0x2724990
void ComponentID::Set(std::int32_t player, std::uint32_t value) noexcept {
    owner = static_cast<std::int16_t>(player);
    id = value;
}

// Linux XP2 RVA 0x2c9b100
void ComponentID::Set(std::int32_t player, std::uint32_t value, std::int32_t kind) noexcept {
    owner = static_cast<std::int16_t>(player);
    type = static_cast<std::int16_t>(kind);
    id = value;
}

// Linux XP2 RVA 0x2003840
void ComponentID::Reset() noexcept {
    owner = -1;
    id = UINT32_MAX;
}

// Linux XP2 RVA 0x21a37d0
bool ComponentID::IsInvalid() const noexcept {
    return owner == -1 && id == UINT32_MAX;
}

// Linux XP2 RVA 0x208e9e0
bool ComponentID::IsValid() const {
    return owner != -1 && id != UINT32_MAX;
}

// Linux XP2 RVA 0x2006720
bool ComponentID::operator==(const ComponentID& rhs) const {
    return owner == rhs.owner && id == rhs.id && type == rhs.type;
}

// Linux XP2 RVA 0x1fe2480
bool ComponentID::operator!=(const ComponentID& rhs) const {
    return owner != rhs.owner || id != rhs.id || type != rhs.type;
}

// Linux XP2 RVA 0x2166b20
std::int32_t ComponentID::GetType() const noexcept { return type; }

// Linux XP2 RVA 0x1fe5c30
std::uint64_t ComponentID::GetBits() const noexcept {
    return (std::uint64_t{id} << 32) | (std::uint32_t{static_cast<std::uint16_t>(type)} << 16)
        | static_cast<std::uint16_t>(owner);
}

} // namespace GameCore::Player
