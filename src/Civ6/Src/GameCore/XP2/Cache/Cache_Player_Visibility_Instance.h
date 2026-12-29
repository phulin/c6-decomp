#pragma once
namespace GameCore::Cache::Map::EventStream { class Manager; }

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Cache::Map::Player::Visibility { class Manager; }
namespace GameCore::Cache::Unit { class Instance; }
namespace GameCore::Map::Player::Visibility { class Instance; }
namespace GameCore { struct PlotCoord; }

#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Types.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int16.hpp"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameCore::Cache::Map::Player::Visibility {

class Instance {
    friend class ::GameCore::Cache::Map::EventStream::Manager;
    friend class Manager;
    class Layer;
    using LayerArray = ::Types::Vector<GameCore::Cache::Map::Player::Visibility::Instance::Layer, ::Types::LinearAlloc::DefaultInline<GameCore::Cache::Map::Player::Visibility::Instance::Layer, 8, 51, 0> >;
    class Layer {
        friend class Instance;
    public:
        using EntryType = int16;
        uint m_id;
    private:
        uint m_uiIndex;
        uint m_uiCount;
        uint m_uiGridWidth;
        GameCore::Cache::Map::Player::Visibility::Instance::Layer::EntryType * m_pCount;
    public:
        Layer();
        // XP2 declaration 0x27f5290
        Layer(uint id);
        // XP2 declaration 0x27f49d0
        ~Layer();
        // XP2 declaration 0x27f4c30
        void Initialize(uint uiPlotCount, uint uiGridWidth);
        // XP2 declaration 0x27f49e0
        void Destroy();
        // XP2 declaration 0x27f5e70
        uint GetIndex() const;
        // XP2 declaration 0x2799700
        GameCore::Cache::Map::Player::Visibility::Instance::Layer::EntryType GetCount(uint uiPlotIndex) const;
        // XP2 declaration 0x27bdad0
        void SetCount(uint uiPlotIndex, GameCore::Cache::Map::Player::Visibility::Instance::Layer::EntryType eValue);
    private:
        // XP2 declaration 0x27aa900
        const GameCore::Cache::Map::Player::Visibility::Instance::Layer::EntryType * GetEntry(uint uiPlotIndex) const;
    };
protected:
    GameCore::PlayerTypes m_eOwner;
    uint m_uiPlotCount;
    uint m_uiGridWidth;
    uint m_uiGridHeight;
    GameCore::Cache::Map::Player::Visibility::Instance::Layer * m_pkPlotVisibilityLayer;
    bool * m_pbRevealed;
    GameCore::Cache::Map::Player::Visibility::Instance::LayerArray m_aLayers;
public:
    // XP2 declaration 0x27f4cb0
    Instance();
    // XP2 declaration 0x27f4cd0
    ~Instance();
    // XP2 declaration 0x27f4d20
    void Initialize(uint uiPlotCount, uint uiGridWidth);
    // XP2 declaration 0x27f4cf0
    void Destroy();
    // XP2 declaration 0x27f4a10
    void Initialize(const GameCore::Map::Player::Visibility::Instance * pkVisibility, bool bInitailizeChildObjects);
    // XP2 declaration 0x27f4ba0
    void Update(const GameCore::Map::Player::Visibility::Instance * pkVisibility, bool bUpdateChildObjects);
    // XP2 declaration 0x2c918d0
    bool IsValid(int iX, int iY) const;
    // XP2 declaration 0x2c91890
    bool IsValid(GameCore::PlotCoord kLocation) const;
    // XP2 declaration 0x2c91900
    bool IsValid(uint uiPlotIndex) const;
    // XP2 declaration 0x2799f40
    bool IsRevealed(uint uiPlotIndex) const;
    // XP2 declaration 0x27aa860
    bool IsRevealed(const GameCore::PlotCoord & kCoord) const;
    // XP2 declaration 0x2799390
    bool IsRevealed(int iX, int iY) const;
    // XP2 declaration 0x27f5f40
    GameCore::Cache::Map::Player::Visibility::Instance::Layer::EntryType GetVisibilityCount(uint uiPlotIndex) const;
    GameCore::Cache::Map::Player::Visibility::Instance::Layer::EntryType GetVisibilityCount(const GameCore::PlotCoord &) const;
    // XP2 declaration 0x2799f20
    bool IsVisible(uint uiPlotIndex) const;
    // XP2 declaration 0x27aa840
    bool IsVisible(const GameCore::PlotCoord & kCoord) const;
    // XP2 declaration 0x2799370
    bool IsVisible(int iX, int iY) const;
    // XP2 declaration 0x27f4f60
    bool IsVisible(const GameCore::Cache::Unit::Instance * pkUnit) const;
    // XP2 declaration 0x27aa8d0
    GameCore::RevealedState GetRevealedState(uint uiPlotIndex) const;
    // XP2 declaration 0x27aa880
    GameCore::RevealedState GetRevealedState(const GameCore::PlotCoord & kCoord) const;
    GameCore::RevealedState GetRevealedState(int, int) const;
    // XP2 declaration 0x2c91930
    GameCore::Cache::Map::Player::Visibility::Instance::Layer::EntryType GetVisibilityCount(uint uiPlotIndex, uint uiLayerID) const;
    // XP2 declaration 0x27aa890
    const GameCore::Cache::Map::Player::Visibility::Instance::Layer::EntryType * GetLayerEntry(uint uiPlotIndex, uint uiLayerID) const;
    // XP2 declaration 0x27f4e90
    GameCore::Cache::Map::Player::Visibility::Instance::Layer & AddLayer(uint uiLayerID);
    // XP2 declaration 0x27f4ea0
    bool IsLayerVisible(uint uiPlotIndex, uint uiLayerID) const;
    bool IsLayerVisible(const GameCore::PlotCoord &, uint) const;
    // XP2 declaration 0x2c91920
    bool IsLayerVisible(int iX, int iY, uint uiLayerID) const;
    // XP2 declaration 0x27f4f20
    bool IsLayerIndexVisible(uint uiPlotIndex, uint uiLayerIndex) const;
    // XP2 declaration 0x27f5300
    bool IsLayerIndexVisible(const GameCore::PlotCoord & kCoord, uint uiLayerIndex) const;
    bool IsLayerIndexVisible(int, int, uint) const;
    // XP2 declaration 0x27f5f50
    uint GetLayerCount() const;
    // XP2 declaration 0x27f5f60
    uint GetLayerIndexID(uint uiIndex) const;
    // XP2 declaration 0x27f4aa0
    static void FillRevealedCache(const GameCore::Map::Player::Visibility::Instance * pkVisibility, GameCore::Map::Player::Visibility::VisibilityGroup eGroup, bool * pkBuffer, uint uiBufferElementSize);
    // XP2 declaration 0x27f4ae0
    static void FillLayerCache(const GameCore::Map::Player::Visibility::Instance * pkVisibility, GameCore::Map::Player::Visibility::VisibilityGroup eGroup, uint uiLayerIndex, GameCore::Cache::Map::Player::Visibility::Instance::Layer::EntryType * pkBuffer, uint uiBufferSize);
protected:
    const GameCore::Cache::Map::Player::Visibility::Instance::Layer::EntryType * GetLayerIndexEntry(uint, uint);
    // XP2 declaration 0x27f4dd0
    GameCore::Cache::Map::Player::Visibility::Instance::Layer & GetLayer(uint uiLayerID);
    // XP2 declaration 0x27f5f10
    const GameCore::Cache::Map::Player::Visibility::Instance::Layer * GetLayerIndex(uint uiLayerIndex) const;
    // XP2 declaration 0x27f4ed0
    const GameCore::Cache::Map::Player::Visibility::Instance::Layer * FindLayer(uint uiLayerID) const;
    // XP2 declaration 0x27f5030
    GameCore::Cache::Map::Player::Visibility::Instance::Layer * FindLayer(uint uiLayerID);
    // XP2 declaration 0x27bdae0
    void SetRevealed(uint uiPlotIndex, bool bState);
};

// Linux XP2 RVA 0x2799700
inline GameCore::Cache::Map::Player::Visibility::Instance::Layer::EntryType Instance::Layer::GetCount(uint uiPlotIndex) const {
    return m_pCount[uiPlotIndex];
}

// Linux XP2 RVA 0x27f5e70
inline uint Instance::Layer::GetIndex() const {
    return m_uiIndex;
}

// Linux XP2 RVA 0x27bdad0
inline void Instance::Layer::SetCount(uint uiPlotIndex, GameCore::Cache::Map::Player::Visibility::Instance::Layer::EntryType eValue) {
    m_pCount[uiPlotIndex] = eValue;
}

// Linux XP2 RVA 0x2799390
inline bool Instance::IsRevealed(int iX, int iY) const {
    return m_pbRevealed[(iY * m_uiGridWidth) + iX];
}

// Linux XP2 RVA 0x2c91890
inline bool Instance::IsValid(GameCore::PlotCoord kLocation) const {
    if (kLocation.x < m_uiGridWidth) return kLocation.y < m_uiGridHeight;
    return false;
}

// Linux XP2 RVA 0x27bdae0
inline void Instance::SetRevealed(uint uiPlotIndex, bool bState) {
    m_pbRevealed[uiPlotIndex] = bState;
}

} // namespace GameCore::Cache::Map::Player::Visibility

#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
namespace GameCore::Cache::Map::Player::Visibility {
inline uint Instance::GetLayerCount() const {
    return m_aLayers.size();
}
}
namespace GameCore::Cache::Map::Player::Visibility {
inline uint Instance::GetLayerIndexID(uint uiIndex) const {
    return uiIndex < m_aLayers.size() ? m_aLayers[uiIndex].m_id : UINT32_MAX;
}
}
namespace GameCore::Cache::Map::Player::Visibility {
inline bool Instance::IsRevealed(uint uiPlotIndex) const {
    return m_pbRevealed[uiPlotIndex];
}
}
namespace GameCore::Cache::Map::Player::Visibility {
inline GameCore::Cache::Map::Player::Visibility::Instance::Layer::EntryType Instance::GetVisibilityCount(uint uiPlotIndex) const {
    return m_pkPlotVisibilityLayer->GetCount(uiPlotIndex);
}
}
namespace GameCore::Cache::Map::Player::Visibility {
inline GameCore::Cache::Map::Player::Visibility::Instance::Layer::EntryType Instance::GetVisibilityCount(uint uiPlotIndex, uint uiLayerID) const {
    const auto* layer = FindLayer(uiLayerID);
    return layer ? layer->GetCount(uiPlotIndex) : 0;
}
}
namespace GameCore::Cache::Map::Player::Visibility {
inline const Instance::Layer::EntryType* Instance::GetLayerEntry(uint uiPlotIndex, uint uiLayerID) const {
    const auto* layer = FindLayer(uiLayerID);
    return layer ? layer->GetEntry(uiPlotIndex) : nullptr;
}
}
namespace GameCore::Cache::Map::Player::Visibility {
inline bool Instance::IsVisible(const GameCore::PlotCoord & kCoord) const {
    return m_pkPlotVisibilityLayer->GetCount((m_uiGridWidth * kCoord.y) + kCoord.x) > 0;
}
}
namespace GameCore::Cache::Map::Player::Visibility {
inline bool Instance::IsVisible(int iX, int iY) const {
    return m_pkPlotVisibilityLayer->GetCount(iX + (iY * m_uiGridWidth)) > 0;
}
}
namespace GameCore::Cache::Map::Player::Visibility {
inline bool Instance::IsVisible(uint uiPlotIndex) const {
    return m_pkPlotVisibilityLayer->GetCount(uiPlotIndex) > 0;
}
}
namespace GameCore::Cache::Map::Player::Visibility {
inline bool Instance::IsLayerVisible(int iX, int iY, uint uiLayerID) const {
    return IsLayerVisible(iX + (iY * m_uiGridWidth), uiLayerID);
}
}

namespace GameCore::Cache::Map::Player::Visibility {

// Linux XP2 RVA 0x27f5290
inline Instance::Layer::Layer(uint id)
    : m_id(id), m_uiIndex(UINT32_MAX), m_uiCount(0), m_pCount(nullptr) {}

// Linux XP2 RVA 0x27aa900
inline const GameCore::Cache::Map::Player::Visibility::Instance::Layer::EntryType * Instance::Layer::GetEntry(uint uiPlotIndex) const {
    return m_pCount + uiPlotIndex;
}

// Linux XP2 RVA 0x27aa860
inline bool Instance::IsRevealed(const GameCore::PlotCoord & kCoord) const {
    return m_pbRevealed[(m_uiGridWidth * kCoord.y) + kCoord.x];
}

// Linux XP2 RVA 0x2c918d0
inline bool Instance::IsValid(int iX, int iY) const {
    if (m_uiGridWidth > iX) return m_uiGridHeight > iY;
    return false;
}

// Linux XP2 RVA 0x2c91900
inline bool Instance::IsValid(uint uiPlotIndex) const {
    return (m_uiGridHeight * m_uiGridWidth) > uiPlotIndex;
}

} // namespace GameCore::Cache::Map::Player::Visibility

#ifdef _MSC_VER
namespace GameCore::Cache::Map::Player::Visibility {

inline RevealedState Instance::GetRevealedState(const PlotCoord& coord) const {
    return GetRevealedState(coord.y * m_uiGridWidth + coord.x);
}

inline RevealedState Instance::GetRevealedState(uint index) const {
    if (IsVisible(index)) return RevealedState::VISIBLE;
    return m_pbRevealed[index] ? RevealedState::REVEALED : RevealedState::HIDDEN;
}

} // namespace GameCore::Cache::Map::Player::Visibility
#endif
