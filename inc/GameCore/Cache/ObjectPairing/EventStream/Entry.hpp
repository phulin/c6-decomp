#pragma once

#include "Libraries.hpp"

#include "GameCore/Player/ComponentID.hpp"
#include "uint.hpp"

namespace GameCore::Cache::ObjectPairing::EventStream {

class Entry {
public:
    uint eType;
    GameCore::Player::ComponentID m_kParent;
    GameCore::Player::ComponentID m_kChild;
};

} // namespace GameCore::Cache::ObjectPairing::EventStream
