#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Map/Component/IInstance.hpp"

namespace xp2::GameCore::Map::Terrain {

class Manager : public GameCore::Map::Component::IInstance {
public:
    // XP2 declaration 0x2ccea80
    void ClearCoastalFlooding(const GameCore::Player::CityID kCityID);
    // XP2 declaration 0x2deda40
    static const GameCore::Map::Terrain::Manager & Get(const GameCore::Map::IInstance * pkParent);
    // XP2 declaration 0x2deda60
    static const GameCore::Map::Terrain::Manager & Get(const GameCore::Map::IInstance & kParent);
    // XP2 declaration 0x2dedaa0
    static GameCore::Map::Terrain::Manager & Edit(GameCore::Map::IInstance * pkParent);
    // XP2 declaration 0x2dedac0
    static GameCore::Map::Terrain::Manager & Edit(GameCore::Map::IInstance & kParent);
    // XP2 declaration 0x2dedae0
    static void RegisterComponent(const char * pszComponentID, GameCore::Map::CreateComponentFunc kFunc);
    // XP2 declaration 0x2dedb50
    static GameCore::Map::Terrain::Manager * CreateComponent(GameCore::Map::IInstance * pkParent);
    // XP2 declaration 0x2df0190
    virtual bool Read(Serialization::IStream & loadFrom, unsigned int uiBlockSize);
    // XP2 declaration 0x2df02b0
    virtual bool Write(Serialization::OStream & saveTo) const;
    // XP2 declaration 0x2df1450
    bool FillCache(int iPlotIndex, GameCore::Map::Reflection::CoastalLowLand1 * pOut) const;
    // XP2 declaration 0x2df3290
    // XP2 declaration 0x2df3300
    virtual ~Manager();
private:
    unsigned int ms_uiComponentIndex;
    xp2::Type<"FAutoArchiveClassContainer<GameCore::Map::Terrain::Manager>"> m_syncArchive;  // 0x18
    xp2::Type<"GameCore::Map::Terrain::CoastalLowlandDataHandler"> m_kCoastalLowlandData;  // 0xb0
    xp2::Type<"FAutoVariable<eastl::vector<GameCore::Map::Terrain::Desert, eastl::allocator>, GameCore::Map::Terrain::Manager>"> m_aDeserts;  // 0x108
    xp2::Type<"FAutoVariable<eastl::vector<GameCore::Map::Terrain::MountainRange, eastl::allocator>, GameCore::Map::Terrain::Manager>"> m_aMountainRanges;  // 0x138
    xp2::Type<"FAutoVariable<eastl::vector<GameCore::Map::Terrain::NamedTerritory, eastl::allocator>, GameCore::Map::Terrain::Manager>"> m_aNamedLakes;  // 0x168
    xp2::Type<"FAutoVariable<eastl::vector<GameCore::Map::Terrain::NamedTerritory, eastl::allocator>, GameCore::Map::Terrain::Manager>"> m_aNamedOceans;  // 0x198
    xp2::Type<"FAutoVariable<eastl::vector<GameCore::Map::Terrain::NamedTerritory, eastl::allocator>, GameCore::Map::Terrain::Manager>"> m_aNamedSeas;  // 0x1c8
};

} // namespace xp2::GameCore::Map::Terrain
