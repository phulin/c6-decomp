#pragma once

#include "Libraries.hpp"

#include "Data/TypedVariantMap.hpp"
#include "GameCore/Player/Reflection/Variants1.hpp"
#include "GameCore/PlayerTypes.hpp"

namespace GameCore::Cache::Player::EventStream {

class PlayerEntry {
public:
    GameCore::PlayerTypes m_ePlayer;
    GameCore::Player::Reflection::Variants1 m_kVariants;
    ::Data::TypedVariantMap m_kProperties;
};

} // namespace GameCore::Cache::Player::EventStream
