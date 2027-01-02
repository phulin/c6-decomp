#pragma once
namespace GameCore::Exports { class PlayerVisibility; }

#include <utility>

class AutoVariableString;
class FAutoVariableBase;
namespace GameCore::Cache::Map::Player::Visibility { class Instance; }
namespace GameCore::Map::Player::Visibility { class Builder; }
namespace GameCore::Map::Player::Visibility { class Manager; }
namespace GameCore::Map::Player::Visibility { struct PlayerTypeCount; }
namespace GameCore { struct PlotCoord; }
namespace GameCore::Unit { class Instance; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Types.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"

namespace GameCore::Map::Player::Visibility { class Instance; }
namespace Serialization {
Serialization::OStream & operator<<(Serialization::OStream &, const GameCore::Map::Player::Visibility::Instance &);
Serialization::IStream & operator>>(Serialization::IStream &, GameCore::Map::Player::Visibility::Instance &);
}

namespace GameCore::Map::Player::Visibility {

class Instance {
    friend class ::GameCore::Exports::PlayerVisibility;
    friend ::Serialization::OStream & ::Serialization::operator<<(::Serialization::OStream &, const GameCore::Map::Player::Visibility::Instance &);
    friend ::Serialization::IStream & ::Serialization::operator>>(::Serialization::IStream &, GameCore::Map::Player::Visibility::Instance &);
    friend class GameCore::Cache::Map::Player::Visibility::Instance;
    friend class Manager;
    friend class Builder;
public:
    class Layer;
private:
    using LayerArray = ::Types::Vector<GameCore::Map::Player::Visibility::Instance::Layer, ::Types::LinearAlloc::DefaultInline<GameCore::Map::Player::Visibility::Instance::Layer, 8, 51, 0> >;
public:
    class Layer {
        friend class Instance;
        friend class Manager;
        friend class GameCore::Cache::Map::Player::Visibility::Instance;
    public:
        using EntryType = int16;
        uint m_id;
    private:
        uint m_uiIndex;
        uint m_uiCount;
        uint m_uiGridWidth;
        GameCore::Map::Player::Visibility::Instance::Layer::EntryType * m_pCount;
    public:
        // XP2 declaration 0x2bbfb90
        Layer();
        // XP2 declaration 0x2bbc0d0
        Layer(uint id, uint index);
        // XP2 declaration 0x2bbaa40
        ~Layer();
        // XP2 declaration 0x2bbc980
        Layer(GameCore::Map::Player::Visibility::Instance::Layer && rhs);
        GameCore::Map::Player::Visibility::Instance::Layer & operator=(GameCore::Map::Player::Visibility::Instance::Layer &&);
        // XP2 declaration 0x2bbaa80
        void Initialize(uint uiPlotCount, uint uiGridWidth);
        // XP2 declaration 0x2bbaa50
        void Destroy();
        // XP2 declaration 0x27be1c0
        bool IsInitialized() const;
        // XP2 declaration 0x2bc5970
        uint GetIndex() const;
        // XP2 declaration 0x2005450
        GameCore::Map::Player::Visibility::Instance::Layer::EntryType GetCount(uint uiPlotIndex) const;
        GameCore::Map::Player::Visibility::Instance::Layer::EntryType GetCount(const GameCore::PlotCoord &) const;
        // XP2 declaration 0x27f5110
        uint GetSize() const;
        // XP2 declaration 0x2bbab00
        void Clear(GameCore::Map::Player::Visibility::Instance::Layer::EntryType iValue);
        // XP2 declaration 0x2bba9e0
        bool Read(::Serialization::IStream & loadFrom);
        // XP2 declaration 0x2bba5f0
        bool ReadCountData(::Serialization::IStream & loadFrom);
        // XP2 declaration 0x2bba970
        bool Write(::Serialization::OStream & writeTo) const;
        // XP2 declaration 0x2bbab40
        void MoveCopy(GameCore::Map::Player::Visibility::Instance::Layer && rhs);
        // XP2 declaration 0x2bba830
        AutoVariableString toString() const;
    private:
        Layer(const GameCore::Map::Player::Visibility::Instance::Layer &);
        GameCore::Map::Player::Visibility::Instance::Layer & operator=(const GameCore::Map::Player::Visibility::Instance::Layer &);
        // XP2 declaration 0x2bbc610
        GameCore::Map::Player::Visibility::Instance::Layer::EntryType ChangeCount(uint uiPlotIndex, int iDelta);
        // XP2 declaration 0x2bbab20
        bool WriteCountData(::Serialization::OStream & writeTo) const;
        // XP2 declaration 0x2bbc5a0
        void SetCount(uint uiPlotIndex, int iCount);
        const GameCore::Map::Player::Visibility::Instance::Layer::EntryType * GetEntry(uint) const;
        // XP2 declaration 0x2bc59e0
        GameCore::Map::Player::Visibility::Instance::Layer::EntryType * GetEntry(uint uiPlotIndex);
    };
protected:
    FAutoArchiveClassContainer<GameCore::Map::Player::Visibility::Instance> m_syncArchive;
    GameCore::Map::Player::Visibility::Manager * m_pkParent;
    GameCore::PlayerTypes m_ePlayer;
    FAutoVariable<unsigned int, GameCore::Map::Player::Visibility::Instance> m_uiPlotCount;
    FAutoVariable<unsigned int, GameCore::Map::Player::Visibility::Instance> m_uiGridWidth;
    FAutoVariable<unsigned int, GameCore::Map::Player::Visibility::Instance> m_uiGridHeight;
#ifndef _WIN32 // the Windows library counts them on every call
    FAutoVariable<unsigned int, GameCore::Map::Player::Visibility::Instance> m_uiCachedNumRevealedHexes;
#endif
    FAutoVariable<bool, GameCore::Map::Player::Visibility::Instance> m_bWrapX;
    FAutoVariable<bool, GameCore::Map::Player::Visibility::Instance> m_bWrapY;
#ifndef _WIN32
    FAutoVariable<bool, GameCore::Map::Player::Visibility::Instance> m_bCachedNumRevealedHexesOld;
#endif
    GameCore::Map::Player::Visibility::Instance::Layer * m_aPlotVisibilityLayers[2];
    FAutoVariable<::Types::Vector<bool, ::Types::LinearAlloc::Default<1, 0> >, GameCore::Map::Player::Visibility::Instance> m_pbPlayerRevealed;
    FAutoVariable<::Types::Vector<GameCore::Map::Player::Visibility::Instance::Layer, ::Types::LinearAlloc::DefaultInline<GameCore::Map::Player::Visibility::Instance::Layer, 8, 51, 0> >, GameCore::Map::Player::Visibility::Instance> m_aExplicitLayers;
    FAutoVariable<::Types::Vector<GameCore::Map::Player::Visibility::Instance::Layer, ::Types::LinearAlloc::DefaultInline<GameCore::Map::Player::Visibility::Instance::Layer, 8, 51, 0> >, GameCore::Map::Player::Visibility::Instance> m_aCombinedLayers;
    FAutoVariable<::Types::Vector<GameCore::Map::Player::Visibility::PlayerTypeCount, ::Types::LinearAlloc::Default<1, 0> >, GameCore::Map::Player::Visibility::Instance> m_aOutgoingVisibilityBlockers;
    FAutoVariable<::Types::Vector<GameCore::Map::Player::Visibility::PlayerTypeCount, ::Types::LinearAlloc::Default<1, 0> >, GameCore::Map::Player::Visibility::Instance> m_aOutgoingVisibility;
    bool m_bIsInitialized;
public:
    // XP2 declaration 0x2bbab70
    Instance();
    // XP2 declaration 0x2bbb130
    ~Instance();
    // XP2 declaration 0x2bbb2f0
    bool Initialize(GameCore::Map::Player::Visibility::Manager * pkParent, GameCore::PlayerTypes ePlayer, uint uiGridWidth, uint uiGridHeight, bool bWrapX, bool bWrapY);
    // XP2 declaration 0x2bba5a0
    void InitializeVisibilityLayer();
    // XP2 declaration 0x2bbb6d0
    void Uninitialize();
    bool IsInitialized() const;
    // XP2 declaration 0x2bbb280
    void Destroy();
    // XP2 declaration 0x2bba4c0
    void Validate();
    // XP2 declaration 0x27f5080
    GameCore::PlayerTypes GetPlayerID() const;
    // XP2 declaration 0x28e04c0
    GameCore::Map::Player::Visibility::Manager & GetParent() const;
    // XP2 declaration 0x2bc5580
    const GameCore::Map::Player::Visibility::SharedVisibilityPlayerCount & GetOutgoingVisibility() const;
    // XP2 declaration 0x2bbbbd0
    bool AddOutgoingVisibility(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x2bbbc60
    bool RemoveOutgoingVisibility(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x2bbbcd0
    bool HasOutgoingVisibilityTo(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x2bc5590
    const GameCore::Map::Player::Visibility::SharedVisibilityPlayerCount & GetOutgoingVisibilityBlockers() const;
    // XP2 declaration 0x2bbbd40
    bool AddOutgoingVisibilityBlocker(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x2bbbdd0
    bool RemoveOutgoingVisibilityBlocker(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x2bbbe40
    bool HasOutgoingVisibilityBlocker(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x2c918e0
    bool IsValid(uint uiPlotIndex) const;
    // XP2 declaration 0x2c91870
    bool IsValid(const GameCore::PlotCoord & kCoord) const;
    // XP2 declaration 0x2c918b0
    bool IsValid(int iX, int iY) const;
    // XP2 declaration 0x2036a70
    bool IsRevealed(uint uiPlotIndex) const;
    // XP2 declaration 0x1fe2370
    bool IsRevealed(const GameCore::PlotCoord & kCoord) const;
    // XP2 declaration 0x2849c10
    bool IsRevealed(int iX, int iY) const;
    uint GetAdjacentRevealedCount(const GameCore::PlotCoord &) const;
    // XP2 declaration 0x2bbb8c0
    uint GetAdjacentRevealedCount(int iX, int iY) const;
    // XP2 declaration 0x294ad30
    uint GetAdjacentNonRevealedCount(const GameCore::PlotCoord & kCoord) const;
    // XP2 declaration 0x2bbb950
    uint GetAdjacentNonRevealedCount(int iX, int iY) const;
    // XP2 declaration 0x2bc5510
    bool IsRevealedToGroup(GameCore::Map::Player::Visibility::VisibilityGroup eGroup, uint uiPlotIndex) const;
    bool IsRevealedToGroup(GameCore::Map::Player::Visibility::VisibilityGroup, const GameCore::PlotCoord &) const;
    bool IsRevealedToGroup(GameCore::Map::Player::Visibility::VisibilityGroup, int, int) const;
    // XP2 declaration 0x2bc5920
    GameCore::Map::Player::Visibility::Instance::Layer::EntryType GetVisibilityCount(uint uiPlotIndex) const;
    // XP2 declaration 0x2d61ee0
    GameCore::Map::Player::Visibility::Instance::Layer::EntryType GetVisibilityCount(const GameCore::PlotCoord & kCoord) const;
    // XP2 declaration 0x213d300
    bool IsVisible(uint uiPlotIndex) const;
    // XP2 declaration 0x2004030
    bool IsVisible(const GameCore::PlotCoord & kCoord) const;
    // XP2 declaration 0x294ac50
    bool IsVisible(int iX, int iY) const;
    // XP2 declaration 0x26b1230
    GameCore::RevealedState GetRevealedState(uint uiPlotIndex) const;
    // XP2 declaration 0x26b0ce0
    GameCore::RevealedState GetRevealedState(const GameCore::PlotCoord & kCoord) const;
    // XP2 declaration 0x28bdf50
    GameCore::RevealedState GetRevealedState(int iX, int iY) const;
    // XP2 declaration 0x2bbb9e0
    bool IsVisible(const GameCore::Unit::Instance * pkUnit) const;
    // XP2 declaration 0x2bbbac0
    GameCore::RevealedState GetRevealedState(const GameCore::Unit::Instance * pkUnit) const;
    // XP2 declaration 0x27bd880
    GameCore::Map::Player::Visibility::Instance::Layer::EntryType GetVisibilityCount(uint uiPlotIndex, uint uiLayerID) const;
    GameCore::Map::Player::Visibility::Instance::Layer::EntryType GetVisibilityCount(const GameCore::PlotCoord &, uint) const;
    // XP2 declaration 0x28e1500
    bool IsLayerVisible(uint uiPlotIndex, uint uiLayerID) const;
    // XP2 declaration 0x28e04a0
    bool IsLayerVisible(const GameCore::PlotCoord & kCoord, uint uiLayerID) const;
    // XP2 declaration 0x2c91910
    bool IsLayerVisible(int iX, int iY, uint uiLayerID) const;
    bool IsLayerIndexVisible(uint, uint) const;
    bool IsLayerIndexVisible(const GameCore::PlotCoord &, uint) const;
    bool IsLayerIndexVisible(int, int, uint) const;
    // XP2 declaration 0x2bc5550
    GameCore::Map::Player::Visibility::Instance::Layer::EntryType GetGroupVisibilityCount(GameCore::Map::Player::Visibility::VisibilityGroup eGroup, uint uiPlotIndex) const;
    GameCore::Map::Player::Visibility::Instance::Layer::EntryType GetGroupVisibilityCount(GameCore::Map::Player::Visibility::VisibilityGroup, const GameCore::PlotCoord &) const;
    GameCore::Map::Player::Visibility::Instance::Layer::EntryType GetGroupLayerVisibilityCount(GameCore::Map::Player::Visibility::VisibilityGroup, uint, uint) const;
    GameCore::Map::Player::Visibility::Instance::Layer::EntryType GetGroupLayerVisibilityCount(GameCore::Map::Player::Visibility::VisibilityGroup, const GameCore::PlotCoord &, uint) const;
    // XP2 declaration 0x2bba5e0
    GameCore::Map::Player::Visibility::Instance::Layer & AddLayer(GameCore::Map::Player::Visibility::VisibilityGroup eGroup, uint uiLayerID);
    // XP2 declaration 0x2bbb7d0
    bool IsGroupLayerVisible(GameCore::Map::Player::Visibility::VisibilityGroup eGroup, uint uiPlotIndex, uint uiLayerID) const;
    // XP2 declaration 0x2bbb890
    bool IsGroupLayerIndexVisible(GameCore::Map::Player::Visibility::VisibilityGroup eGroup, uint uiPlotIndex, uint uiLayerIndex) const;
    // XP2 declaration 0x2bc5570
    uint GetLayerCount() const;
    // XP2 declaration 0x2bc5930
    uint GetLayerIndexID(uint uiIndex) const;
    // XP2 declaration 0x2bc54c0
    uint GetLayerIDIndex(uint uiLayerID) const;
    // XP2 declaration 0x2bbbb30
#ifdef _WIN32
    uint GetNumRevealedHexes() const;
#else
    uint GetNumRevealedHexes();
#endif
    // XP2 declaration 0x2bba740
    AutoVariableString toString() const;
protected:
    // XP2 declaration 0x2a4fea0
    void SetGroupRevealed(GameCore::Map::Player::Visibility::VisibilityGroup eGroup, uint uiPlotIndex, bool bState);
    void SetGroupRevealed(GameCore::Map::Player::Visibility::VisibilityGroup, const GameCore::PlotCoord &, bool);
    GameCore::Map::Player::Visibility::RevealedStateArray & EditGroupRevealedStateArray(GameCore::Map::Player::Visibility::VisibilityGroup);
    // XP2 declaration 0x1fe6b40
    const GameCore::Map::Player::Visibility::RevealedStateArray & GetGroupRevealedStateArray(GameCore::Map::Player::Visibility::VisibilityGroup eGroup) const;
    // XP2 declaration 0x2bbb780
    GameCore::Map::Player::Visibility::Instance::Layer::EntryType ChangeGroupVisibilityCount(GameCore::Map::Player::Visibility::VisibilityGroup eGroup, uint uiPlotIndex, int iDelta);
    // XP2 declaration 0x2bbb7a0
    GameCore::Map::Player::Visibility::Instance::Layer::EntryType ChangeGroupVisibilityCount(GameCore::Map::Player::Visibility::VisibilityGroup eGroup, uint uiPlotIndex, int iDelta, uint uiLayerID);
    // XP2 declaration 0x2bc54a0
    void SetGroupVisibilityCount(GameCore::Map::Player::Visibility::VisibilityGroup eGroup, uint uiPlotIndex, int iCount);
    void SetGroupVisibilityCount(GameCore::Map::Player::Visibility::VisibilityGroup, uint, int, uint);
    // XP2 declaration 0x2bbb740
    GameCore::Map::Player::Visibility::Instance::LayerArray & EditGroupLayerArray(GameCore::Map::Player::Visibility::VisibilityGroup eGroup);
    // XP2 declaration 0x2bbb760
    const GameCore::Map::Player::Visibility::Instance::LayerArray & GetGroupLayerArray(GameCore::Map::Player::Visibility::VisibilityGroup eGroup) const;
    const GameCore::Map::Player::Visibility::Instance::Layer::EntryType * GetLayerEntry(GameCore::Map::Player::Visibility::VisibilityGroup, uint, uint) const;
    // XP2 declaration 0x2bc5530
    GameCore::Map::Player::Visibility::Instance::Layer::EntryType * EditLayerEntry(GameCore::Map::Player::Visibility::VisibilityGroup eGroup, uint uiPlotIndex, uint uiLayerID);
    const GameCore::Map::Player::Visibility::Instance::Layer::EntryType * GetLayerIndexEntry(GameCore::Map::Player::Visibility::VisibilityGroup, uint, uint) const;
    // XP2 declaration 0x2bbb510
    GameCore::Map::Player::Visibility::Instance::Layer & EditLayer(GameCore::Map::Player::Visibility::VisibilityGroup eGroup, uint uiLayerID);
    // XP2 declaration 0x27f50c0
    const GameCore::Map::Player::Visibility::Instance::Layer * GetLayerIndex(GameCore::Map::Player::Visibility::VisibilityGroup eGroup, uint uiLayerIndex) const;
    // XP2 declaration 0x2bc54f0
    GameCore::Map::Player::Visibility::Instance::Layer::EntryType * EditLayerIndexEntry(GameCore::Map::Player::Visibility::VisibilityGroup eGroup, uint uiPlotIndex, uint uiLayerIndex);
    // XP2 declaration 0x2bc5980
    GameCore::Map::Player::Visibility::Instance::Layer * EditLayerIndex(GameCore::Map::Player::Visibility::VisibilityGroup eGroup, uint uiLayerIndex);
    // XP2 declaration 0x2bbb800
    const GameCore::Map::Player::Visibility::Instance::Layer * FindLayer(GameCore::Map::Player::Visibility::VisibilityGroup eGroup, uint uiLayerID) const;
    // XP2 declaration 0x2bbb630
    GameCore::Map::Player::Visibility::Instance::Layer * FindLayer(GameCore::Map::Player::Visibility::VisibilityGroup eGroup, uint uiLayerID);
    // XP2 declaration 0x2bbb120
    void OnLayerDesync(FAutoVariableBase * desyncedVariableBase);
};

} // namespace GameCore::Map::Player::Visibility

namespace GameCore::Map {

// Linux XP2 RVA 0x2bbc610
inline GameCore::Map::Player::Visibility::Instance::Layer::EntryType Player::Visibility::Instance::Layer::ChangeCount(uint uiPlotIndex, int iDelta) {
    EntryType iCount = m_pCount[uiPlotIndex] + iDelta;
    m_pCount[uiPlotIndex] = iCount;
    return iCount;
}

// Linux XP2 RVA 0x2005450
inline GameCore::Map::Player::Visibility::Instance::Layer::EntryType Player::Visibility::Instance::Layer::GetCount(uint uiPlotIndex) const {
    return uiPlotIndex < m_uiCount ? m_pCount[uiPlotIndex] : 0;
}

// Linux XP2 RVA 0x2bc59e0
inline GameCore::Map::Player::Visibility::Instance::Layer::EntryType * Player::Visibility::Instance::Layer::GetEntry(uint uiPlotIndex) {
    return m_pCount + uiPlotIndex;
}

// Linux XP2 RVA 0x2bc5970
inline uint Player::Visibility::Instance::Layer::GetIndex() const {
    return m_uiIndex;
}

// Linux XP2 RVA 0x27f5110
inline uint Player::Visibility::Instance::Layer::GetSize() const {
    return m_uiCount;
}

// Linux XP2 RVA 0x27be1c0
inline bool Player::Visibility::Instance::Layer::IsInitialized() const {
    return m_pCount != nullptr;
}

// Linux XP2 RVA 0x2bbc5a0
inline void Player::Visibility::Instance::Layer::SetCount(uint uiPlotIndex, int iCount) {
    m_pCount[uiPlotIndex] = iCount;
}

// Linux XP2 RVA 0x1fe6b40
inline const GameCore::Map::Player::Visibility::RevealedStateArray & Player::Visibility::Instance::GetGroupRevealedStateArray(GameCore::Map::Player::Visibility::VisibilityGroup eGroup) const {
    return m_pbPlayerRevealed.get();
}

} // namespace GameCore::Map

#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_FalloutManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Manager.h"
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
        return uiLayerIndex < m_aExplicitLayers.get().size() ? &m_aExplicitLayers.edit()[uiLayerIndex] : nullptr;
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
    if (static_cast<uint>(eGroup) < GROUP_COUNT) m_aPlotVisibilityLayers[eGroup]->SetCount(uiPlotIndex, iCount);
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
#include "Civ6/Src/GameCore/XP2/Common/Unit_Sight.h"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Start_Positioner.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Utility.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/MapAnalysis.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCoreTypes_Conversion.h"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.h"
#include "CivTech/Libs/Platform/Common/Platform_Memory.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableBase.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_MakeTradeRoute.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_RockBand.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AiScoutUse.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resolution.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Discussion.h"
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
    return IsVisible(uiPlotIndex) ? RevealedState::VISIBLE
                                  : (IsRevealed(uiPlotIndex) ? RevealedState::REVEALED : RevealedState::HIDDEN);
}
}
namespace GameCore::Map::Player::Visibility {
inline Instance::Layer::EntryType Instance::GetVisibilityCount(uint uiPlotIndex, uint uiLayerID) const {
    auto* layer = FindLayer(COMBINED, uiLayerID);
    if (!layer || !layer->IsInitialized()) layer = FindLayer(EXPLICIT, uiLayerID);
    if (layer) return layer->GetCount(uiPlotIndex);
    return 0;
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

// Linux XP2 RVA 0x2bbc980
inline Instance::Layer::Layer(GameCore::Map::Player::Visibility::Instance::Layer && source) { MoveCopy(std::move(source)); }

} // namespace GameCore::Map::Player::Visibility

namespace GameCore::Map {

// Linux XP2 RVA 0x2bbfb90
inline Player::Visibility::Instance::Layer::Layer() : m_id(~0u), m_uiIndex(~0u), m_uiCount(0), m_uiGridWidth(0), m_pCount(nullptr) {}

// Linux XP2 RVA 0x2bbc0d0
inline Player::Visibility::Instance::Layer::Layer(uint id, uint index) : m_id(id), m_uiIndex(index), m_uiCount(0), m_uiGridWidth(0), m_pCount(nullptr) {}

} // namespace GameCore::Map

namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

namespace GameCore::Map::Player::Visibility {

// XP2 declaration 0x2bba950
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::Map::Player::Visibility::Instance::Layer & readFrom);
// XP2 declaration 0x2bba9c0
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::Map::Player::Visibility::Instance::Layer & writeTo);

} // namespace GameCore::Map::Player::Visibility
