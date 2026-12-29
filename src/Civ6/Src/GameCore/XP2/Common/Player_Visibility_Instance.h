#pragma once
namespace GameCore::Exports { class PlayerVisibility; }

#include "Reconstruction/inc/Libraries.hpp"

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
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Types.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Types.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int16.hpp"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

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
    uint GetNumRevealedHexes();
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
    return m_pCount[uiPlotIndex] += iDelta;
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

} // namespace GameCore::Map
