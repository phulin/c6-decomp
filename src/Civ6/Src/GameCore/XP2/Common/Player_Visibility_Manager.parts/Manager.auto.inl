#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_FalloutManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Units.h"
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
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDFromPointer.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Types.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Reconstruction/inc/GameCore/Map/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Resource_Builder.h"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.h"
#include "Civ6/Src/GameCore/Core/Common/Map_CityContainer.h"
#include "Civ6/Src/GameCore/Core/Common/Map_CityPlots.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_NationalParks.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_GameComponentID.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/ReligionAccess.inl"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.parts/Type.inl"
#include "Civ6/Src/GameCore/Shared/Reporting_Value.h"
#include "Reconstruction/inc/GameCore/Reporting/Notification/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Notification.parts/Type.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_MapComponentIDVector.h"
#include "Reconstruction/inc/GameCore/Rules/Diplomacy/Functions.hpp"
#include "Reconstruction/inc/GameCore/Rules/Units/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Continent.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Placement.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Core/Common/Unit_CManager.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Reconstruction/src/Localization/Functions.hpp"
#include "Reconstruction/inc/Platform/Functions.hpp"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "CivTech/Libs/String/Common/String_Buffer.h"
#include "Reconstruction/src/String/Buffer.inl"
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
            C6_SRC_XP2_COMMON("Player_Visibility_Manager.cpp"),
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
