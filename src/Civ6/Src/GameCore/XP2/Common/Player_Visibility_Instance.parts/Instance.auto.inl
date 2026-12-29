#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_FalloutManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Manager.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
namespace GameCore::Map {
inline GameCore::PlayerTypes Player::Visibility::Instance::GetPlayerID() const {
    return m_ePlayer;
}
}
namespace GameCore::Map {
inline GameCore::Map::Player::Visibility::Manager & Player::Visibility::Instance::GetParent() const {
    return *m_pkParent;
}
}
namespace GameCore::Map {
inline const GameCore::Map::Player::Visibility::SharedVisibilityPlayerCount & Player::Visibility::Instance::GetOutgoingVisibility() const {
    return m_aOutgoingVisibility.get();
}
}
namespace GameCore::Map {
inline const GameCore::Map::Player::Visibility::SharedVisibilityPlayerCount & Player::Visibility::Instance::GetOutgoingVisibilityBlockers() const {
    return m_aOutgoingVisibilityBlockers.get();
}
}
namespace GameCore::Map {
inline GameCore::Map::Player::Visibility::Instance::Layer::EntryType Player::Visibility::Instance::GetGroupVisibilityCount(GameCore::Map::Player::Visibility::VisibilityGroup eGroup, uint uiPlotIndex) const {
    return m_aPlotVisibilityLayers[static_cast<uint>(eGroup)]->GetCount(uiPlotIndex);
}
}
namespace GameCore::Map {
inline uint Player::Visibility::Instance::GetLayerCount() const {
    return m_aExplicitLayers.get().size();
}
}
namespace GameCore::Map::Player::Visibility {
inline bool Instance::IsRevealed(const PlotCoord & kCoord) const {
    return GetGroupRevealedStateArray(COMBINED)[kCoord.x + kCoord.y * m_uiGridWidth.get()];
}
}
namespace GameCore::Map::Player::Visibility {
inline bool Instance::IsRevealed(int iX, int iY) const {
    return GetGroupRevealedStateArray(COMBINED)[iX + iY * m_uiGridWidth.get()];
}
}
namespace GameCore::Map::Player::Visibility {
inline bool Instance::IsRevealed(uint uiPlotIndex) const {
    return GetGroupRevealedStateArray(COMBINED)[uiPlotIndex];
}
}
namespace GameCore::Map::Player::Visibility {
inline bool Instance::IsRevealedToGroup(VisibilityGroup eGroup, uint uiPlotIndex) const {
    return GetGroupRevealedStateArray(eGroup)[uiPlotIndex];
}
}
namespace GameCore::Map::Player::Visibility {
inline Instance::Layer * Instance::EditLayerIndex(VisibilityGroup eGroup, uint uiLayerIndex) {
    if (eGroup == EXPLICIT) {
        auto& layers = m_aExplicitLayers;
        return uiLayerIndex < layers.get().size() ? &layers.edit()[uiLayerIndex] : nullptr;
    }
    if (eGroup == COMBINED) {
        auto& layers = m_aCombinedLayers;
        return uiLayerIndex < layers.get().size() ? &layers.edit()[uiLayerIndex] : nullptr;
    }
    return nullptr;
}
}
namespace GameCore::Map::Player::Visibility {
inline const Instance::Layer * Instance::GetLayerIndex(VisibilityGroup eGroup, uint uiLayerIndex) const {
    if (eGroup == EXPLICIT) {
        const auto& layers = m_aExplicitLayers.get();
        return uiLayerIndex < layers.size() ? &layers[uiLayerIndex] : nullptr;
    }
    if (eGroup == COMBINED) {
        const auto& layers = m_aCombinedLayers.get();
        return uiLayerIndex < layers.size() ? &layers[uiLayerIndex] : nullptr;
    }
    return nullptr;
}
}
namespace GameCore::Map::Player::Visibility {
inline uint Instance::GetLayerIDIndex(uint uiLayerID) const {
    const auto* layer = FindLayer(EXPLICIT, uiLayerID);
    return layer ? layer->GetIndex() : ~0u;
}
}
namespace GameCore::Map::Player::Visibility {
inline uint Instance::GetLayerIndexID(uint uiIndex) const {
    const auto& layers = m_aExplicitLayers.get();
    return uiIndex < layers.size() ? layers[uiIndex].m_id : ~0u;
}
}
namespace GameCore::Map::Player::Visibility {
inline void Instance::SetGroupVisibilityCount(VisibilityGroup eGroup, uint uiPlotIndex, int iCount) {
    if (eGroup == EXPLICIT || eGroup == COMBINED) m_aPlotVisibilityLayers[eGroup]->SetCount(uiPlotIndex, iCount);
}
}
namespace GameCore::Map::Player::Visibility {
inline Instance::Layer::EntryType * Instance::EditLayerIndexEntry(VisibilityGroup eGroup, uint uiPlotIndex, uint uiLayerIndex) {
    auto* layer = EditLayerIndex(eGroup, uiLayerIndex);
    return layer ? layer->GetEntry(uiPlotIndex) : nullptr;
}
}
namespace GameCore::Map::Player::Visibility {
inline Instance::Layer::EntryType * Instance::EditLayerEntry(VisibilityGroup eGroup, uint uiPlotIndex, uint uiLayerID) {
    auto* layer = FindLayer(eGroup, uiLayerID);
    return layer ? layer->GetEntry(uiPlotIndex) : nullptr;
}
}
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitOperation.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/FastDelegate1.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Sight.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableDestructor.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableConstructor.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.parts/FAutoArchiveClassContainer.inl"
#include "Reconstruction/inc/AutoVariable/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Reconstruction/inc/GameCore/Map/Functions.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "Reconstruction/inc/GameCore/Types/Functions.hpp"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "Reconstruction/inc/Serialization/Functions.hpp"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Reconstruction/inc/FAutoVariableBase.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Types.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Resource_Builder.h"
#include "Civ6/Src/GameCore/XP2/Common/Route_Builder.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_MakeTradeRoute.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_RockBand.h"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.inl"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/OStream.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AiScoutUse.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resolution.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Discussion.h"
#include "Reconstruction/inc/AutoVariableBodies.hpp"
namespace GameCore::Map {
inline uint Player::Visibility::Instance::GetAdjacentNonRevealedCount(const GameCore::PlotCoord & kCoord) const {
    return GetAdjacentNonRevealedCount(kCoord.x, kCoord.y);
}
}
namespace GameCore::Map {
inline GameCore::Map::Player::Visibility::Instance::Layer::EntryType Player::Visibility::Instance::GetVisibilityCount(uint uiPlotIndex) const {
    return m_aPlotVisibilityLayers[1]->GetCount(uiPlotIndex);
}
}
namespace GameCore::Map {
inline bool Player::Visibility::Instance::IsVisible(uint uiPlotIndex) const {
    return m_aPlotVisibilityLayers[1]->GetCount(uiPlotIndex) > 0;
}
}
namespace GameCore::Map {
inline GameCore::RevealedState Player::Visibility::Instance::GetRevealedState(int iX, int iY) const {
    return GetRevealedState(iX + iY * m_uiGridWidth.get());
}
}
namespace GameCore::Map {
inline bool Player::Visibility::Instance::IsLayerVisible(int iX, int iY, uint uiLayerID) const {
    return IsLayerVisible(iX + iY * m_uiGridWidth.get(), uiLayerID);
}
}
namespace GameCore::Map {
inline bool Player::Visibility::Instance::IsValid(uint uiPlotIndex) const {
    return uiPlotIndex < m_pbPlayerRevealed.get().size();
}
}
namespace GameCore::Map {
inline GameCore::RevealedState Player::Visibility::Instance::GetRevealedState(const GameCore::PlotCoord & kCoord) const {
    return GetRevealedState(kCoord.x + kCoord.y * m_uiGridWidth.get());
}
}
namespace GameCore::Map {
inline bool Player::Visibility::Instance::IsLayerVisible(const GameCore::PlotCoord & kCoord, uint uiLayerID) const {
    return IsLayerVisible(kCoord.x + kCoord.y * m_uiGridWidth.get(), uiLayerID);
}
}
namespace GameCore::Map::Player::Visibility {
inline bool Instance::IsVisible(const PlotCoord & kCoord) const {
    return m_aPlotVisibilityLayers[COMBINED]->GetCount(kCoord.x + kCoord.y * m_uiGridWidth.get()) > 0;
}
}
namespace GameCore::Map::Player::Visibility {
inline bool Instance::IsVisible(int iX, int iY) const {
    return m_aPlotVisibilityLayers[COMBINED]->GetCount(iX + iY * m_uiGridWidth.get()) > 0;
}
}
namespace GameCore::Map::Player::Visibility {
inline Instance::Layer::EntryType Instance::GetVisibilityCount(const PlotCoord & kCoord) const {
    return m_aPlotVisibilityLayers[COMBINED]->GetCount(kCoord.x + kCoord.y * m_uiGridWidth.get());
}
}
namespace GameCore::Map::Player::Visibility {
inline bool Instance::IsValid(const PlotCoord & kCoord) const {
    return kCoord.x + kCoord.y * m_uiGridWidth.get() < m_pbPlayerRevealed.get().size();
}
}
namespace GameCore::Map::Player::Visibility {
inline bool Instance::IsValid(int iX, int iY) const {
    return iX + iY * m_uiGridWidth.get() < m_pbPlayerRevealed.get().size();
}
}
namespace GameCore::Map::Player::Visibility {
inline RevealedState Instance::GetRevealedState(uint uiPlotIndex) const {
    if (IsVisible(uiPlotIndex)) return RevealedState::VISIBLE;
    return IsRevealed(uiPlotIndex) ? RevealedState::REVEALED : RevealedState::HIDDEN;
}
}
namespace GameCore::Map::Player::Visibility {
inline Instance::Layer::EntryType Instance::GetVisibilityCount(uint uiPlotIndex, uint uiLayerID) const {
    auto* layer = FindLayer(COMBINED, uiLayerID);
    if (!layer || !layer->IsInitialized()) layer = FindLayer(EXPLICIT, uiLayerID);
    return layer ? layer->GetCount(uiPlotIndex) : 0;
}
}
namespace GameCore::Map::Player::Visibility {
inline bool Instance::IsLayerVisible(uint uiPlotIndex, uint uiLayerID) const {
    return IsGroupLayerVisible(COMBINED, uiPlotIndex, uiLayerID);
}
}
namespace GameCore::Map::Player::Visibility {
inline void Instance::SetGroupRevealed(VisibilityGroup eGroup, uint uiPlotIndex, bool bState) {
    m_pbPlayerRevealed.edit()[uiPlotIndex] = bState;
#ifndef _WIN32
    m_bCachedNumRevealedHexesOld = true;
#endif
}
}
namespace GameCore::Map::Player::Visibility {
inline void Instance::Uninitialize() {
    m_syncArchive.SetID(~0u);
    m_bIsInitialized = false;
    m_pkParent = nullptr;
    m_ePlayer = PlayerTypes::NO_PLAYER;
#ifndef _WIN32
    m_uiCachedNumRevealedHexes = 0u;
    m_bCachedNumRevealedHexesOld = false;
#endif
}
}
namespace GameCore::Map::Player::Visibility {
inline Instance::LayerArray & Instance::EditGroupLayerArray(VisibilityGroup eGroup) {
    return eGroup == EXPLICIT ? m_aExplicitLayers.edit() : m_aCombinedLayers.edit();
}
}
namespace GameCore::Map::Player::Visibility {
inline bool Instance::IsGroupLayerIndexVisible(VisibilityGroup eGroup, uint uiPlotIndex, uint uiLayerIndex) const {
    const auto* layer = GetLayerIndex(eGroup, uiLayerIndex);
    return layer && layer->GetCount(uiPlotIndex) > 0;
}
}
namespace GameCore::Map::Player::Visibility {
inline uint Instance::GetAdjacentRevealedCount(int iX, int iY) const {
    uint count = 0;
    for (int i = 0; i < 6; ++i) {
        const auto coord = Map::GetAdjacentPlotCoord(iX, iY, static_cast<DirectionTypes>(i), m_uiGridWidth.get(),
                                                     m_uiGridHeight.get(), m_bWrapX.get(), m_bWrapY.get());
        if (coord.IsValid() && IsRevealed(coord)) ++count;
    }
    return count;
}
}
namespace GameCore::Map::Player::Visibility {
inline Instance::Layer::EntryType Instance::ChangeGroupVisibilityCount(VisibilityGroup eGroup, uint uiPlotIndex, int iDelta, uint uiLayerID) {
    auto* layer = FindLayer(eGroup, uiLayerID);
    return layer ? layer->ChangeCount(uiPlotIndex, iDelta) : 0;
}
}
