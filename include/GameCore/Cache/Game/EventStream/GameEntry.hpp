#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Cache/Game/Instance.hpp"
#include "Data/TypedVariant.hpp"

namespace GameCore::Cache::Game::EventStream {

class GameEntry {
public:
    // XP2 declaration 0x274fdf0
    GameEntry();
    // XP2 declaration 0x2751150
    ~GameEntry();
private:
    GameCore::Cache::Game::Instance::Values m_kValues;  // 0x0
    ::Data::TypedVariantMap m_kProperties;  // 0x10
};

} // namespace GameCore::Cache::Game::EventStream
