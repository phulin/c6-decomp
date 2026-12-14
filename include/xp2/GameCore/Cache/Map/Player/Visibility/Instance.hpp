#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Cache::Map::Player::Visibility {

class Instance {
public:
    class Layer;
    // XP2 declaration 0x2799370
    bool IsVisible(int iX, int iY) const;
    // XP2 declaration 0x2799390
    bool IsRevealed(int iX, int iY) const;
    // XP2 declaration 0x2799f20
    bool IsVisible(unsigned int uiPlotIndex) const;
    // XP2 declaration 0x2799f40
    bool IsRevealed(unsigned int uiPlotIndex) const;
    // XP2 declaration 0x27aa840
    bool IsVisible(const GameCore::PlotCoord & kCoord) const;
    // XP2 declaration 0x27aa860
    bool IsRevealed(const GameCore::PlotCoord & kCoord) const;
    // XP2 declaration 0x27aa880
    GameCore::RevealedState GetRevealedState(const GameCore::PlotCoord & kCoord) const;
    // XP2 declaration 0x27aa890
    // DWARF: const GameCore::Cache::Map::Player::Visibility::Instance::Layer::EntryType * GetLayerEntry(uint uiPlotIndex, uint uiLayerID) const;
    const xp2::Type<"GameCore::Cache::Map::Player::Visibility::Instance::Layer::EntryType"> * GetLayerEntry(unsigned int uiPlotIndex, unsigned int uiLayerID) const;
    // XP2 declaration 0x27aa8d0
    GameCore::RevealedState GetRevealedState(unsigned int uiPlotIndex) const;
protected:
    // XP2 declaration 0x27bdae0
    void SetRevealed(unsigned int uiPlotIndex, bool bState);
public:
    // XP2 declaration 0x27f4a10
    void Initialize(const GameCore::Map::Player::Visibility::Instance * pkVisibility, bool bInitailizeChildObjects);
    // XP2 declaration 0x27f4aa0
    static void FillRevealedCache(const GameCore::Map::Player::Visibility::Instance * pkVisibility, GameCore::Map::Player::Visibility::VisibilityGroup eGroup, bool * pkBuffer, unsigned int uiBufferElementSize);
    // XP2 declaration 0x27f4ae0
    // DWARF: static void FillLayerCache(const GameCore::Map::Player::Visibility::Instance * pkVisibility, GameCore::Map::Player::Visibility::VisibilityGroup eGroup, uint uiLayerIndex, GameCore::Cache::Map::Player::Visibility::Instance::Layer::EntryType * pkBuffer, uint uiBufferSize);
    static void FillLayerCache(const GameCore::Map::Player::Visibility::Instance * pkVisibility, GameCore::Map::Player::Visibility::VisibilityGroup eGroup, unsigned int uiLayerIndex, xp2::Type<"GameCore::Cache::Map::Player::Visibility::Instance::Layer::EntryType"> * pkBuffer, unsigned int uiBufferSize);
    // XP2 declaration 0x27f4ba0
    void Update(const GameCore::Map::Player::Visibility::Instance * pkVisibility, bool bUpdateChildObjects);
    // XP2 declaration 0x27f4cb0
    Instance();
    // XP2 declaration 0x27f4cd0
    ~Instance();
    // XP2 declaration 0x27f4cf0
    void Destroy();
    // XP2 declaration 0x27f4d20
    void Initialize(unsigned int uiPlotCount, unsigned int uiGridWidth);
protected:
    // XP2 declaration 0x27f4dd0
    // DWARF: GameCore::Cache::Map::Player::Visibility::Instance::Layer & GetLayer(uint uiLayerID);
    xp2::Type<"GameCore::Cache::Map::Player::Visibility::Instance::Layer"> & GetLayer(unsigned int uiLayerID);
public:
    // XP2 declaration 0x27f4e90
    // DWARF: GameCore::Cache::Map::Player::Visibility::Instance::Layer & AddLayer(uint uiLayerID);
    xp2::Type<"GameCore::Cache::Map::Player::Visibility::Instance::Layer"> & AddLayer(unsigned int uiLayerID);
    // XP2 declaration 0x27f4ea0
    bool IsLayerVisible(unsigned int uiPlotIndex, unsigned int uiLayerID) const;
protected:
    // XP2 declaration 0x27f4ed0
    // DWARF: const GameCore::Cache::Map::Player::Visibility::Instance::Layer * FindLayer(uint uiLayerID) const;
    const xp2::Type<"GameCore::Cache::Map::Player::Visibility::Instance::Layer"> * FindLayer(unsigned int uiLayerID) const;
public:
    // XP2 declaration 0x27f4f20
    bool IsLayerIndexVisible(unsigned int uiPlotIndex, unsigned int uiLayerIndex) const;
    // XP2 declaration 0x27f4f60
    bool IsVisible(const GameCore::Cache::Unit::Instance * pkUnit) const;
protected:
    // XP2 declaration 0x27f5030
    // DWARF: GameCore::Cache::Map::Player::Visibility::Instance::Layer * FindLayer(uint uiLayerID);
    xp2::Type<"GameCore::Cache::Map::Player::Visibility::Instance::Layer"> * FindLayer(unsigned int uiLayerID);
public:
    // XP2 declaration 0x27f5300
    bool IsLayerIndexVisible(const GameCore::PlotCoord & kCoord, unsigned int uiLayerIndex) const;
protected:
    // XP2 declaration 0x27f5f10
    // DWARF: const GameCore::Cache::Map::Player::Visibility::Instance::Layer * GetLayerIndex(uint uiLayerIndex) const;
    const xp2::Type<"GameCore::Cache::Map::Player::Visibility::Instance::Layer"> * GetLayerIndex(unsigned int uiLayerIndex) const;
public:
    // XP2 declaration 0x27f5f40
    // DWARF: GameCore::Cache::Map::Player::Visibility::Instance::Layer::EntryType GetVisibilityCount(uint uiPlotIndex) const;
    xp2::Type<"GameCore::Cache::Map::Player::Visibility::Instance::Layer::EntryType"> GetVisibilityCount(unsigned int uiPlotIndex) const;
    // XP2 declaration 0x27f5f50
    unsigned int GetLayerCount() const;
    // XP2 declaration 0x27f5f60
    unsigned int GetLayerIndexID(unsigned int uiIndex) const;
    // XP2 declaration 0x2c91890
    bool IsValid(GameCore::PlotCoord kLocation) const;
    // XP2 declaration 0x2c918d0
    bool IsValid(int iX, int iY) const;
    // XP2 declaration 0x2c91900
    bool IsValid(unsigned int uiPlotIndex) const;
    // XP2 declaration 0x2c91920
    bool IsLayerVisible(int iX, int iY, unsigned int uiLayerID) const;
    // XP2 declaration 0x2c91930
    // DWARF: GameCore::Cache::Map::Player::Visibility::Instance::Layer::EntryType GetVisibilityCount(uint uiPlotIndex, uint uiLayerID) const;
    xp2::Type<"GameCore::Cache::Map::Player::Visibility::Instance::Layer::EntryType"> GetVisibilityCount(unsigned int uiPlotIndex, unsigned int uiLayerID) const;
private:
    GameCore::PlayerTypes m_eOwner;  // 0x0
    unsigned int m_uiPlotCount;  // 0x4
    unsigned int m_uiGridWidth;  // 0x8
    unsigned int m_uiGridHeight;  // 0xc
    xp2::Type<"GameCore::Cache::Map::Player::Visibility::Instance::Layer"> * m_pkPlotVisibilityLayer;  // 0x10
    bool * m_pbRevealed;  // 0x18
    xp2::Type<"GameCore::Cache::Map::Player::Visibility::Instance::LayerArray"> m_aLayers;  // 0x20
};

class Instance::Layer {
public:
    // XP2 declaration 0x2799700
    // DWARF: GameCore::Cache::Map::Player::Visibility::Instance::Layer::EntryType GetCount(uint uiPlotIndex) const;
    xp2::Type<"GameCore::Cache::Map::Player::Visibility::Instance::Layer::EntryType"> GetCount(unsigned int uiPlotIndex) const;
private:
    // XP2 declaration 0x27aa900
    // DWARF: const GameCore::Cache::Map::Player::Visibility::Instance::Layer::EntryType * GetEntry(uint uiPlotIndex) const;
    const xp2::Type<"GameCore::Cache::Map::Player::Visibility::Instance::Layer::EntryType"> * GetEntry(unsigned int uiPlotIndex) const;
public:
    // XP2 declaration 0x27bdad0
    // DWARF: void SetCount(uint uiPlotIndex, GameCore::Cache::Map::Player::Visibility::Instance::Layer::EntryType eValue);
    void SetCount(unsigned int uiPlotIndex, xp2::Type<"GameCore::Cache::Map::Player::Visibility::Instance::Layer::EntryType"> eValue);
    // XP2 declaration 0x27f49d0
    ~Layer();
    // XP2 declaration 0x27f49e0
    void Destroy();
    // XP2 declaration 0x27f4c30
    void Initialize(unsigned int uiPlotCount, unsigned int uiGridWidth);
    // XP2 declaration 0x27f5290
    Layer(unsigned int id);
    // XP2 declaration 0x27f5e70
    unsigned int GetIndex() const;
private:
    unsigned int m_id;  // 0x0
    unsigned int m_uiIndex;  // 0x4
    unsigned int m_uiCount;  // 0x8
    unsigned int m_uiGridWidth;  // 0xc
    xp2::Type<"GameCore::Cache::Map::Player::Visibility::Instance::Layer::EntryType"> * m_pCount;  // 0x10
};

} // namespace xp2::GameCore::Cache::Map::Player::Visibility
