#pragma once

#include "Reconstruction/inc/Libraries.hpp"

class AutoVariableString;
namespace GameCore::Map::Player::Visibility { class Instance; }
namespace GameCore::Player { class ComponentID; }
namespace GameCore { struct PlotCoord; }
namespace GameCore::Unit { class Instance; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Types.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameCore::Map::Player::Visibility { class Manager; }
namespace Serialization {
Serialization::OStream & operator<<(Serialization::OStream &, const GameCore::Map::Player::Visibility::Manager &);
Serialization::IStream & operator>>(Serialization::IStream &, GameCore::Map::Player::Visibility::Manager &);
}

namespace GameCore::Map::Player::Visibility {

class Manager {
    friend ::Serialization::OStream & ::Serialization::operator<<(::Serialization::OStream &, const GameCore::Map::Player::Visibility::Manager &);
    friend ::Serialization::IStream & ::Serialization::operator>>(::Serialization::IStream &, GameCore::Map::Player::Visibility::Manager &);
    using PlayerVisibilityPtr = std::unique_ptr<GameCore::Map::Player::Visibility::Instance, std::default_delete<GameCore::Map::Player::Visibility::Instance> >;
    using PlayerVisibilityInstanceVector = std::vector<std::unique_ptr<GameCore::Map::Player::Visibility::Instance, std::default_delete<GameCore::Map::Player::Visibility::Instance> >, std::allocator<std::unique_ptr<GameCore::Map::Player::Visibility::Instance, std::default_delete<GameCore::Map::Player::Visibility::Instance> > > >;
protected:
    uint m_uiPlayerCount;
    const int * m_pPlayerToIndex;
    uint m_uiGridWidth;
    uint m_uiGridHeight;
    uint m_iRevealedImprovementTypeLayerIndex;
    uint m_iRevealedResourceTypeLayerIndex;
    uint m_iRevealedRouteTypeLayerIndex;
    uint m_aHiddenTypeToLayerID[1];
    bool m_bWrapX;
    bool m_bWrapY;
    bool m_bIsInitialized;
    bool m_bDisabledVisibilityUpdateMessages;
    GameCore::Map::Player::Visibility::Manager::PlayerVisibilityInstanceVector m_aAllocatedPlayerVisibility;
    GameCore::Map::Player::Visibility::Manager::PlayerVisibilityPtr m_pkNoVisibility;
    GameCore::Map::Player::Visibility::Manager::PlayerVisibilityPtr m_pkAllVisibility;
public:
    // XP2 declaration 0x2bc14d0
    Manager();
    // XP2 declaration 0x2bc1510
    ~Manager();
    // XP2 declaration 0x2bc1570
    void Initialize(uint uiGridWidth, uint uiGridHeight, bool bWrapX, bool bWrapY);
    // XP2 declaration 0x2bc1800
    void Destroy();
    bool IsInitialized() const;
    // XP2 declaration 0x2bc1650
    void InitializePlayer(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x2bc18c0
    const GameCore::Map::Player::Visibility::Instance & GetVisibility(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x2bc1960
    GameCore::Map::Player::Visibility::Instance & EditVisibility(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x2bc0fd0
    const GameCore::Map::Player::Visibility::Instance & GetVisibilityByIndex(uint uiIndex) const;
    // XP2 declaration 0x2bc5210
    const GameCore::Map::Player::Visibility::Instance & GetNoVisibilityInstance() const;
    // XP2 declaration 0x2bc5230
    const GameCore::Map::Player::Visibility::Instance & GetAllVisibilityInstance() const;
    // XP2 declaration 0x27227b0
    bool IsValid(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x2c91ea0
    bool IsValid(int iX, int iY) const;
    // XP2 declaration 0x2c91ec0
    bool IsValid(GameCore::PlotCoord kLocation) const;
    // XP2 declaration 0x2c91f00
    bool IsValid(uint uiPlotIndex) const;
    // XP2 declaration 0x2bc30f0
    GameCore::Map::Player::Visibility::VisibilityChangeResult ChangeVisibilityCount(GameCore::PlayerTypes ePlayer, int iPlotIndex, int iChange, GameCore::HiddenVisibilityTypes eCanSeeHiddenType, bool bInformExplorationTracking, bool bAlwaysSeeHidden, int iSourceCenter, int iSightRange, GameCore::Player::ComponentID kOperator);
    // XP2 declaration 0x2bc1880
    GameCore::ImprovementTypes GetRevealedImprovementType(GameCore::PlayerTypes ePlayer, int iPlotIndex) const;
    // XP2 declaration 0x2bc1910
    bool SetRevealedImprovementType(GameCore::PlayerTypes ePlayer, int iPlotIndex, GameCore::ImprovementTypes eNewValue);
    // XP2 declaration 0x2bc1990
    GameCore::ResourceTypes GetRevealedResourceType(GameCore::PlayerTypes ePlayer, int iPlotIndex) const;
    // XP2 declaration 0x2bc19d0
    bool SetRevealedResourceType(GameCore::PlayerTypes ePlayer, int iPlotIndex, GameCore::ResourceTypes eNewValue);
    // XP2 declaration 0x2bc1a20
    GameCore::RouteTypes GetRevealedRouteType(GameCore::PlayerTypes ePlayer, int iPlotIndex) const;
    // XP2 declaration 0x2bc1a60
    bool SetRevealedRouteType(GameCore::PlayerTypes ePlayer, int iPlotIndex, GameCore::RouteTypes eNewType);
    // XP2 declaration 0x2bc4e10
    bool IsVisibleToAnyHuman(int iPlotIndex) const;
    // XP2 declaration 0x2da30f0
    bool IsVisibleToAnyHuman(const GameCore::PlotCoord & kLocation) const;
    // XP2 declaration 0x2c91f20
    bool IsVisibleToAnyHuman(int iX, int iY) const;
    // XP2 declaration 0x2bc4ea0
    bool IsVisibleToAnyPlayer(int iPlotIndex) const;
    bool IsVisibleToAnyPlayer(const GameCore::PlotCoord &) const;
    // XP2 declaration 0x2c91f40
    bool IsVisibleToAnyPlayer(int iX, int iY) const;
    // XP2 declaration 0x2bc4f20
    bool IsVisibleToPlayerOfCivLevel(int iPlotIndex, GameCore::CivilizationLevelTypes eLevel) const;
    bool IsVisibleToPlayerOfCivLevel(const GameCore::PlotCoord &, GameCore::CivilizationLevelTypes) const;
    bool IsVisibleToPlayerOfCivLevel(int, int, GameCore::CivilizationLevelTypes) const;
    // XP2 declaration 0x2bc4ff0
    bool IsVisibleToNonOwner(const GameCore::Unit::Instance * pkUnit) const;
    // XP2 declaration 0x29fb8c0
    bool DisableVisibilityUpdateMessages(bool bState);
    // XP2 declaration 0x26b0d00
    bool AreVisibilityUpdateMessagesDisabled() const;
    // XP2 declaration 0x2bc5070
    uint GetLayerCount() const;
    // XP2 declaration 0x2bc5090
    uint GetLayerIndexID(uint uiIndex) const;
    // XP2 declaration 0x28e04d0
    uint GetHiddenVisibilityLayerID(GameCore::HiddenVisibilityTypes eType) const;
    // XP2 declaration 0x2bc1ab0
    void RefreshVisibility(GameCore::PlayerTypes ePlayer, int iPlotIndex, GameCore::RevealedState eVisState, const GameCore::Map::Player::Visibility::VisibilityMask eVisibilityMask);
    // XP2 declaration 0x2bc50b0
    void ChangeRadiusVisibilityCount(GameCore::PlayerTypes ePlayer, int iCenterIndex, int iRadius, int iVisibilityChange);
    // XP2 declaration 0x2bc5170
    void RevealAllPlots(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x2bc36f0
    const GameCore::Map::Player::Visibility::SharedVisibilityPlayerCount & GetOutgoingVisibility(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x2bc3f90
    bool AddOutgoingVisibility(GameCore::PlayerTypes eFromPlayer, GameCore::PlayerTypes eToPlayer);
    // XP2 declaration 0x2bc43c0
    bool RemoveOutgoingVisibility(GameCore::PlayerTypes eFromPlayer, GameCore::PlayerTypes eToPlayer);
    // XP2 declaration 0x2bc4670
    void RecalculateOutgoingVisibility();
    // XP2 declaration 0x2bc48b0
    const GameCore::Map::Player::Visibility::SharedVisibilityPlayerCount & GetOutgoingVisibilityBlockers(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x2bc4950
    bool AddOutgoingVisibilityBlocker(GameCore::PlayerTypes eFromPlayer, GameCore::PlayerTypes eToPlayer);
    // XP2 declaration 0x2bc4ae0
    bool RemoveOutgoingVisibilityBlocker(GameCore::PlayerTypes eFromPlayer, GameCore::PlayerTypes eToPlayer);
    // XP2 declaration 0x27f5e60
    uint GetPlayerCount() const;
    // XP2 declaration 0x2bc1430
    AutoVariableString toString() const;
    // XP2 declaration 0x2bc5250
    static GameCore::Map::Player::Visibility::Manager & GetInstance();
protected:
    // XP2 declaration 0x2bc3790
    void ViewPlotContents(GameCore::PlayerTypes eOwner, int iPlotIndex, int iRevealedFromPlotIndex, bool bFirstRevealForOwner, GameCore::RevealedState eRevealedState, GameCore::Player::ComponentID kViewingObject);
    // XP2 declaration 0x2bc3030
    bool SetGroupRevealed(GameCore::Map::Player::Visibility::VisibilityGroup eGroup, GameCore::PlayerTypes ePlayer, int iPlotIndex, bool bNewValue);
    // XP2 declaration 0x2bc3080
    bool ChangeGroupHiddenVisibilityCount(GameCore::Map::Player::Visibility::VisibilityGroup eGroup, GameCore::PlayerTypes ePlayer, int iPlotIndex, GameCore::HiddenVisibilityTypes eHiddenType, int iChange);
    // XP2 declaration 0x2bc1060
    bool InitializeIndex(int iPlayerIndex, GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x2bc1180
    void InitializeCachedValues();
    // XP2 declaration 0x2bc13d0
    void Validate();
    // XP2 declaration 0x2bc1170
    GameCore::Map::Player::Visibility::Instance & EditVisibilityByIndex(uint uiIndex);
    // XP2 declaration 0x2bc5220
    GameCore::Map::Player::Visibility::Instance & EditNoVisibilityInstance();
    // XP2 declaration 0x2bc5240
    GameCore::Map::Player::Visibility::Instance & EditAllVisibilityInstance();
};

} // namespace GameCore::Map::Player::Visibility

namespace GameCore::Map {
inline bool Player::Visibility::Manager::AreVisibilityUpdateMessagesDisabled() const {
    return m_bDisabledVisibilityUpdateMessages;
}
}
namespace GameCore::Map {
inline uint Player::Visibility::Manager::GetHiddenVisibilityLayerID(GameCore::HiddenVisibilityTypes eType) const {
    return m_aHiddenTypeToLayerID[static_cast<int>(eType)];
}
}
namespace GameCore::Map {
inline uint Player::Visibility::Manager::GetPlayerCount() const {
    return m_uiPlayerCount;
}
}

#include "CivTech/Libs/Types/Types_Vector.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Continent.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"

namespace GameCore::Map {
inline const GameCore::Map::Player::Visibility::Instance & Player::Visibility::Manager::GetNoVisibilityInstance() const {
    return *m_pkNoVisibility;
}
}
namespace GameCore::Map {
inline bool Player::Visibility::Manager::IsValid(GameCore::PlayerTypes ePlayer) const {
    const auto index = static_cast<uint>(ePlayer);
    const bool hasIndex = m_pPlayerToIndex != nullptr;
    return index < 64 && hasIndex && m_pPlayerToIndex[static_cast<int>(ePlayer)] != -1;
}
}
namespace GameCore::Map {
inline bool Player::Visibility::Manager::IsValid(int iX, int iY) const {
    return static_cast<uint>(iX) < m_uiGridWidth && static_cast<uint>(iY) < m_uiGridHeight;
}
}
namespace GameCore::Map {
inline bool Player::Visibility::Manager::IsValid(GameCore::PlotCoord kLocation) const {
    return static_cast<uint>(kLocation.x) < m_uiGridWidth && static_cast<uint>(kLocation.y) < m_uiGridHeight;
}
}
namespace GameCore::Map {
inline bool Player::Visibility::Manager::IsValid(uint uiPlotIndex) const {
    return uiPlotIndex < m_uiGridWidth * m_uiGridHeight;
}
}
namespace GameCore::Map {
inline GameCore::Map::Player::Visibility::Instance & Player::Visibility::Manager::EditNoVisibilityInstance() {
    return *m_pkNoVisibility;
}
}
namespace GameCore::Map {
inline GameCore::Map::Player::Visibility::Instance & Player::Visibility::Manager::EditAllVisibilityInstance() {
    return *m_pkAllVisibility;
}
}

namespace GameCore::Map {
inline bool Player::Visibility::Manager::IsVisibleToAnyHuman(int iX, int iY) const {
    return IsVisibleToAnyHuman(iX + iY * m_uiGridWidth);
}
}
namespace GameCore::Map {
inline bool Player::Visibility::Manager::IsVisibleToAnyPlayer(int iX, int iY) const {
    return IsVisibleToAnyPlayer(iX + iY * m_uiGridWidth);
}
}
namespace GameCore::Map {
inline bool Player::Visibility::Manager::IsVisibleToAnyHuman(const GameCore::PlotCoord & kLocation) const {
    return IsVisibleToAnyHuman(kLocation.x + kLocation.y * m_uiGridWidth);
}
}

namespace GameCore::Map {

// Linux XP2 RVA 0x29fb8c0
inline bool Player::Visibility::Manager::DisableVisibilityUpdateMessages(bool bState) {
    const bool previous = m_bDisabledVisibilityUpdateMessages;
    m_bDisabledVisibilityUpdateMessages = bState;
    return previous;
}

} // namespace GameCore::Map
