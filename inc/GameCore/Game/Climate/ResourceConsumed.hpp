#pragma once

#include "Libraries.hpp"

class AutoVariableString;

#include "FixedPointT.hpp"
#include "GameCore/FixedPoint.hpp"
#include "GameCore/PlayerTypes.hpp"
#include "GameCore/ResourceTypes.hpp"

namespace GameCore::Game::Climate {

class ResourceConsumed {
public:
    GameCore::PlayerTypes m_ePlayer;
    GameCore::ResourceTypes m_eResource;
    GameCore::FixedPoint m_xAmount;
    GameCore::FixedPoint m_xLastTurnAmount;
    GameCore::FixedPoint m_xRawAmount;
    GameCore::FixedPoint m_xRawLastTurnAmount;
    // XP2 declaration 0x2974fe0
    AutoVariableString toString() const;
};

} // namespace GameCore::Game::Climate
