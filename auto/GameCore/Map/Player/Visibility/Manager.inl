#pragma once
#include "GameCore/Map/Player/Visibility/Manager.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Game/Fallout/Manager.hpp"
#include "GameCore/Player/Instance.inl"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/Instance.inl"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Rules/Diplomacy/Instance.hpp"
#include "GameCore/Rules/Units/Instance.hpp"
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
namespace GameCore::Map {
inline GameCore::Map::Player::Visibility::Instance & Player::Visibility::Manager::EditVisibilityByIndex(uint uiIndex) {
    return *m_aAllocatedPlayerVisibility[uiIndex];
}
}
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Player/ComponentID.inl"
#include "GameCore/Player/ComponentIDFromPointer.inl"
#include "Types/Vector.inl"
#include "GameCore/Map/Player/Visibility/PlayerTypeCount.hpp"
#include "AutoVariableString.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Map/Functions.hpp"
#include "GameCore/Map/IInstance.hpp"
#include "GameCore/Map/Resource/Builder.hpp"
#include "GameCore/Map/UnitContainer.hpp"
#include "GameCore/City/BuildQueue.hpp"
#include "GameCore/Map/CityContainer.hpp"
#include "GameCore/Map/CityPlots.hpp"
#include "GameCore/Map/Plot/CityAttributes.hpp"
#include "GameCore/Game/NationalParks.hpp"
#include "GameCore/NationalParkID.hpp"
#include "GameCore/Player/DistrictID.hpp"
#include "GameCore/Player/Cities.hpp"
#include "GameCore/Player/Religion.hpp"
#include "GameCore/Player/ReligionAccess.inl"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Reporting/Event/Type.inl"
#include "GameCore/Reporting/Value.hpp"
#include "GameCore/Reporting/Notification/Functions.hpp"
#include "GameCore/Reporting/Notification/Type.inl"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Map/ComponentIDFixedVector.hpp"
#include "GameCore/Rules/Diplomacy/Functions.hpp"
#include "GameCore/Rules/Units/Functions.hpp"
#include "GameCore/Definition/Continent.hpp"
#include "GameCore/Definition/Feature.hpp"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Player/Units.hpp"
#include "GameCore/Unit/Placement.hpp"
#include "GameCore/RelicSource.hpp"
#include "GameCore/Unit/CManager.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "Localization/Functions.hpp"
#include "Platform/Functions.hpp"
#include "Platform/Memory.hpp"
#include "String/Buffer.hpp"
#include "String/Buffer.inl"
inline void GameCore::Map::Player::Visibility::Manager::Validate() {
}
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
namespace GameCore::Map::Player::Visibility {
inline const SharedVisibilityPlayerCount & Manager::GetOutgoingVisibilityBlockers(PlayerTypes ePlayer) {
    static const SharedVisibilityPlayerCount ms_kEmpty;
    return IsValid(ePlayer) ? GetVisibility(ePlayer).GetOutgoingVisibilityBlockers() : ms_kEmpty;
}
}
namespace GameCore::Map::Player::Visibility {
inline bool Manager::InitializeIndex(int iPlayerIndex, GameCore::PlayerTypes ePlayer) {
    if (!m_bIsInitialized) return false;
    if (iPlayerIndex >= 0) {
        const std::size_t index = static_cast<std::size_t>(iPlayerIndex);
        if (index >= m_aAllocatedPlayerVisibility.size())
            m_aAllocatedPlayerVisibility.resize(index + 1);
        auto * instance = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/Player_Visibility_Manager.cpp",
            211, 0x33, 0) Instance();
        m_aAllocatedPlayerVisibility[index].reset(instance);
        return instance->Initialize(this, ePlayer, m_uiGridWidth, m_uiGridHeight, m_bWrapX, m_bWrapY);
    }
    return false;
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
