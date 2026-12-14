#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Map/Component/IInstance.hpp"
#include "xp2/GameCore/Map/Feature/IManager.hpp"

namespace xp2::GameCore::Map::Feature {

class Manager : public GameCore::Map::Component::IInstance, public GameCore::Map::Feature::IManager {
public:
    // XP2 declaration 0x2dd2a70
    static const GameCore::Map::Feature::Manager & Get(const GameCore::Map::IInstance * pkParent);
    // XP2 declaration 0x2dd2a90
    static const GameCore::Map::Feature::Manager & Get(const GameCore::Map::IInstance & kParent);
    // XP2 declaration 0x2dd2ad0
    static GameCore::Map::Feature::Manager & Edit(GameCore::Map::IInstance * pkParent);
    // XP2 declaration 0x2dd2af0
    static GameCore::Map::Feature::Manager & Edit(GameCore::Map::IInstance & kParent);
    // XP2 declaration 0x2dd2b80
    static GameCore::Map::Feature::Manager * CreateComponent(GameCore::Map::IInstance * pkParent);
    // XP2 declaration 0x2dd2fd0
    virtual bool Read(Serialization::IStream & loadFrom, unsigned int uiBlockSize);
    // XP2 declaration 0x2dd35a0
    virtual bool Write(Serialization::OStream & saveTo) const;
    // XP2 declaration 0x2dd54e0
    void SendNotification(GameCore::NamedVolcanoTypes eVolcano, GameCore::RandomEventTypes eEvent, int iTilesDamaged, int iPopLost, int iUnitsLost, int iFertilityAdded);
    // XP2 declaration 0x2dd6060
    // DWARF: virtual Localization::String GetVolcanoName(int iPlotIndex) const;
    virtual xp2::Type<"Localization::String"> GetVolcanoName(int iPlotIndex) const;
    // XP2 declaration 0x2dd61b0
    // DWARF: virtual Localization::String GetVolcanoName(GameCore::NamedVolcanoTypes eVolcano) const;
    virtual xp2::Type<"Localization::String"> GetVolcanoName(GameCore::NamedVolcanoTypes eVolcano) const;
    // XP2 declaration 0x2dd91a0
    const GameCore::XP2::Map::Instance & GetParent() const;
    // XP2 declaration 0x2dd9aa0
    // XP2 declaration 0x2dd9b30
    virtual ~Manager();
private:
    unsigned int ms_uiComponentIndex;
    xp2::Type<"FAutoArchiveClassContainer<GameCore::Map::Feature::Manager>"> m_syncArchive;  // 0x20
    xp2::Type<"FAutoVariable<GameCore::Map::SparsePlotData<GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void> >, GameCore::Map::Feature::Manager>"> m_aPlotExtraYields;  // 0xb8
    xp2::Type<"FAutoVariable<eastl::vector<GameCore::Map::Feature::Volcano, eastl::allocator>, GameCore::Map::Feature::Manager>"> m_aVolcanoes;  // 0x118
    xp2::Type<"FAutoVariable<eastl::vector<GameCore::Map::Feature::NaturalWonderVolcano, eastl::allocator>, GameCore::Map::Feature::Manager>"> m_aNaturalWonderVolcanoes;  // 0x148
    xp2::Type<"FAutoVariable<GameCore::Map::SparsePlotData<eastl::vector<int, eastl::allocator> >, GameCore::Map::Feature::Manager>"> m_aVolcanoPlots;  // 0x178
    xp2::Type<"FAutoVariable<eastl::vector<GameCore::Map::Feature::Ice, eastl::allocator>, GameCore::Map::Feature::Manager>"> m_aIcePlots;  // 0x1d8
    xp2::Type<"const uint"> NW_VOLCANO_FLAG;  // 0x208
    xp2::Type<"GameCore::Map::Feature::Manager::VolcanoPlotToIndexMap"> m_mVolcanoes;  // 0x210
    xp2::Type<"Types::Vector<int, Types::LinearAlloc::Default<1, 0> >"> m_VolcanoAdjacentTiles;  // 0x240
};

} // namespace xp2::GameCore::Map::Feature
