#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Game/Component/IInstance.hpp"

namespace xp2::GameCore::Game::Fallout {

class Manager : public GameCore::Game::Component::IInstance {
public:
    // XP2 declaration 0x29a9cc0
    void SendNotification(const GameCore::City::Instance * pkCity, const GameCore::PlotCoord & kLocation, GameCore::RandomEventTypes eEvent, int iTilesDamaged, int iPopLost, int iUnitsLost);
    // XP2 declaration 0x29aa2c0
    virtual bool RestoreVisualState(GameCore::Game::Component::VisualStateSequence eSequence);
    // XP2 declaration 0x29aa440
    virtual bool InitializeVisualState(GameCore::Game::Component::VisualStateSequence eSequence);
    // XP2 declaration 0x29aa510
    // DWARF: AutoVariableString toString() const;
    xp2::Type<"AutoVariableString"> toString() const;
private:
    unsigned int ms_uiComponentIndex;
    unsigned int ms_uiComponentID;
    xp2::Type<"FAutoArchiveClassContainer<GameCore::Game::Fallout::Manager>"> m_syncArchive;  // 0x18
    xp2::Type<"FAutoVariable<eastl::vector<GameCore::Game::Fallout::Instance, eastl::allocator>, GameCore::Game::Fallout::Manager>"> m_Plots;  // 0xb0
    xp2::Type<"FAutoVariable<int, GameCore::Game::Fallout::Manager>"> m_damageOverride;  // 0xe0
    GameCore::Game::Fallout::ReactorList m_aNuclearReactors;  // 0xf8
    xp2::Type<"GameCore::Message::Handle"> m_kMapInitializedSignal;  // 0x118
};

} // namespace xp2::GameCore::Game::Fallout
