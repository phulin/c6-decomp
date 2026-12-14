#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Cache::Game::EventStream {

class GameEntry {
public:
    // XP2 declaration 0x274fdf0
    GameEntry();
    // XP2 declaration 0x2751150
    ~GameEntry();
private:
    xp2::Type<"GameCore::Cache::Game::Instance::Values"> m_kValues;  // 0x0
    xp2::Type<"Data::TypedVariantMap"> m_kProperties;  // 0x10
};

} // namespace xp2::GameCore::Cache::Game::EventStream
