#include "fastdelegate/FastDelegate1.inl"
#include "GameCore/Unit/Sight/PlotEntry.hpp"
#include "FAutoVariableAccess.inl"
#include "FAutoVariableDestructor.inl"
#include "FAutoVariableConstructor.inl"
#include "FAutoArchiveClassContainer.inl"
#include "GameCore/Map/Player/Visibility/Instance.inl"
#include "AutoVariable/Functions.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Map/Functions.hpp"
#include "GameCore/Player/ComponentID.inl"
#include "GameCore/Types/Functions.hpp"
#include "Types/Vector.inl"
#include <algorithm>
#include "Serialization/Functions.hpp"
#include "Platform/Memory.hpp"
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
#include "Serialization/IStream.inl"
#include "Serialization/OStream.inl"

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

namespace GameCore::Map::Player::Visibility {

// Linux XP2 RVA 0x1fe2370
bool Instance::IsRevealed(const PlotCoord & kCoord) const {
    return GetGroupRevealedStateArray(COMBINED)[kCoord.x + kCoord.y * m_uiGridWidth.get()];
}

// Linux XP2 RVA 0x2849c10
bool Instance::IsRevealed(int iX, int iY) const {
    return GetGroupRevealedStateArray(COMBINED)[iX + iY * m_uiGridWidth.get()];
}

// Linux XP2 RVA 0x2036a70
bool Instance::IsRevealed(uint uiPlotIndex) const {
    return GetGroupRevealedStateArray(COMBINED)[uiPlotIndex];
}

// Linux XP2 RVA 0x2bc5510
bool Instance::IsRevealedToGroup(VisibilityGroup eGroup, uint uiPlotIndex) const {
    return GetGroupRevealedStateArray(eGroup)[uiPlotIndex];
}

// Linux XP2 RVA 0x2004030
bool Instance::IsVisible(const PlotCoord & kCoord) const {
    return m_aPlotVisibilityLayers[COMBINED]->GetCount(kCoord.x + kCoord.y * m_uiGridWidth.get()) > 0;
}

// Linux XP2 RVA 0x294ac50
bool Instance::IsVisible(int iX, int iY) const {
    return m_aPlotVisibilityLayers[COMBINED]->GetCount(iX + iY * m_uiGridWidth.get()) > 0;
}

// Linux XP2 RVA 0x2d61ee0
Instance::Layer::EntryType Instance::GetVisibilityCount(const PlotCoord & kCoord) const {
    return m_aPlotVisibilityLayers[COMBINED]->GetCount(kCoord.x + kCoord.y * m_uiGridWidth.get());
}

// Linux XP2 RVA 0x2c91870
bool Instance::IsValid(const PlotCoord & kCoord) const {
    return kCoord.x + kCoord.y * m_uiGridWidth.get() < m_pbPlayerRevealed.get().size();
}

// Linux XP2 RVA 0x2c918b0
bool Instance::IsValid(int iX, int iY) const {
    return iX + iY * m_uiGridWidth.get() < m_pbPlayerRevealed.get().size();
}

// Linux XP2 RVA 0x26b1230
RevealedState Instance::GetRevealedState(uint uiPlotIndex) const {
    if (IsVisible(uiPlotIndex)) return RevealedState::VISIBLE;
    return IsRevealed(uiPlotIndex) ? RevealedState::REVEALED : RevealedState::HIDDEN;
}

// Linux XP2 RVA 0x27bd880
Instance::Layer::EntryType Instance::GetVisibilityCount(uint uiPlotIndex, uint uiLayerID) const {
    auto* layer = FindLayer(COMBINED, uiLayerID);
    if (!layer || !layer->IsInitialized()) layer = FindLayer(EXPLICIT, uiLayerID);
    return layer ? layer->GetCount(uiPlotIndex) : 0;
}

// Linux XP2 RVA 0x28e1500
bool Instance::IsLayerVisible(uint uiPlotIndex, uint uiLayerID) const {
    return IsGroupLayerVisible(COMBINED, uiPlotIndex, uiLayerID);
}

// Linux XP2 RVA 0x2a4fea0
void Instance::SetGroupRevealed(VisibilityGroup eGroup, uint uiPlotIndex, bool bState) {
    m_pbPlayerRevealed.edit()[uiPlotIndex] = bState;
    m_bCachedNumRevealedHexesOld = true;
}

// Linux XP2 RVA 0x2bba5a0
void Instance::InitializeVisibilityLayer() {
    m_aPlotVisibilityLayers[EXPLICIT] = &EditLayer(EXPLICIT, 0x11351026);
    m_aPlotVisibilityLayers[COMBINED] = &EditLayer(COMBINED, 0x11351026);
}

// Linux XP2 RVA 0x2bba4c0
void Instance::Validate() {
    auto* resourceLayer = FindLayer(EXPLICIT, 0xd180288f);
    if (resourceLayer) {
        uint plotIndex = resourceLayer->GetSize();
        if (plotIndex != 0) {
            --plotIndex;
            do {
                const auto resource = resourceLayer->GetCount(plotIndex);
                if (resource != -1 &&
                    GameCore::Types::GetIndex(static_cast<GameCore::ResourceTypes>(resource)) ==
                        static_cast<GameCore::ResourceTypes>(-1)) {
                    resourceLayer->SetCount(plotIndex, -1);
                }
            } while (plotIndex-- != 0);
        }
    }

    auto* improvementLayer = FindLayer(EXPLICIT, 0xf7a356cf);
    if (improvementLayer) {
        uint plotIndex = improvementLayer->GetSize();
        if (plotIndex != 0) {
            --plotIndex;
            do {
                const auto improvement = improvementLayer->GetCount(plotIndex);
                if (improvement != -1 &&
                    GameCore::Types::GetIndex(static_cast<GameCore::ImprovementTypes>(improvement)) ==
                        static_cast<GameCore::ImprovementTypes>(-1)) {
                    improvementLayer->SetCount(plotIndex, -1);
                }
            } while (plotIndex-- != 0);
        }
    }
}

// Linux XP2 RVA 0x2bba5f0
bool Instance::Layer::ReadCountData(::Serialization::IStream & loadFrom) {
    Serialization::ReadArray(loadFrom, m_pCount, m_uiCount);
    return true;
}

// Linux XP2 RVA 0x2bbab20
bool Instance::Layer::WriteCountData(::Serialization::OStream & writeTo) const {
    Serialization::WriteArray(writeTo, m_pCount, m_uiCount);
    return true;
}

// Linux XP2 RVA 0x2bbaa50
void Instance::Layer::Destroy() {
    if (!m_pCount) return;
    delete[] m_pCount;
    m_pCount = nullptr;
    m_uiCount = 0;
}

// Linux XP2 RVA 0x2bbaa80
void Instance::Layer::Initialize(uint uiPlotCount, uint uiGridWidth) {
    if (m_uiCount && m_uiCount != uiPlotCount) Destroy();
    m_uiCount = uiPlotCount;
    m_uiGridWidth = uiGridWidth;
    if (!m_pCount && uiPlotCount) {
        m_pCount = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.cpp",
            193, 51, 0) EntryType[uiPlotCount];
        Platform::memset(m_pCount, 0, uiPlotCount * sizeof(EntryType));
    }
}

// Linux XP2 RVA 0x2bbab00
void Instance::Layer::Clear(Instance::Layer::EntryType iValue) {
    if (m_pCount) {
        EntryType* pEntry = m_pCount;
        for (uint uiCount = m_uiCount; uiCount--; )
            *pEntry++ = iValue;
    }
}

// Linux XP2 RVA 0x2bbab40
void Instance::Layer::MoveCopy(Instance::Layer && rhs) {
    m_id = rhs.m_id;
    m_uiIndex = rhs.m_uiIndex;
    m_uiCount = rhs.m_uiCount;
    m_uiGridWidth = rhs.m_uiGridWidth;
    m_pCount = rhs.m_pCount;
    rhs.m_pCount = nullptr;
    rhs.m_uiCount = 0;
}

// Linux XP2 RVA 0x2bbb130
Instance::~Instance() {
    Destroy();
}

// Linux XP2 RVA 0x2bbb280
void Instance::Destroy() {
    m_syncArchive.SetID(~0u);
    m_aExplicitLayers.edit().clear();
    m_aCombinedLayers.edit().clear();
    m_pbPlayerRevealed.edit().deallocate();
    m_uiPlotCount = 0u;
}

// Linux XP2 RVA 0x2bbb6d0
void Instance::Uninitialize() {
    m_syncArchive.SetID(~0u);
    m_bIsInitialized = false;
    m_pkParent = nullptr;
    m_ePlayer = PlayerTypes::NO_PLAYER;
    m_uiCachedNumRevealedHexes = 0u;
    m_bCachedNumRevealedHexesOld = false;
}

// Linux XP2 RVA 0x2bbab70
Instance::Instance()
    : m_syncArchive(*this, AutoVariableString("Visibility::Instance"), AutoVariable::GetSyncManager()),
      m_pkParent(nullptr),
      m_ePlayer(PlayerTypes::NO_PLAYER),
      m_uiPlotCount(AutoVariableString("m_uiPlotCount"), m_syncArchive, uint(0), false),
      m_uiGridWidth(AutoVariableString("m_uiGridWidth"), m_syncArchive, uint(0), false),
      m_uiGridHeight(AutoVariableString("m_uiGridHeight"), m_syncArchive, uint(0), false),
      m_uiCachedNumRevealedHexes(AutoVariableString("m_uiCachedNumRevealedHexes"), m_syncArchive, uint(0), false),
      m_bWrapX(AutoVariableString("m_bWrapX"), m_syncArchive, false, false),
      m_bWrapY(AutoVariableString("m_bWrapY"), m_syncArchive, false, false),
      m_bCachedNumRevealedHexesOld(AutoVariableString("m_bCachedNumRevealedHexesOld"), m_syncArchive, false, false),
      m_pbPlayerRevealed(AutoVariableString("m_pbPlayerRevealed"), m_syncArchive),
      m_aExplicitLayers(AutoVariableString("m_aExplicitLayers"), m_syncArchive),
      m_aCombinedLayers(AutoVariableString("m_aCombinedLayers"), m_syncArchive),
      m_aOutgoingVisibilityBlockers(AutoVariableString("m_aOutgoingVisibilityBlockers"), m_syncArchive),
      m_aOutgoingVisibility(AutoVariableString("m_aOutgoingVisibility"), m_syncArchive),
      m_bIsInitialized(false) {
    m_aPlotVisibilityLayers[0] = nullptr;
    m_aPlotVisibilityLayers[1] = nullptr;
    m_aExplicitLayers.SetDeltaDesyncCallback(
        fastdelegate::FastDelegate1<FAutoVariableBase*, void>(this, &Instance::OnLayerDesync));
    m_aCombinedLayers.SetDeltaDesyncCallback(
        fastdelegate::FastDelegate1<FAutoVariableBase*, void>(this, &Instance::OnLayerDesync));
}

// Linux XP2 RVA 0x2bbb2f0
bool Instance::Initialize(GameCore::Map::Player::Visibility::Manager * pkParent,
                          GameCore::PlayerTypes ePlayer, uint uiGridWidth, uint uiGridHeight,
                          bool bWrapX, bool bWrapY) {
    const uint uiPlotCount = uiGridWidth * uiGridHeight;
    if (m_bIsInitialized && m_pkParent == pkParent && m_ePlayer == ePlayer &&
        !(m_uiPlotCount != uiPlotCount) && !(m_bWrapX != bWrapX) && !(m_bWrapY != bWrapY)) {
        return false;
    }

    if (m_uiPlotCount != uiPlotCount) Destroy();
    m_syncArchive.SetID(ePlayer != PlayerTypes::NO_PLAYER
                            ? GameCore::Player::ComponentID(ePlayer, static_cast<uint>(ePlayer),
                                                            GameCore::Player::ComponentID::PLAYER_VISIBILITY).GetBits()
                            : ~0u);
    m_pkParent = pkParent;
    m_ePlayer = ePlayer;
    m_uiCachedNumRevealedHexes = 0;
    m_bCachedNumRevealedHexesOld = false;
    CopyAssignment(m_uiPlotCount, uiPlotCount);
    CopyAssignment(m_uiGridWidth, uiGridWidth);
    CopyAssignment(m_uiGridHeight, uiGridHeight);
    CopyAssignment(m_bWrapX, bWrapX);
    CopyAssignment(m_bWrapY, bWrapY);

    m_aOutgoingVisibility.edit().clear();
    const PlayerTypeCount playerCount{ePlayer, 1};
    m_aOutgoingVisibility.edit().push_back(playerCount);
    m_aOutgoingVisibilityBlockers.edit().clear();
    InitializeVisibilityLayer();
    m_pbPlayerRevealed.edit().clear();
    m_pbPlayerRevealed.edit().resize(uiPlotCount, false);
    m_bIsInitialized = true;
    return true;
}

// Linux XP2 RVA 0x2bbb740
Instance::LayerArray & Instance::EditGroupLayerArray(VisibilityGroup eGroup) {
    return eGroup == EXPLICIT ? m_aExplicitLayers.edit() : m_aCombinedLayers.edit();
}

// Linux XP2 RVA 0x2bbb510
Instance::Layer & Instance::EditLayer(VisibilityGroup eGroup, uint uiLayerID) {
    auto& layers = EditGroupLayerArray(eGroup);
    for (auto it = layers.begin(); it != layers.end(); ++it) {
        auto& layer = *it;
        if (layer.m_id != uiLayerID) continue;
        if (!layer.IsInitialized()) layer.Initialize(m_uiPlotCount.get(), m_uiGridWidth.get());
        return layer;
    }
    for (uint group = 0; group < 2; ++group) {
        auto& array = EditGroupLayerArray(static_cast<VisibilityGroup>(group));
        array.push_back(Layer(uiLayerID, array.size()));
        if (group == static_cast<uint>(eGroup))
            array.back().Initialize(m_uiPlotCount.get(), m_uiGridWidth.get());
    }
    InitializeVisibilityLayer();
    return layers.back();
}

// Linux XP2 RVA 0x2bbb630
Instance::Layer * Instance::FindLayer(VisibilityGroup eGroup, uint uiLayerID) {
    if (eGroup != EXPLICIT) {
        if (eGroup != COMBINED) return nullptr;
        for (auto it = m_aCombinedLayers.edit().begin(); it != m_aCombinedLayers.edit().end(); ++it)
            if (it->m_id == uiLayerID) return it;
        return nullptr;
    }
    for (auto it = m_aExplicitLayers.edit().begin(); it != m_aExplicitLayers.edit().end(); ++it)
        if (it->m_id == uiLayerID) return it;
    return nullptr;
}

// Linux XP2 RVA 0x2bbb800
const Instance::Layer * Instance::FindLayer(VisibilityGroup eGroup, uint uiLayerID) const {
    if (eGroup != EXPLICIT) {
        if (eGroup != COMBINED) return nullptr;
        const auto& layers = m_aCombinedLayers.get();
        for (auto it = layers.begin(); it != layers.end(); ++it)
            if (it->m_id == uiLayerID) return it;
        return nullptr;
    }
    const auto& layers = m_aExplicitLayers.get();
    for (auto it = layers.begin(); it != layers.end(); ++it)
        if (it->m_id == uiLayerID) return it;
    return nullptr;
}

// Linux XP2 RVA 0x2bc5980
Instance::Layer * Instance::EditLayerIndex(VisibilityGroup eGroup, uint uiLayerIndex) {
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

// Linux XP2 RVA 0x27f50c0
const Instance::Layer * Instance::GetLayerIndex(VisibilityGroup eGroup, uint uiLayerIndex) const {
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

// Linux XP2 RVA 0x2bbb7d0
bool Instance::IsGroupLayerVisible(VisibilityGroup eGroup, uint uiPlotIndex, uint uiLayerID) const {
    const auto* layer = FindLayer(eGroup, uiLayerID);
    return layer && layer->GetCount(uiPlotIndex) > 0;
}

// Linux XP2 RVA 0x2bbb890
bool Instance::IsGroupLayerIndexVisible(VisibilityGroup eGroup, uint uiPlotIndex, uint uiLayerIndex) const {
    const auto* layer = GetLayerIndex(eGroup, uiLayerIndex);
    return layer && layer->GetCount(uiPlotIndex) > 0;
}

// Linux XP2 RVA 0x2bc54c0
uint Instance::GetLayerIDIndex(uint uiLayerID) const {
    const auto* layer = FindLayer(EXPLICIT, uiLayerID);
    return layer ? layer->GetIndex() : ~0u;
}

// Linux XP2 RVA 0x2bc5930
uint Instance::GetLayerIndexID(uint uiIndex) const {
    const auto& layers = m_aExplicitLayers.get();
    return uiIndex < layers.size() ? layers[uiIndex].m_id : ~0u;
}

// Linux XP2 RVA 0x2bbb8c0
uint Instance::GetAdjacentRevealedCount(int iX, int iY) const {
    uint count = 0;
    for (int i = 0; i < 6; ++i) {
        const auto coord = Map::GetAdjacentPlotCoord(iX, iY, static_cast<DirectionTypes>(i), m_uiGridWidth.get(),
                                                     m_uiGridHeight.get(), m_bWrapX.get(), m_bWrapY.get());
        if (coord.IsValid() && IsRevealed(coord)) ++count;
    }
    return count;
}

// Linux XP2 RVA 0x2bbb950
uint Instance::GetAdjacentNonRevealedCount(int iX, int iY) const {
    uint count = 0;
    for (int i = 0; i < 6; ++i) {
        const auto coord = Map::GetAdjacentPlotCoord(iX, iY, static_cast<DirectionTypes>(i), m_uiGridWidth.get(),
                                                     m_uiGridHeight.get(), m_bWrapX.get(), m_bWrapY.get());
        if (coord.IsValid() && !IsRevealed(coord)) ++count;
    }
    return count;
}

// Linux XP2 RVA 0x2bbb9e0
bool Instance::IsVisible(const Unit::Instance * pkUnit) const {
    if (pkUnit) {
        PlotCoord kLocation = pkUnit->GetLocation();
        if (kLocation.IsValid() && IsVisible(kLocation)) {
            if (pkUnit->GetOwner() == m_ePlayer || !pkUnit->HasHiddenVisibility() ||
                IsLayerVisible(kLocation, m_pkParent->GetHiddenVisibilityLayerID(static_cast<HiddenVisibilityTypes>(0)))) {
                const auto* pUnitDef = pkUnit->GetDefinition();
                if (pUnitDef) {
                    if (pkUnit->GetDefinition()->IsTeamVisibility()) {
                        if (pkUnit->GetOwner() != m_ePlayer) return false;
                    }
                    return true;
                }
            }
        }
    }
    return false;
}

// Linux XP2 RVA 0x2bbbac0
RevealedState Instance::GetRevealedState(const Unit::Instance * pkUnit) const {
    if (pkUnit != nullptr) {
        const PlotCoord kLocation = pkUnit->GetLocation();
        if (kLocation.IsValid() && IsRevealed(kLocation)) {
            if (IsVisible(pkUnit))
                return RevealedState::VISIBLE;
            return RevealedState::REVEALED;
        }
    }
    return RevealedState::HIDDEN;
}

// Linux XP2 RVA 0x2bbbb30
uint Instance::GetNumRevealedHexes() {
    if (m_bCachedNumRevealedHexesOld.get()) {
        uint count = 0;
        for (bool revealed : GetGroupRevealedStateArray(COMBINED))
            if (revealed) ++count;
        m_uiCachedNumRevealedHexes = count;
        m_bCachedNumRevealedHexesOld = false;
    }
    return m_uiCachedNumRevealedHexes.get();
}

// Linux XP2 RVA 0x2bbbbd0
bool Instance::AddOutgoingVisibility(PlayerTypes ePlayer) {
    if (!m_pkParent->IsValid(ePlayer)) return false;
    for (auto& entry : m_aOutgoingVisibility.edit()) {
        if (entry.ePlayer == ePlayer) {
            ++entry.uCount;
            return false;
        }
    }
    const PlayerTypeCount entry{ePlayer, 1};
    m_aOutgoingVisibility.edit().push_back(entry);
    return true;
}

// Linux XP2 RVA 0x2bbbc60
bool Instance::RemoveOutgoingVisibility(PlayerTypes ePlayer) {
    auto& entries = m_aOutgoingVisibility.edit();
    for (auto it = entries.begin(); it != entries.end(); ++it) {
        if (it->ePlayer != ePlayer) continue;
        if (it->uCount == 1) {
            entries.erase(it);
            return true;
        }
        --it->uCount;
        return false;
    }
    return false;
}

// Linux XP2 RVA 0x2bbbcd0
bool Instance::HasOutgoingVisibilityTo(PlayerTypes ePlayer) const {
    if (!m_pkParent->IsValid(ePlayer)) return false;
    if (GetPlayerID() == ePlayer) return true;
    for (const auto& entry : m_aOutgoingVisibility.get())
        if (entry.ePlayer == ePlayer) return true;
    return false;
}

// Linux XP2 RVA 0x2bbbd40
bool Instance::AddOutgoingVisibilityBlocker(PlayerTypes ePlayer) {
    if (!m_pkParent->IsValid(ePlayer)) return false;
    for (auto& entry : m_aOutgoingVisibilityBlockers.edit()) {
        if (entry.ePlayer == ePlayer) {
            ++entry.uCount;
            return false;
        }
    }
    const PlayerTypeCount entry{ePlayer, 1};
    m_aOutgoingVisibilityBlockers.edit().push_back(entry);
    return true;
}

// Linux XP2 RVA 0x2bbbdd0
bool Instance::RemoveOutgoingVisibilityBlocker(PlayerTypes ePlayer) {
    auto& entries = m_aOutgoingVisibilityBlockers.edit();
    for (auto it = entries.begin(); it != entries.end(); ++it) {
        if (it->ePlayer != ePlayer) continue;
        if (it->uCount == 1) {
            entries.erase(it);
            return true;
        }
        --it->uCount;
        return false;
    }
    return false;
}

// Linux XP2 RVA 0x2bbbe40
bool Instance::HasOutgoingVisibilityBlocker(PlayerTypes ePlayer) const {
    if (!m_pkParent->IsValid(ePlayer)) return false;
    if (GetPlayerID() == ePlayer) return false;
    for (const auto& entry : m_aOutgoingVisibilityBlockers.get())
        if (entry.ePlayer == ePlayer) return true;
    return false;
}

// Linux XP2 RVA 0x2bba970
bool Instance::Layer::Write(::Serialization::OStream & writeTo) const {
    writeTo.operator<<(m_id);
    writeTo.operator<<(m_uiIndex);
    writeTo.operator<<(m_uiCount);
    writeTo.operator<<(m_uiGridWidth);
    WriteCountData(writeTo);
    return true;
}

// Linux XP2 RVA 0x2bba9e0
bool Instance::Layer::Read(::Serialization::IStream & loadFrom) {
    loadFrom.operator>>(m_id);
    loadFrom.operator>>(m_uiIndex);
    loadFrom.operator>>(m_uiCount);
    loadFrom.operator>>(m_uiGridWidth);
    Initialize(m_uiCount, m_uiGridWidth);
    ReadCountData(loadFrom);
    return true;
}

// Linux XP2 RVA 0x2bbb780
Instance::Layer::EntryType Instance::ChangeGroupVisibilityCount(VisibilityGroup eGroup, uint uiPlotIndex, int iDelta) {
    return m_aPlotVisibilityLayers[eGroup]->ChangeCount(uiPlotIndex, iDelta);
}

// Linux XP2 RVA 0x2bbb7a0
Instance::Layer::EntryType Instance::ChangeGroupVisibilityCount(VisibilityGroup eGroup, uint uiPlotIndex, int iDelta, uint uiLayerID) {
    auto* layer = FindLayer(eGroup, uiLayerID);
    return layer ? layer->ChangeCount(uiPlotIndex, iDelta) : 0;
}

// Linux XP2 RVA 0x2bc54a0
void Instance::SetGroupVisibilityCount(VisibilityGroup eGroup, uint uiPlotIndex, int iCount) {
    if (eGroup == EXPLICIT || eGroup == COMBINED) m_aPlotVisibilityLayers[eGroup]->SetCount(uiPlotIndex, iCount);
}

// Linux XP2 RVA 0x2bc54f0
Instance::Layer::EntryType * Instance::EditLayerIndexEntry(VisibilityGroup eGroup, uint uiPlotIndex, uint uiLayerIndex) {
    auto* layer = EditLayerIndex(eGroup, uiLayerIndex);
    return layer ? layer->GetEntry(uiPlotIndex) : nullptr;
}

// Linux XP2 RVA 0x2bc5530
Instance::Layer::EntryType * Instance::EditLayerEntry(VisibilityGroup eGroup, uint uiPlotIndex, uint uiLayerID) {
    auto* layer = FindLayer(eGroup, uiLayerID);
    return layer ? layer->GetEntry(uiPlotIndex) : nullptr;
}

} // namespace GameCore::Map::Player::Visibility
