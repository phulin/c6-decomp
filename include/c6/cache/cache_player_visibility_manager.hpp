#pragma once

#if 0 // XP2 scaffold
// GameCore::Cache::Map::Player::Visibility::Manager
namespace GameCore::Cache::Map::Player::Visibility {
class Manager {
public:
    // XP2 declaration 0x27c40f0
    ~Manager();
    // XP2 declaration 0x27f5660
    Manager();
    // XP2 declaration 0x27f5680
    void Initialize(uint uiPlotCount, uint uiGridWidth);
    // XP2 declaration 0x27f56a0
    void Destroy();
    // XP2 declaration 0x27f5710
    void Initialize(const GameCore::Map::Player::Visibility::Manager & kManager, bool bInitailizeChildObjects);
    // XP2 declaration 0x27f5b00
    void Uninitialize();
    // XP2 declaration 0x27f5b10
    void Update(const GameCore::Map::Player::Visibility::Manager & kManager, bool bUpdateChildObjects);
    // XP2 declaration 0x27f5950
    void InitializePlayer(GameCore::PlayerTypes ePlayer, bool bInitailizeChildObjects);
    // XP2 declaration 0x27f5ab0
    void UninitializePlayer(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x2722830
    const GameCore::Cache::Map::Player::Visibility::Instance & GetVisibility(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x2722790
    bool IsValid(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x2c91eb0
    bool IsValid(int iX, int iY) const;
    // XP2 declaration 0x2c91ee0
    bool IsValid(GameCore::PlotCoord kLocation) const;
    // XP2 declaration 0x2c91f10
    bool IsValid(uint uiPlotIndex) const;
    // XP2 declaration 0x27f5bb0
    GameCore::ImprovementTypes GetRevealedImprovementType(GameCore::PlayerTypes ePlayer, int iPlotIndex) const;
    // XP2 declaration 0x27f5bf0
    GameCore::ResourceTypes GetRevealedResourceType(GameCore::PlayerTypes ePlayer, int iPlotIndex) const;
    // XP2 declaration 0x27f5c30
    GameCore::RouteTypes GetRevealedRouteType(GameCore::PlayerTypes ePlayer, int iPlotIndex) const;
    // XP2 declaration 0x27f5c70
    bool IsVisibleToAnyHuman(int iPlotIndex) const;
    // No separate body
    bool IsVisibleToAnyHuman(const GameCore::PlotCoord &) const;
    // XP2 declaration 0x2c91f30
    bool IsVisibleToAnyHuman(int iX, int iY) const;
    // XP2 declaration 0x27f5d00
    bool IsVisibleToAnyPlayer(int iPlotIndex) const;
    // No separate body
    bool IsVisibleToAnyPlayer(const GameCore::PlotCoord &) const;
    // XP2 declaration 0x2c91f50
    bool IsVisibleToAnyPlayer(int iX, int iY) const;
    // XP2 declaration 0x27f5d80
    bool IsVisibleToNonOwner(const GameCore::Cache::Unit::Instance * pkUnit) const;
    // XP2 declaration 0x27f5e00
    uint GetLayerCount() const;
    // XP2 declaration 0x27f5e20
    uint GetLayerIndexID(uint uiIndex) const;
    // XP2 declaration 0x27f5310
    uint GetHiddenVisibilityLayerIndex(GameCore::HiddenVisibilityTypes eType) const;
    // XP2 declaration 0x27227d0
    GameCore::Cache::Map::Player::Visibility::Instance & EditVisibility(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x27f5e40
    static GameCore::Cache::Map::Player::Visibility::Manager & GetInstance();
protected:
    // XP2 declaration 0x27f5700
    const int * GetPlayerToIndex() const;
    bool m_bIsInitialized;  // offset 0x0
    uint m_uiPlayerCount;  // offset 0x4
private:
    using PlayerVisibilityPtr = std::__1::unique_ptr<GameCore::Cache::Map::Player::Visibility::Instance, std::__1::default_delete<GameCore::Cache::Map::Player::Visibility::Instance> >;
    using PlayerVisibilityInstanceVector = std::__1::vector<std::__1::unique_ptr<GameCore::Cache::Map::Player::Visibility::Instance, std::__1::default_delete<GameCore::Cache::Map::Player::Visibility::Instance> >, std::__1::allocator<std::__1::unique_ptr<GameCore::Cache::Map::Player::Visibility::Instance, std::__1::default_delete<GameCore::Cache::Map::Player::Visibility::Instance> > > >;
protected:
    GameCore::Cache::Map::Player::Visibility::Manager::PlayerVisibilityInstanceVector m_aAllocatedPlayerVisibility;  // offset 0x8
    GameCore::Cache::Map::Player::Visibility::Manager::PlayerVisibilityPtr m_pkNoVisibility;  // offset 0x20
    GameCore::Cache::Map::Player::Visibility::Manager::PlayerVisibilityPtr m_pkAllVisibility;  // offset 0x28
    uint m_uiGridWidth;  // offset 0x30
    uint m_uiGridHeight;  // offset 0x34
    uint m_uiPlotCount;  // offset 0x38
    uint m_iRevealedImprovementTypeLayerIndex;  // offset 0x3c
    uint m_iRevealedResourceTypeLayerIndex;  // offset 0x40
    uint m_iRevealedRouteTypeLayerIndex;  // offset 0x44
    uint m_aHiddenTypeToLayerIndex[1];  // offset 0x48
    uint m_aHiddenTypeToLayerID[1];  // offset 0x4c
};
}
#endif // XP2 scaffold
