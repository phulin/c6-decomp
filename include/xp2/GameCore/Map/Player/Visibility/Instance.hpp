#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Map::Player::Visibility {

class Instance {
public:
    class Layer;
    // XP2 declaration 0x28e04c0
    GameCore::Map::Player::Visibility::Manager & GetParent() const;
    // XP2 declaration 0x2bba740
    // DWARF: AutoVariableString toString() const;
    xp2::Type<"AutoVariableString"> toString() const;
protected:
    // XP2 declaration 0x2bbb120
    // DWARF: void OnLayerDesync(FAutoVariableBase * desyncedVariableBase);
    void OnLayerDesync(xp2::Type<"FAutoVariableBase"> * desyncedVariableBase);
public:
    // XP2 declaration 0x2bbb130
    ~Instance();
    // XP2 declaration 0x2bbb6d0
    void Uninitialize();
protected:
    // XP2 declaration 0x2bbb760
    // DWARF: const GameCore::Map::Player::Visibility::Instance::LayerArray & GetGroupLayerArray(GameCore::Map::Player::Visibility::VisibilityGroup eGroup) const;
    const xp2::Type<"GameCore::Map::Player::Visibility::Instance::LayerArray"> & GetGroupLayerArray(GameCore::Map::Player::Visibility::VisibilityGroup eGroup) const;
public:
    // XP2 declaration 0x2bbb890
    bool IsGroupLayerIndexVisible(GameCore::Map::Player::Visibility::VisibilityGroup eGroup, unsigned int uiPlotIndex, unsigned int uiLayerIndex) const;
private:
    xp2::Type<"FAutoArchiveClassContainer<GameCore::Map::Player::Visibility::Instance>"> m_syncArchive;  // 0x0
    GameCore::Map::Player::Visibility::Manager * m_pkParent;  // 0x98
    GameCore::PlayerTypes m_ePlayer;  // 0xa0
    xp2::Type<"FAutoVariable<unsigned int, GameCore::Map::Player::Visibility::Instance>"> m_uiPlotCount;  // 0xa8
    xp2::Type<"FAutoVariable<unsigned int, GameCore::Map::Player::Visibility::Instance>"> m_uiGridWidth;  // 0xc0
    xp2::Type<"FAutoVariable<unsigned int, GameCore::Map::Player::Visibility::Instance>"> m_uiGridHeight;  // 0xd8
    xp2::Type<"FAutoVariable<unsigned int, GameCore::Map::Player::Visibility::Instance>"> m_uiCachedNumRevealedHexes;  // 0xf0
    xp2::Type<"FAutoVariable<bool, GameCore::Map::Player::Visibility::Instance>"> m_bWrapX;  // 0x108
    xp2::Type<"FAutoVariable<bool, GameCore::Map::Player::Visibility::Instance>"> m_bWrapY;  // 0x120
    xp2::Type<"FAutoVariable<bool, GameCore::Map::Player::Visibility::Instance>"> m_bCachedNumRevealedHexesOld;  // 0x138
    xp2::Type<"GameCore::Map::Player::Visibility::Instance::Layer *[2]"> m_aPlotVisibilityLayers;  // 0x150
    xp2::Type<"FAutoVariable<Types::Vector<bool, Types::LinearAlloc::Default<1, 0> >, GameCore::Map::Player::Visibility::Instance>"> m_pbPlayerRevealed;  // 0x160
    xp2::Type<"FAutoVariable<Types::Vector<GameCore::Map::Player::Visibility::Instance::Layer, Types::LinearAlloc::DefaultInline<GameCore::Map::Player::Visibility::Instance::Layer, 8, 51, 0> >, GameCore::Map::Player::Visibility::Instance>"> m_aExplicitLayers;  // 0x188
    xp2::Type<"FAutoVariable<Types::Vector<GameCore::Map::Player::Visibility::Instance::Layer, Types::LinearAlloc::DefaultInline<GameCore::Map::Player::Visibility::Instance::Layer, 8, 51, 0> >, GameCore::Map::Player::Visibility::Instance>"> m_aCombinedLayers;  // 0x280
    xp2::Type<"FAutoVariable<Types::Vector<GameCore::Map::Player::Visibility::PlayerTypeCount, Types::LinearAlloc::Default<1, 0> >, GameCore::Map::Player::Visibility::Instance>"> m_aOutgoingVisibilityBlockers;  // 0x378
    xp2::Type<"FAutoVariable<Types::Vector<GameCore::Map::Player::Visibility::PlayerTypeCount, Types::LinearAlloc::Default<1, 0> >, GameCore::Map::Player::Visibility::Instance>"> m_aOutgoingVisibility;  // 0x3a0
    bool m_bIsInitialized;  // 0x3c8
};

class Instance::Layer {
public:
    // XP2 declaration 0x2bba5f0
    bool ReadCountData(Serialization::IStream & loadFrom);
    // XP2 declaration 0x2bba830
    // DWARF: AutoVariableString toString() const;
    xp2::Type<"AutoVariableString"> toString() const;
    // XP2 declaration 0x2bba970
    bool Write(Serialization::OStream & writeTo) const;
    // XP2 declaration 0x2bba9e0
    bool Read(Serialization::IStream & loadFrom);
    // XP2 declaration 0x2bbaa40
    ~Layer();
private:
    // XP2 declaration 0x2bbab20
    bool WriteCountData(Serialization::OStream & writeTo) const;
public:
    // XP2 declaration 0x2bbfb90
    Layer();
private:
    unsigned int m_id;  // 0x0
    unsigned int m_uiIndex;  // 0x4
    unsigned int m_uiCount;  // 0x8
    unsigned int m_uiGridWidth;  // 0xc
    xp2::Type<"GameCore::Map::Player::Visibility::Instance::Layer::EntryType"> * m_pCount;  // 0x10
};

} // namespace xp2::GameCore::Map::Player::Visibility
