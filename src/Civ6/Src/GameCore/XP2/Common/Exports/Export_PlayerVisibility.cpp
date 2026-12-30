#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Visibility_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_IPlayerVisibility.h"
#include "Civ6/Src/GameCore/Core/Lua/Lua_Utility.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Types.h"
#include "Civ6/Src/GameCore/Core/Cache/Cache_Map_Utility.h"
#include "Civ6/Src/GameCore/Core/Cache/Cache_Map_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_Context.h"
#include "CivTech/Libs/Types/Types_GUID.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_PlayerVisibility.h"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_Manager.h"
#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "CivTech/Libs/Types/Types_BaseMath.h"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Types/Types_Pair.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Interfaces.h"

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c914e0
PlayerVisibility::PlayerVisibility(GameCore::Map::Player::Visibility::Instance * pkPlayerVisibility)
    : m_pkPlayerVisibility(pkPlayerVisibility), m_pkCachePlayerVisibility(nullptr), m_uiRefCount(1) {}

// Linux XP2 RVA 0x2c91520
PlayerVisibility::PlayerVisibility(const GameCore::Cache::Map::Player::Visibility::Instance * pkPlayerVisibility)
    : m_pkPlayerVisibility(nullptr), m_pkCachePlayerVisibility(pkPlayerVisibility), m_uiRefCount(1) {}

// Linux XP2 RVA 0x2c915d0
void PlayerVisibility::Destroy() {
    DecrementReference();
}

// Linux XP2 RVA 0x2c914c0
void PlayerVisibility::operator delete(void * p) {
    Context::Free(p);
}

// Linux XP2 RVA 0x2c914d0
void * PlayerVisibility::operator new(size_t bytes) {
    return Context::Allocate(bytes);
}

// Linux XP2 RVA 0x2c91570
void * PlayerVisibility::QueryInterface(::Types::GUID guidInterface) {
    if (guidInterface == Interfaces::ICvUnknown::GetInterfaceId() ||
        guidInterface == Interfaces::IPlayerVisibility1::GetInterfaceId()) {
        IncrementReference();
        return static_cast<Interfaces::IPlayerVisibility1*>(this);
    }
    return nullptr;
}

// Linux XP2 RVA 0x2c91760
void PlayerVisibility::FillRevealedCache(bool * pkBuffer, uint uiBufferElementSize) const {
    GameCore::Cache::Map::Player::Visibility::Instance::FillRevealedCache(m_pkPlayerVisibility, static_cast<GameCore::Map::Player::Visibility::VisibilityGroup>(1), pkBuffer, uiBufferElementSize);
}

// Linux XP2 RVA 0x2c91640
bool PlayerVisibility::IsValid(uint uiPlotIndex) const {
    if (m_pkPlayerVisibility) return m_pkPlayerVisibility->IsValid(uiPlotIndex);
    return m_pkCachePlayerVisibility->IsValid(uiPlotIndex);
}

// Linux XP2 RVA 0x2c91620
bool PlayerVisibility::IsValid(int iX, int iY) const {
    if (m_pkPlayerVisibility) return m_pkPlayerVisibility->IsValid(iX, iY);
    return m_pkCachePlayerVisibility->IsValid(iX, iY);
}

// Linux XP2 RVA 0x2c915e0
bool PlayerVisibility::IsValid(const GameCore::PlotCoord & kLocation) const {
    if (m_pkPlayerVisibility) return m_pkPlayerVisibility->IsValid(kLocation);
    return m_pkCachePlayerVisibility->IsValid(kLocation);
}

// Linux XP2 RVA 0x2c916e0
bool PlayerVisibility::IsVisible(const GameCore::PlotCoord & kLocation) const {
    if (m_pkPlayerVisibility) return m_pkPlayerVisibility->IsVisible(kLocation);
    return m_pkCachePlayerVisibility->IsVisible(kLocation);
}

// Linux XP2 RVA 0x2c916c0
bool PlayerVisibility::IsVisible(int iX, int iY) const {
    if (m_pkPlayerVisibility) return m_pkPlayerVisibility->IsVisible(iX, iY);
    return m_pkCachePlayerVisibility->IsVisible(iX, iY);
}

// Linux XP2 RVA 0x2c91700
bool PlayerVisibility::IsVisible(uint uiPlotIndex) const {
    if (m_pkPlayerVisibility) return m_pkPlayerVisibility->IsVisible(uiPlotIndex);
    return m_pkCachePlayerVisibility->IsVisible(uiPlotIndex);
}

// Linux XP2 RVA 0x2c91720
bool PlayerVisibility::IsLayerVisible(int iX, int iY, GameCore::VisibilityLayerTypes eLayer) const {
    if (m_pkPlayerVisibility) return m_pkPlayerVisibility->IsLayerVisible(iX, iY, static_cast<unsigned int>(eLayer));
    return m_pkCachePlayerVisibility->IsLayerVisible(iX, iY, static_cast<unsigned int>(eLayer));
}

// Linux XP2 RVA 0x2c91740
bool PlayerVisibility::IsLayerVisible(uint uiPlotIndex, GameCore::VisibilityLayerTypes eLayer) const {
    if (m_pkPlayerVisibility) return m_pkPlayerVisibility->IsLayerVisible(uiPlotIndex, static_cast<unsigned int>(eLayer));
    return m_pkCachePlayerVisibility->IsLayerVisible(uiPlotIndex, static_cast<unsigned int>(eLayer));
}

// Linux XP2 RVA 0x2c917e0
int PlayerVisibility::GetLayerValue(uint uiPlotIndex, GameCore::VisibilityLayerTypes eLayer) const {
    if (m_pkPlayerVisibility)
        return static_cast<int>(m_pkPlayerVisibility->GetVisibilityCount(uiPlotIndex, static_cast<unsigned int>(eLayer)));
    const short count = static_cast<short>(m_pkCachePlayerVisibility->GetVisibilityCount(
        uiPlotIndex, static_cast<unsigned int>(eLayer)));
    return static_cast<int>(count);
}

// Linux XP2 RVA 0x2c91680
bool PlayerVisibility::IsRevealed(const GameCore::PlotCoord & kLocation) const {
    if (m_pkPlayerVisibility) return m_pkPlayerVisibility->IsRevealed(kLocation);
    return m_pkCachePlayerVisibility->IsRevealed(kLocation);
}

// Linux XP2 RVA 0x2c916a0
bool PlayerVisibility::IsRevealed(uint uiPlotIndex) const {
    if (m_pkPlayerVisibility) return m_pkPlayerVisibility->IsRevealed(uiPlotIndex);
    return m_pkCachePlayerVisibility->IsRevealed(uiPlotIndex);
}

// Linux XP2 RVA 0x2c91660
bool PlayerVisibility::IsRevealed(int iX, int iY) const {
    if (m_pkPlayerVisibility) return m_pkPlayerVisibility->IsRevealed(iX, iY);
    return m_pkCachePlayerVisibility->IsRevealed(iX, iY);
}

// Linux XP2 RVA 0x2c91780
void PlayerVisibility::FillLayerCache(uint uiLayerIndex, GameCore::Interfaces::IPlayerVisibility1::LayerEntryType * pkBuffer, uint uiBufferElementSize) const {
    if (uiLayerIndex < m_pkPlayerVisibility->GetGroupLayerArray(static_cast<GameCore::Map::Player::Visibility::VisibilityGroup>(1)).size()) GameCore::Cache::Map::Player::Visibility::Instance::FillLayerCache(m_pkPlayerVisibility, static_cast<GameCore::Map::Player::Visibility::VisibilityGroup>(1), uiLayerIndex, pkBuffer, uiBufferElementSize);
}

} // namespace GameCore::Exports

namespace GameCore::Exports {

PlayerVisibility::~PlayerVisibility() = default;

} // namespace GameCore::Exports
