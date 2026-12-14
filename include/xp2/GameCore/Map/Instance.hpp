#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Map/IInstance.hpp"

namespace xp2::GameCore::Map {

class Instance : public GameCore::Map::IInstance {
public:
    // XP2 declaration 0x2a47950
    // XP2 declaration 0x2a47b20
    virtual ~Instance();
protected:
    // XP2 declaration 0x2a47f30
    void Setup();
public:
    // XP2 declaration 0x2a48490
    bool RestoreVisualState();
    // XP2 declaration 0x2a488a0
    GameCore::Map::Improvement::Yields & GetImprovementYields();
    // XP2 declaration 0x2a48970
    const GameCore::Game::Instance & GetParent() const;
    // XP2 declaration 0x2a496d0
    virtual bool IsKindOf(unsigned int uiType) const;
    // XP2 declaration 0x2a496e0
    virtual bool IsFinalKindOf(unsigned int uiType) const;
private:
    xp2::Type<"FAutoArchiveClassContainer<GameCore::Map::Instance>"> m_syncArchive;  // 0x60
    xp2::Type<"FAutoVariable<int, void>"> m_iLandPlots;  // 0xf8
    xp2::Type<"FAutoVariable<int, void>"> m_iOwnedPlots;  // 0x110
    xp2::Type<"FAutoVariable<int, void>"> m_iNaturalWonderCount;  // 0x128
    xp2::Type<"FAutoVariable<eastl::vector<int, eastl::allocator>, void>"> m_aiResourceCount;  // 0x140
    xp2::Type<"FAutoVariable<eastl::vector<int, eastl::allocator>, void>"> m_aiLandResourceCount;  // 0x170
    xp2::Type<"FAutoVariable<eastl::vector<GameCore::Map::Plot::Instance, eastl::allocator>, void>"> m_aPlots;  // 0x1a0
    xp2::Type<"FAutoVariable<GameCore::Map::UnitContainer, void>"> m_kUnits;  // 0x1d0
    GameCore::Map::InstanceValues * m_pkValues;  // 0x288
};

} // namespace xp2::GameCore::Map
