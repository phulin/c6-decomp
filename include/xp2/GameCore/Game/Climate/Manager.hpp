#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Game/Component/IInstance.hpp"

namespace xp2::GameCore::Game::Climate {

class Manager : public GameCore::Game::Component::IInstance {
public:
    // XP2 declaration 0x296b120
    virtual bool RestoreVisualState(GameCore::Game::Component::VisualStateSequence eSequence);
    // XP2 declaration 0x29718e0
    bool IsFeatureValid(GameCore::Game::PossibleEvent & kEvent, GameCore::FeatureTypes eFeature) const;
    // XP2 declaration 0x29719e0
    String::Basic GetDirectionString(GameCore::DirectionTypes eDirection);
private:
    unsigned int ms_uiComponentIndex;
    unsigned int ms_uiComponentID;
    xp2::Type<"const uint"> GAME_CLIMATE;
    xp2::Type<"FAutoArchiveClassContainer<GameCore::Game::Climate::Manager>"> m_syncArchive;  // 0x18
    xp2::Type<"GameCore::Game::Climate::ClimateDataHandler"> m_kValues;  // 0xb0
};

} // namespace xp2::GameCore::Game::Climate
