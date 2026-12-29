#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Reconstruction/inc/GameCore/Player/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Visibility_Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
#include "Reconstruction/inc/GameCore/Map/Player/Visibility/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Visibility_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Visibility_Manager.parts/Manager.inl"
#include "Reconstruction/inc/GameCore/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_PlayerVisibility.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.parts/Instance.auto.inl"
#include "Reconstruction/src/GameCore/PlotCoordDefault.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordXY.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Visibility_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_Context.h"
#include "CivTech/Libs/Types/Types_GUID.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_PlayerVisibilityManager.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Visibility_Manager.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_IPlayerVisibility.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_Manager.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Manager.parts/VisibilityUpdates.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordOperations.inl"
#include "CivTech/Libs/Types/Types_BaseMath.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorAt.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorCapacity.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Interfaces.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_IPlayerVisibility.inl"
#include "Reconstruction/auto/Types/Functions.inl"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_PlayerVisibilityManager.inl"

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c91970
PlayerVisibilityManager::PlayerVisibilityManager(GameCore::Map::Player::Visibility::Manager * pkPlayerVisibilityManager)
    : m_pkPlayerVisibilityManager(pkPlayerVisibilityManager), m_pkCachePlayerVisibilityManager(nullptr), m_uiRefCount(1) {}

// Linux XP2 RVA 0x2c919b0
PlayerVisibilityManager::PlayerVisibilityManager(const GameCore::Cache::Map::Player::Visibility::Manager * pkPlayerVisibilityManager)
    : m_pkPlayerVisibilityManager(nullptr), m_pkCachePlayerVisibilityManager(pkPlayerVisibilityManager), m_uiRefCount(1) {}

// Linux XP2 RVA 0x2c91a60
void PlayerVisibilityManager::Destroy() {
    DecrementReference();
}

} // namespace GameCore::Exports

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c91950
void PlayerVisibilityManager::operator delete(void * p) {
    Context::Free(p);
}

// Linux XP2 RVA 0x2c91960
void * PlayerVisibilityManager::operator new(size_t bytes) {
    return Context::Allocate(bytes);
}

// Linux XP2 RVA 0x2c91a00
void * PlayerVisibilityManager::QueryInterface(::Types::GUID guidInterface) {
    if (guidInterface == Interfaces::ICvUnknown::GetInterfaceId() ||
        guidInterface == Interfaces::IPlayerVisibilityManager1::GetInterfaceId()) {
        IncrementReference();
        return static_cast<Interfaces::IPlayerVisibilityManager1*>(this);
    }
    return nullptr;
}

} // namespace GameCore::Exports

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c91d30
uint PlayerVisibilityManager::GetLayerCount() const {
    if (m_pkPlayerVisibilityManager) return m_pkPlayerVisibilityManager->GetLayerCount();
    return m_pkCachePlayerVisibilityManager->GetLayerCount();
}

// Linux XP2 RVA 0x2c91d50
uint PlayerVisibilityManager::GetLayerIndexID(uint uiIndex) const {
    if (m_pkPlayerVisibilityManager) return m_pkPlayerVisibilityManager->GetLayerIndexID(uiIndex);
    return m_pkCachePlayerVisibilityManager->GetLayerIndexID(uiIndex);
}

// Linux XP2 RVA 0x2c91bf0
bool PlayerVisibilityManager::IsVisibleToAnyHuman(int iX, int iY) const {
    if (m_pkPlayerVisibilityManager) return m_pkPlayerVisibilityManager->IsVisibleToAnyHuman(iX, iY);
    return m_pkCachePlayerVisibilityManager->IsVisibleToAnyHuman(iX, iY);
}

// Linux XP2 RVA 0x2c91c10
bool PlayerVisibilityManager::IsVisibleToAnyPlayer(int iX, int iY) const {
    if (m_pkPlayerVisibilityManager) return m_pkPlayerVisibilityManager->IsVisibleToAnyPlayer(iX, iY);
    return m_pkCachePlayerVisibilityManager->IsVisibleToAnyPlayer(iX, iY);
}

} // namespace GameCore::Exports

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c91dc0
int PlayerVisibilityManager::ChangeVisibilityCount(GameCore::PlayerTypes ePlayer, uint uiPlotIndex, int iDelta) {
    if (m_pkPlayerVisibilityManager) return static_cast<int>(m_pkPlayerVisibilityManager->ChangeVisibilityCount(ePlayer, uiPlotIndex, iDelta, static_cast<GameCore::HiddenVisibilityTypes>(-1), false, false, -1, 1, GameCore::Player::ComponentID()));
    return 0;
}

// Linux XP2 RVA 0x2c91d70
int PlayerVisibilityManager::GetLayerValue(GameCore::PlayerTypes ePlayer, uint uiPlotIndex, GameCore::VisibilityLayerTypes eLayer) const {
    return static_cast<int>((m_pkPlayerVisibilityManager ? m_pkPlayerVisibilityManager->GetVisibility(ePlayer).GetVisibilityCount(uiPlotIndex, static_cast<unsigned int>(eLayer)) : static_cast<GameCore::Map::Player::Visibility::Instance::Layer::EntryType>(m_pkCachePlayerVisibilityManager->GetVisibility(ePlayer).GetVisibilityCount(uiPlotIndex, static_cast<unsigned int>(eLayer)))));
}

// Linux XP2 RVA 0x2c91ba0
bool PlayerVisibilityManager::IsLayerVisible(GameCore::PlayerTypes ePlayer, int iX, int iY, GameCore::VisibilityLayerTypes eLayer) const {
    if (m_pkPlayerVisibilityManager) return m_pkPlayerVisibilityManager->GetVisibility(ePlayer).IsLayerVisible(iX, iY, static_cast<unsigned int>(eLayer));
    return m_pkCachePlayerVisibilityManager->GetVisibility(ePlayer).IsLayerVisible(iX, iY, static_cast<unsigned int>(eLayer));
}

// Linux XP2 RVA 0x2c91b00
bool PlayerVisibilityManager::IsRevealed(GameCore::PlayerTypes ePlayer, int iX, int iY) const {
    if (m_pkPlayerVisibilityManager) return m_pkPlayerVisibilityManager->GetVisibility(ePlayer).IsRevealed(iX, iY);
    return m_pkCachePlayerVisibilityManager->GetVisibility(ePlayer).IsRevealed(iX, iY);
}

// Linux XP2 RVA 0x2c91a90
bool PlayerVisibilityManager::IsValid(GameCore::PlotCoord kLocation) const {
    if (m_pkPlayerVisibilityManager) return m_pkPlayerVisibilityManager->IsValid(kLocation);
    return m_pkCachePlayerVisibilityManager->IsValid(kLocation);
}

// Linux XP2 RVA 0x2c91a70
bool PlayerVisibilityManager::IsValid(int iX, int iY) const {
    if (m_pkPlayerVisibilityManager) return m_pkPlayerVisibilityManager->IsValid(iX, iY);
    return m_pkCachePlayerVisibilityManager->IsValid(iX, iY);
}

// Linux XP2 RVA 0x2c91ae0
bool PlayerVisibilityManager::IsValid(uint uiPlotIndex) const {
    if (m_pkPlayerVisibilityManager) return m_pkPlayerVisibilityManager->IsValid(uiPlotIndex);
    return m_pkCachePlayerVisibilityManager->IsValid(uiPlotIndex);
}

// Linux XP2 RVA 0x2c91b50
bool PlayerVisibilityManager::IsVisible(GameCore::PlayerTypes ePlayer, int iX, int iY) const {
    if (m_pkPlayerVisibilityManager) return m_pkPlayerVisibilityManager->GetVisibility(ePlayer).IsVisible(iX, iY);
    return m_pkCachePlayerVisibilityManager->GetVisibility(ePlayer).IsVisible(iX, iY);
}

} // namespace GameCore::Exports

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c91cb0
const GameCore::Interfaces::IPlayerVisibility1 * PlayerVisibilityManager::GetVisibility(GameCore::PlayerTypes ePlayer) const {
    if (m_pkPlayerVisibilityManager != nullptr) return new GameCore::Exports::PlayerVisibility(const_cast<GameCore::Map::Player::Visibility::Instance *>(&m_pkPlayerVisibilityManager->GetVisibility(ePlayer)));
    return new GameCore::Exports::PlayerVisibility(&m_pkCachePlayerVisibilityManager->GetVisibility(ePlayer));
}

// Linux XP2 RVA 0x2c91c30
GameCore::Interfaces::IPlayerVisibility1 * PlayerVisibilityManager::GetVisibility(GameCore::PlayerTypes ePlayer) {
    if (m_pkPlayerVisibilityManager != nullptr) return new GameCore::Exports::PlayerVisibility(const_cast<GameCore::Map::Player::Visibility::Instance *>(&m_pkPlayerVisibilityManager->GetVisibility(ePlayer)));
    return new GameCore::Exports::PlayerVisibility(&m_pkCachePlayerVisibilityManager->GetVisibility(ePlayer));
}

} // namespace GameCore::Exports
