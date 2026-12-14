#pragma once

#include "xp2/types.hpp"
#include "GameCore/Cache/Map/Player/Visibility/Instance.hpp"
#include "c6/geometry.hpp"
#include <memory>
#include <vector>

namespace GameCore::Cache::Map::Player::Visibility {

// Linux XP2 RVA 0x27c40f0 (implicit destructor)
class Manager {
public:
    using PlayerVisibilityPtr = std::unique_ptr<Instance>;
    using PlayerVisibilityInstanceVector = std::vector<PlayerVisibilityPtr>;

    // XP2 declaration 0x2722790
    bool IsValid(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x27227d0
    GameCore::Cache::Map::Player::Visibility::Instance & EditVisibility(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x2722830
    const GameCore::Cache::Map::Player::Visibility::Instance & GetVisibility(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x27f5310
    unsigned int GetHiddenVisibilityLayerIndex(GameCore::HiddenVisibilityTypes eType) const;
    Manager();
    void Initialize(unsigned int uiPlotCount, unsigned int uiGridWidth);
    void Destroy();
protected:
    // XP2 declaration 0x27f5700
    const int * GetPlayerToIndex() const;
public:
    // XP2 declaration 0x27f5710
    void Initialize(const GameCore::Map::Player::Visibility::Manager & kManager, bool bInitailizeChildObjects);
    // XP2 declaration 0x27f5950
    void InitializePlayer(GameCore::PlayerTypes ePlayer, bool bInitailizeChildObjects);
    // XP2 declaration 0x27f5ab0
    void UninitializePlayer(GameCore::PlayerTypes ePlayer);
    void Uninitialize();
    // XP2 declaration 0x27f5b10
    void Update(const GameCore::Map::Player::Visibility::Manager & kManager, bool bUpdateChildObjects);
    // XP2 declaration 0x27f5bb0
    GameCore::ImprovementTypes GetRevealedImprovementType(GameCore::PlayerTypes ePlayer, int iPlotIndex) const;
    // XP2 declaration 0x27f5bf0
    GameCore::ResourceTypes GetRevealedResourceType(GameCore::PlayerTypes ePlayer, int iPlotIndex) const;
    // XP2 declaration 0x27f5c30
    GameCore::RouteTypes GetRevealedRouteType(GameCore::PlayerTypes ePlayer, int iPlotIndex) const;
    // XP2 declaration 0x27f5c70
    bool IsVisibleToAnyHuman(int iPlotIndex) const;
    // XP2 declaration 0x27f5d00
    bool IsVisibleToAnyPlayer(int iPlotIndex) const;
    // XP2 declaration 0x27f5d80
    bool IsVisibleToNonOwner(const GameCore::Cache::Unit::Instance * pkUnit) const;
    // XP2 declaration 0x27f5e00
    unsigned int GetLayerCount() const;
    // XP2 declaration 0x27f5e20
    unsigned int GetLayerIndexID(unsigned int uiIndex) const;
    static GameCore::Cache::Map::Player::Visibility::Manager & GetInstance();
    bool IsValid(int iX, int iY) const;
    bool IsValid(c6::PlotCoord kLocation) const;
    bool IsValid(unsigned int uiPlotIndex) const;
    // XP2 declaration 0x2c91f30
    bool IsVisibleToAnyHuman(int iX, int iY) const;
    // XP2 declaration 0x2c91f50
    bool IsVisibleToAnyPlayer(int iX, int iY) const;
private:
    bool m_bIsInitialized;  // 0x0
    unsigned int m_uiPlayerCount;  // 0x4
    PlayerVisibilityInstanceVector m_aAllocatedPlayerVisibility;  // 0x8
    PlayerVisibilityPtr m_pkNoVisibility;  // 0x20
    PlayerVisibilityPtr m_pkAllVisibility;  // 0x28
    unsigned int m_uiGridWidth;  // 0x30
    unsigned int m_uiGridHeight;  // 0x34
    unsigned int m_uiPlotCount;  // 0x38
    unsigned int m_iRevealedImprovementTypeLayerIndex;  // 0x3c
    unsigned int m_iRevealedResourceTypeLayerIndex;  // 0x40
    unsigned int m_iRevealedRouteTypeLayerIndex;  // 0x44
    unsigned int m_aHiddenTypeToLayerIndex[1];  // 0x48
    unsigned int m_aHiddenTypeToLayerID[1];  // 0x4c
};

static_assert(sizeof(Manager) == 80);

} // namespace GameCore::Cache::Map::Player::Visibility
