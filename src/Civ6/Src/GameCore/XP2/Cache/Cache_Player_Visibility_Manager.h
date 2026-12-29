#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Cache::Map::Player::Visibility { class Instance; }
namespace GameCore::Cache::Unit { class Instance; }
namespace GameCore::Map::Player::Visibility { class Manager; }
namespace GameCore { struct PlotCoord; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameCore::Cache::Map::Player::Visibility {

class Manager {
    using PlayerVisibilityPtr = std::unique_ptr<GameCore::Cache::Map::Player::Visibility::Instance, std::default_delete<GameCore::Cache::Map::Player::Visibility::Instance> >;
    using PlayerVisibilityInstanceVector = std::vector<std::unique_ptr<GameCore::Cache::Map::Player::Visibility::Instance, std::default_delete<GameCore::Cache::Map::Player::Visibility::Instance> >, std::allocator<std::unique_ptr<GameCore::Cache::Map::Player::Visibility::Instance, std::default_delete<GameCore::Cache::Map::Player::Visibility::Instance> > > >;
protected:
    bool m_bIsInitialized;
    uint m_uiPlayerCount;
    GameCore::Cache::Map::Player::Visibility::Manager::PlayerVisibilityInstanceVector m_aAllocatedPlayerVisibility;
    GameCore::Cache::Map::Player::Visibility::Manager::PlayerVisibilityPtr m_pkNoVisibility;
    GameCore::Cache::Map::Player::Visibility::Manager::PlayerVisibilityPtr m_pkAllVisibility;
    uint m_uiGridWidth;
    uint m_uiGridHeight;
    uint m_uiPlotCount;
    uint m_iRevealedImprovementTypeLayerIndex;
    uint m_iRevealedResourceTypeLayerIndex;
    uint m_iRevealedRouteTypeLayerIndex;
    uint m_aHiddenTypeToLayerIndex[1];
    uint m_aHiddenTypeToLayerID[1];
public:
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
    bool IsVisibleToAnyHuman(const GameCore::PlotCoord &) const;
    // XP2 declaration 0x2c91f30
    bool IsVisibleToAnyHuman(int iX, int iY) const;
    // XP2 declaration 0x27f5d00
    bool IsVisibleToAnyPlayer(int iPlotIndex) const;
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
};

// Linux XP2 RVA 0x27227d0
inline Instance& Manager::EditVisibility(GameCore::PlayerTypes ePlayer) {
    if (ePlayer != PlayerTypes::NO_PLAYER) {
        if (ePlayer == PlayerTypes::OBSERVER_ID) return *m_pkAllVisibility;
        const int player = static_cast<int>(ePlayer);
        if (GetPlayerToIndex()[player] == -1) return *m_pkNoVisibility;
        return *m_aAllocatedPlayerVisibility[GetPlayerToIndex()[player]];
    }
    return *m_pkNoVisibility;
}

// Linux XP2 RVA 0x2722830
inline const Instance& Manager::GetVisibility(GameCore::PlayerTypes ePlayer) const {
    if (ePlayer != PlayerTypes::NO_PLAYER) {
        if (ePlayer == PlayerTypes::OBSERVER_ID) return *m_pkAllVisibility;
        const int player = static_cast<int>(ePlayer);
        if (GetPlayerToIndex()[player] == -1) return *m_pkNoVisibility;
        return *m_aAllocatedPlayerVisibility[GetPlayerToIndex()[player]];
    }
    return *m_pkNoVisibility;
}

inline bool Manager::IsValid(int iX, int iY) const {
    return unsigned(iX) < m_uiGridWidth && unsigned(iY) < m_uiGridHeight;
}
}
namespace GameCore::Cache::Map::Player::Visibility {
inline bool Manager::IsValid(uint uiPlotIndex) const {
    return uiPlotIndex < m_uiGridWidth * m_uiGridHeight;
}
}
namespace GameCore::Cache::Map::Player::Visibility {
inline bool Manager::IsValid(GameCore::PlotCoord kLocation) const {
    return unsigned(kLocation.x) < m_uiGridWidth && unsigned(kLocation.y) < m_uiGridHeight;
}
}
namespace GameCore::Cache::Map::Player::Visibility {
inline bool Manager::IsValid(GameCore::PlayerTypes ePlayer) const {
    return unsigned(ePlayer) < 64 && GetPlayerToIndex()[int(ePlayer)] != -1;
}
}
namespace GameCore::Cache::Map::Player::Visibility {
inline bool Manager::IsVisibleToAnyHuman(int iX, int iY) const {
    return IsVisibleToAnyHuman(iX + (iY * m_uiGridWidth));
}
}
namespace GameCore::Cache::Map::Player::Visibility {
inline bool Manager::IsVisibleToAnyPlayer(int iX, int iY) const {
    return IsVisibleToAnyPlayer(iX + (iY * m_uiGridWidth));
}
}

#ifdef _MSC_VER
namespace GameCore::Cache {

inline uint Map::Player::Visibility::Manager::GetHiddenVisibilityLayerIndex(HiddenVisibilityTypes type) const {
    return m_aHiddenTypeToLayerIndex[static_cast<int>(type)];
}

} // namespace GameCore::Cache
#endif
