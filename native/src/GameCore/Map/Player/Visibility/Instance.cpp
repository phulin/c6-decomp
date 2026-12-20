#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "FAutoVariableAccess.inl"
#include "AutoVariableString.hpp"
#include "FAutoVariableBase.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/BuildQueue.hpp"
#include "GameCore/City/Buildings.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Game/Fallout/Manager.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Player/Visibility/Manager.hpp"
#include "GameCore/Map/Player/Visibility/PlayerTypeCount.hpp"
#include "GameCore/Map/Resource/Builder.hpp"
#include "GameCore/Map/Route/Builder.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Operations/MakeTradeRoute.hpp"
#include "GameCore/Unit/RockBand.hpp"
#include "Serialization/IStream.hpp"
#include "Serialization/OStream.hpp"

namespace GameCore::Map::Player::Visibility {

// Linux XP2 RVA 0x2bbaa40
Instance::Layer::~Layer() { Destroy(); }

// Linux XP2 RVA 0x2bbb120
void Instance::OnLayerDesync(FAutoVariableBase *) {
    InitializeVisibilityLayer();
}

// Linux XP2 RVA 0x2bbc980
Instance::Layer::Layer(GameCore::Map::Player::Visibility::Instance::Layer && source) { MoveCopy(std::move(source)); }

} // namespace GameCore::Map::Player::Visibility

namespace GameCore::Map {

// Linux XP2 RVA 0x27f5080
GameCore::PlayerTypes Player::Visibility::Instance::GetPlayerID() const {
    return m_ePlayer;
}

// Linux XP2 RVA 0x28e04c0
GameCore::Map::Player::Visibility::Manager & Player::Visibility::Instance::GetParent() const {
    return *m_pkParent;
}

// Linux XP2 RVA 0x2bc5580
const GameCore::Map::Player::Visibility::SharedVisibilityPlayerCount & Player::Visibility::Instance::GetOutgoingVisibility() const {
    return m_aOutgoingVisibility.get();
}

// Linux XP2 RVA 0x2bc5590
const GameCore::Map::Player::Visibility::SharedVisibilityPlayerCount & Player::Visibility::Instance::GetOutgoingVisibilityBlockers() const {
    return m_aOutgoingVisibilityBlockers.get();
}

// Linux XP2 RVA 0x294ad30
uint Player::Visibility::Instance::GetAdjacentNonRevealedCount(const GameCore::PlotCoord & kCoord) const {
    return GetAdjacentNonRevealedCount(kCoord.x, kCoord.y);
}

// Linux XP2 RVA 0x2bc5920
GameCore::Map::Player::Visibility::Instance::Layer::EntryType Player::Visibility::Instance::GetVisibilityCount(uint uiPlotIndex) const {
    return m_aPlotVisibilityLayers[1]->GetCount(uiPlotIndex);
}

// Linux XP2 RVA 0x213d300
bool Player::Visibility::Instance::IsVisible(uint uiPlotIndex) const {
    return m_aPlotVisibilityLayers[1]->GetCount(uiPlotIndex) > 0;
}

// Linux XP2 RVA 0x28bdf50
GameCore::RevealedState Player::Visibility::Instance::GetRevealedState(int iX, int iY) const {
    return GetRevealedState(iX + iY * m_uiGridWidth.get());
}

// Linux XP2 RVA 0x2c91910
bool Player::Visibility::Instance::IsLayerVisible(int iX, int iY, uint uiLayerID) const {
    return IsLayerVisible(iX + iY * m_uiGridWidth.get(), uiLayerID);
}

// Linux XP2 RVA 0x2bc5550
GameCore::Map::Player::Visibility::Instance::Layer::EntryType Player::Visibility::Instance::GetGroupVisibilityCount(GameCore::Map::Player::Visibility::VisibilityGroup eGroup, uint uiPlotIndex) const {
    return m_aPlotVisibilityLayers[static_cast<uint>(eGroup)]->GetCount(uiPlotIndex);
}

// Linux XP2 RVA 0x2bba5e0
GameCore::Map::Player::Visibility::Instance::Layer & Player::Visibility::Instance::AddLayer(GameCore::Map::Player::Visibility::VisibilityGroup eGroup, uint uiLayerID) {
    return EditLayer(eGroup, uiLayerID);
}

// Linux XP2 RVA 0x1fe6b40
const GameCore::Map::Player::Visibility::RevealedStateArray & Player::Visibility::Instance::GetGroupRevealedStateArray(GameCore::Map::Player::Visibility::VisibilityGroup eGroup) const {
    return m_pbPlayerRevealed.get();
}

// Linux XP2 RVA 0x2bbb760
const GameCore::Map::Player::Visibility::Instance::LayerArray & Player::Visibility::Instance::GetGroupLayerArray(GameCore::Map::Player::Visibility::VisibilityGroup eGroup) const {
    return static_cast<uint>(eGroup) == 0 ? m_aExplicitLayers.get() : m_aCombinedLayers.get();
}

// Linux XP2 RVA 0x2bbfb90
Player::Visibility::Instance::Layer::Layer() : m_id(~0u), m_uiIndex(~0u), m_uiCount(0), m_uiGridWidth(0), m_pCount(nullptr) {}

// Linux XP2 RVA 0x2bbc0d0
Player::Visibility::Instance::Layer::Layer(uint id, uint index) : m_id(id), m_uiIndex(index), m_uiCount(0), m_uiGridWidth(0), m_pCount(nullptr) {}

// Linux XP2 RVA 0x27be1c0
bool Player::Visibility::Instance::Layer::IsInitialized() const {
    return m_pCount != nullptr;
}

// Linux XP2 RVA 0x2bc5970
uint Player::Visibility::Instance::Layer::GetIndex() const {
    return m_uiIndex;
}

// Linux XP2 RVA 0x2005450
GameCore::Map::Player::Visibility::Instance::Layer::EntryType Player::Visibility::Instance::Layer::GetCount(uint uiPlotIndex) const {
    return uiPlotIndex < m_uiCount ? m_pCount[uiPlotIndex] : 0;
}

// Linux XP2 RVA 0x27f5110
uint Player::Visibility::Instance::Layer::GetSize() const {
    return m_uiCount;
}

// Linux XP2 RVA 0x2bbc610
GameCore::Map::Player::Visibility::Instance::Layer::EntryType Player::Visibility::Instance::Layer::ChangeCount(uint uiPlotIndex, int iDelta) {
    return m_pCount[uiPlotIndex] += iDelta;
}

// Linux XP2 RVA 0x2bbc5a0
void Player::Visibility::Instance::Layer::SetCount(uint uiPlotIndex, int iCount) {
    m_pCount[uiPlotIndex] = iCount;
}

// Linux XP2 RVA 0x2bc59e0
GameCore::Map::Player::Visibility::Instance::Layer::EntryType * Player::Visibility::Instance::Layer::GetEntry(uint uiPlotIndex) {
    return m_pCount + uiPlotIndex;
}

} // namespace GameCore::Map

namespace GameCore::Map {

// Linux XP2 RVA 0x2c918e0
bool Player::Visibility::Instance::IsValid(uint uiPlotIndex) const {
    return uiPlotIndex < m_pbPlayerRevealed.get().size();
}

// Linux XP2 RVA 0x26b0ce0
GameCore::RevealedState Player::Visibility::Instance::GetRevealedState(const GameCore::PlotCoord & kCoord) const {
    return GetRevealedState(kCoord.x + kCoord.y * m_uiGridWidth.get());
}

// Linux XP2 RVA 0x28e04a0
bool Player::Visibility::Instance::IsLayerVisible(const GameCore::PlotCoord & kCoord, uint uiLayerID) const {
    return IsLayerVisible(kCoord.x + kCoord.y * m_uiGridWidth.get(), uiLayerID);
}

// Linux XP2 RVA 0x2bc5570
uint Player::Visibility::Instance::GetLayerCount() const {
    return m_aExplicitLayers.get().size();
}

} // namespace GameCore::Map
