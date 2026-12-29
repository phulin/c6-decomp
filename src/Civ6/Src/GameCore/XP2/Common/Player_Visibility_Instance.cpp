#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Types.h"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_EconomicManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_RandomEvents.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Sight.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeUtility.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Memory.h"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.h"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"
#include "Reconstruction/inc/String/Base.hpp"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "CivTech/Libs/String/Common/String_Buffer.h"
#include "CivTech/Libs/Types/Types_Array.h"
#include "CivTech/Libs/Types/Types_Pair.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Reconstruction/auto/Serialization/Functions.inl"
#include "CivTech/Libs/Types/Types_FastDelegate.h"
#include "Reconstruction/inc/AutoVariable/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Reconstruction/inc/GameCore/Map/Functions.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Reconstruction/inc/GameCore/Types/Functions.hpp"
#include <algorithm>
#include "Reconstruction/inc/Serialization/Functions.hpp"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Reconstruction/inc/FAutoVariableBase.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_FalloutManager.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Resource_Builder.h"
#include "Civ6/Src/GameCore/XP2/Common/Route_Builder.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_MakeTradeRoute.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_RockBand.h"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AiScoutUse.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resolution.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Discussion.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.h"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "Civ6/Src/GameCore/Shared/Utilities.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"
#include "Civ6/Src/GameCore/Core/Common/City_IInstance.h"
#include "Civ6/Src/GameCore/Shared/Base/CityOperations/City_Operations_Build.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Power.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Resources.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Utility.h"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"
#include "Civ6/Src/GameCore/Shared/Optional.h"
#include "Civ6/Src/GameCore/Shared/Random.h"
#include "Civ6/Src/GameCore/Shared/SharedParameters.h"
#include "Reconstruction/src/GameCore/Types/Functions.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Archaeology.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Espionage.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Experience.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_GreatPerson.h"
#include "Reconstruction/src/GameCore/Unit/HeroAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_BaseHandler.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.h"
#include "CivTech/Libs/Types/Types_BaseMath.h"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.h"
#include "CivTech/Libs/Types/Types_BlockAllocator.h"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.parts/BuildQueue.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/City_CInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Citizens.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Combat.h"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.parts/CulturalIdentity.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Culture.parts/Culture.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Gold.h"
#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_BaseHandler.h"
#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_Request.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.hpp"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_MapComponentIDVector.h"
#include "Reconstruction/auto/GameCore/Map/Functions.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/Core/Common/Unit_CInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Hero.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Trade.h"

#include "Reconstruction/inc/GameCore/Map/Player/Visibility/Functions.hpp"
namespace GameCore::Map::Player::Visibility {
inline ::Serialization::OStream& operator<<(::Serialization::OStream& stream, const Instance::Layer& value) {
    value.Write(stream);
    return stream;
}
}
namespace GameCore::Map::Player::Visibility {
inline ::Serialization::IStream& operator>>(::Serialization::IStream& stream, Instance::Layer& value) {
    value.Read(stream);
    return stream;
}
}

#include "Reconstruction/src/AutoVariable/ToString.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Contract.h"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Eras.h"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Instance.parts/Instance.auto.inl"
#include "CivTech/Libs/Platform/MultiPlatform/Platform_TBBJobManager.h"
#include "CivTech/Libs/Platform/Common/Platform_JobManager.h"

namespace Serialization {

static const int CurrentVersion = 6;

// Linux XP2 RVA 0x2bba130
OStream& operator<<(OStream& stream, const GameCore::Map::Player::Visibility::Instance& value) {
    stream << CurrentVersion;
    EnumToStream(stream, value.m_ePlayer);
#ifndef _WIN32
    stream << value.m_uiCachedNumRevealedHexes;
    stream << value.m_bCachedNumRevealedHexesOld;
#else
    stream << const_cast<GameCore::Map::Player::Visibility::Instance &>(value).GetNumRevealedHexes();
    stream << false;
#endif
    WriteArray(stream, &value.m_pbPlayerRevealed.get().front(), value.m_pbPlayerRevealed.get().size());
    stream << value.m_aExplicitLayers;
    stream << value.m_aOutgoingVisibility;
    stream << value.m_aOutgoingVisibilityBlockers;
    return stream;
}

// Linux XP2 RVA 0x2bba1e0
IStream& operator>>(IStream& stream, GameCore::Map::Player::Visibility::Instance& value) {
    int version;
    stream >> version;
    EnumFromStream(stream, value.m_ePlayer);
#ifndef _WIN32
    ReadVersioned(stream, value.m_uiCachedNumRevealedHexes.edit(), version, 3, 0);
    ReadVersioned(stream, value.m_bCachedNumRevealedHexesOld.edit(), version, 3, false);
#else
    uint numRevealedHexes;
    ReadVersioned(stream, numRevealedHexes, version, 3, 0);
    bool numRevealedHexesOld;
    ReadVersioned(stream, numRevealedHexesOld, version, 3, false);
#endif
    ReadArray(stream, &value.m_pbPlayerRevealed.edit().front(), value.m_pbPlayerRevealed.edit().size());

    if (version >= 2) {
        stream >> value.m_aExplicitLayers;
        auto& aCombinedLayer = value.m_aCombinedLayers.edit();
        aCombinedLayer.clear();
        const auto& explicitLayers = value.m_aExplicitLayers.get();
        for (auto iter = explicitLayers.begin(); iter != explicitLayers.end(); ++iter) {
            const auto& kLayer = *iter;
            aCombinedLayer.push_back(GameCore::Map::Player::Visibility::Instance::Layer(
                kLayer.m_id, aCombinedLayer.size()));
        }
        value.Validate();
        value.InitializeVisibilityLayer();
    } else {
        uint layerCount;
        stream >> layerCount;
        for (uint i = 0; i < layerCount; ++i) {
            uint layerID;
            stream >> layerID;
            value.AddLayer(GameCore::Map::Player::Visibility::EXPLICIT, layerID).ReadCountData(stream);
        }
    }

    if (version == 4) {
        GameCore::Map::Player::Visibility::SharedVisibilityPlayerList importTemp;
        stream >> importTemp;
        for (GameCore::PlayerTypes& ePlayer : importTemp) {
            GameCore::Map::Player::Visibility::PlayerTypeCount newCount;
            newCount.ePlayer = ePlayer;
            newCount.uCount = 1;
            value.m_aOutgoingVisibility.edit().push_back(newCount);
        }
    } else if (version >= 5) {
        stream >> value.m_aOutgoingVisibility.edit();
    }

    if (version >= 6) {
        stream >> value.m_aOutgoingVisibilityBlockers.edit();
    }
    return stream;
}

} // namespace Serialization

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

} // namespace GameCore::Map

namespace GameCore::Map::Player::Visibility {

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
            C6_SRC_XP2_COMMON("Player_Visibility_Instance.cpp"),
            206, 51, 0) EntryType[uiPlotCount];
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

// Linux XP2 RVA 0x2bbab70
Instance::Instance()
    : m_syncArchive(*this, AutoVariableString("Visibility::Instance"), AutoVariable::GetSyncManager()),
      m_pkParent(nullptr),
      m_ePlayer(PlayerTypes::NO_PLAYER),
      m_uiPlotCount(AutoVariableString("m_uiPlotCount"), m_syncArchive, uint(0), false),
      m_uiGridWidth(AutoVariableString("m_uiGridWidth"), m_syncArchive, uint(0), false),
      m_uiGridHeight(AutoVariableString("m_uiGridHeight"), m_syncArchive, uint(0), false),
#ifndef _WIN32
      m_uiCachedNumRevealedHexes(AutoVariableString("m_uiCachedNumRevealedHexes"), m_syncArchive, uint(0), false),
#endif
      m_bWrapX(AutoVariableString("m_bWrapX"), m_syncArchive, false, false),
      m_bWrapY(AutoVariableString("m_bWrapY"), m_syncArchive, false, false),
#ifndef _WIN32
      m_bCachedNumRevealedHexesOld(AutoVariableString("m_bCachedNumRevealedHexesOld"), m_syncArchive, false, false),
#endif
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
#ifndef _WIN32
    m_bCachedNumRevealedHexesOld = false;
    m_uiCachedNumRevealedHexes = 0;
#endif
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

// Linux XP2 RVA 0x2bbb7d0
bool Instance::IsGroupLayerVisible(VisibilityGroup eGroup, uint uiPlotIndex, uint uiLayerID) const {
    const auto* layer = FindLayer(eGroup, uiLayerID);
    return layer && layer->GetCount(uiPlotIndex) > 0;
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
                if (pUnitDef != nullptr) {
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

#ifndef _WIN32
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
#else
uint Instance::GetNumRevealedHexes() {
    uint count = 0;
    for (const auto & revealed : GetGroupRevealedStateArray(COMBINED)) {
        if (revealed) ++count;
    }
    return count;
}
#endif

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
        return entry.ePlayer != ePlayer ? false : true;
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

} // namespace GameCore::Map::Player::Visibility

#include "Reconstruction/inc/AutoVariableBodies.hpp"

namespace Serialization {

// Linux XP2 RVA 0x2bba610
OStream& operator<<(OStream& stream, const GameCore::Map::Player::Visibility::PlayerTypeCount& value) {
    stream << CurrentVersion;
    EnumToStream(stream, value.ePlayer);
    stream << value.uCount;
    return stream;
}

// Linux XP2 RVA 0x2bba650
IStream& operator>>(IStream& stream, GameCore::Map::Player::Visibility::PlayerTypeCount& value) {
    int version;
    stream >> version;
    EnumFromStream(stream, value.ePlayer);
    ReadVersioned(stream, value.uCount, version, 5, 0);
    return stream;
}

} // namespace Serialization

namespace GameCore::Map::Player::Visibility {

// Linux XP2 RVA 0x2bba830
AutoVariableString Instance::Layer::toString() const {
    AutoVariableString text;
    text += "ID=";
    text << m_id;
    text += ", Index=";
    text << m_uiIndex;
    text += ", Count=";
    text << m_uiCount;
    text += ", GridWidth=";
    text << m_uiGridWidth;
    text += ", VisibilityCount={";
    for (size_t i = 0; i < m_uiCount; ++i) {
        if (i != 0) text += ", ";
        text << m_pCount[i];
    }
    text += "}";
    return text;
}

} // namespace GameCore::Map::Player::Visibility

// Linux XP2 RVA 0x2bba7e0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Map::Player::Visibility::Instance::Layer & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}

// Linux XP2 RVA 0x2bba6b0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Map::Player::Visibility::PlayerTypeCount & readFrom) {
    saveTo << readFrom.ePlayer;
    saveTo.append(",");
    saveTo << readFrom.uCount;
    return saveTo;
}

namespace GameCore::Map::Player::Visibility {

// Linux XP2 RVA 0x2bbb740
Instance::LayerArray & Instance::EditGroupLayerArray(VisibilityGroup eGroup) {
    return eGroup == EXPLICIT ? m_aExplicitLayers.edit() : m_aCombinedLayers.edit();
}

// Linux XP2 RVA 0x2bbb890
bool Instance::IsGroupLayerIndexVisible(VisibilityGroup eGroup, uint uiPlotIndex, uint uiLayerIndex) const {
    const auto* layer = GetLayerIndex(eGroup, uiLayerIndex);
    return layer && layer->GetCount(uiPlotIndex) > 0;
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

} // namespace GameCore::Map::Player::Visibility
