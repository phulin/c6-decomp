#pragma once

#include "xp2/types.hpp"
#include "Data/typed_variant.hpp"

namespace GameCore::Cache::Player::EventStream {

class PlayerEntry {
public:
    // XP2 declaration 0x27d2e40
    PlayerEntry();
    // XP2 declaration 0x27d2ef0
    ~PlayerEntry();
    // XP2 declaration 0x27d3c30
    PlayerEntry(GameCore::Cache::Player::EventStream::PlayerEntry &&);
    // XP2 declaration 0x27d4770
    PlayerEntry(const GameCore::Cache::Player::EventStream::PlayerEntry &);
private:
    GameCore::PlayerTypes m_ePlayer;  // 0x0
    xp2::Type<"GameCore::Player::Reflection::Variants1"> m_kVariants;  // 0x8
    ::Data::TypedVariantMap m_kProperties;  // 0x50
};

} // namespace GameCore::Cache::Player::EventStream
