#pragma once

#include "xp2/types.hpp"
#include "Data/typed_variant.hpp"
#include "GameCore/Player/Reflection/Variants1.hpp"

namespace GameCore::Cache::Player::EventStream {

// Implicit special members.
// Linux XP2 RVA 0x27d2e40 0x27d2ef0 0x27d3c30 0x27d4770
class PlayerEntry {
public:
    GameCore::PlayerTypes m_ePlayer;  // 0x0
    GameCore::Player::Reflection::Variants1 m_kVariants;  // 0x8
    ::Data::TypedVariantMap m_kProperties;  // 0x50
};

} // namespace GameCore::Cache::Player::EventStream
