#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Map::Player::Visibility {

class Manager {
protected:
    // XP2 declaration 0x2bc13d0
    void Validate();
public:
    // XP2 declaration 0x2bc1430
    // DWARF: AutoVariableString toString() const;
    xp2::Type<"AutoVariableString"> toString() const;
    // XP2 declaration 0x2bc14d0
    Manager();
    // XP2 declaration 0x2bc1510
    ~Manager();
    // XP2 declaration 0x2bc5210
    const GameCore::Map::Player::Visibility::Instance & GetNoVisibilityInstance() const;
protected:
    // XP2 declaration 0x2bc5220
    GameCore::Map::Player::Visibility::Instance & EditNoVisibilityInstance();
public:
    // XP2 declaration 0x2bc5230
    const GameCore::Map::Player::Visibility::Instance & GetAllVisibilityInstance() const;
protected:
    // XP2 declaration 0x2bc5240
    GameCore::Map::Player::Visibility::Instance & EditAllVisibilityInstance();
public:
    // XP2 declaration 0x2bc5250
    static GameCore::Map::Player::Visibility::Manager & GetInstance();
    // XP2 declaration 0x2c91ea0
    bool IsValid(int iX, int iY) const;
    // XP2 declaration 0x2c91ec0
    bool IsValid(GameCore::PlotCoord kLocation) const;
    // XP2 declaration 0x2c91f00
    bool IsValid(unsigned int uiPlotIndex) const;
private:
    unsigned int m_uiPlayerCount;  // 0x0
    const int * m_pPlayerToIndex;  // 0x8
    unsigned int m_uiGridWidth;  // 0x10
    unsigned int m_uiGridHeight;  // 0x14
    unsigned int m_iRevealedImprovementTypeLayerIndex;  // 0x18
    unsigned int m_iRevealedResourceTypeLayerIndex;  // 0x1c
    unsigned int m_iRevealedRouteTypeLayerIndex;  // 0x20
    xp2::Type<"uint[1]"> m_aHiddenTypeToLayerID;  // 0x24
    bool m_bWrapX;  // 0x28
    bool m_bWrapY;  // 0x29
    bool m_bIsInitialized;  // 0x2a
    bool m_bDisabledVisibilityUpdateMessages;  // 0x2b
    xp2::Type<"GameCore::Map::Player::Visibility::Manager::PlayerVisibilityInstanceVector"> m_aAllocatedPlayerVisibility;  // 0x30
    xp2::Type<"GameCore::Map::Player::Visibility::Manager::PlayerVisibilityPtr"> m_pkNoVisibility;  // 0x48
    xp2::Type<"GameCore::Map::Player::Visibility::Manager::PlayerVisibilityPtr"> m_pkAllVisibility;  // 0x50
};

} // namespace xp2::GameCore::Map::Player::Visibility
