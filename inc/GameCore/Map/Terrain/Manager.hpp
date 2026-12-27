#pragma once

#include "Libraries.hpp"

namespace GameCore::City { class Instance; }
namespace GameCore::Map { class IInstance; }
namespace GameCore::Map::Reflection { struct CoastalLowLand1; }
namespace GameCore::Map::Terrain { class CoastalLowlandDataModel; }
namespace GameCore::Map::Territory { class Instance; }
namespace GameCore::Player { class CityID; }
namespace GameCore::XP2::Map { class Instance; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "FAutoArchiveClassContainer.hpp"
#include "FAutoVariable.hpp"
#include "GameCore/CivilizationTypes.hpp"
#include "GameCore/CoastalLowlandTypes.hpp"
#include "GameCore/Map/Component/IInstance.hpp"
#include "GameCore/Map/CreateComponentFunc.hpp"
#include "GameCore/Map/Terrain/CoastalLowlandDataHandler.hpp"
#include "GameCore/Map/Terrain/Desert.hpp"
#include "GameCore/Map/Terrain/MountainRange.hpp"
#include "GameCore/Map/Terrain/NamedTerritory.hpp"
#include "GameCore/NamedDesertTypes.hpp"
#include "GameCore/NamedLakeTypes.hpp"
#include "GameCore/NamedMountainTypes.hpp"
#include "GameCore/NamedOceanTypes.hpp"
#include "GameCore/NamedSeaTypes.hpp"
#include "GameCore/RandomEventTypes.hpp"
#include "uint.hpp"

namespace GameCore::Map::Terrain {

class Manager : public GameCore::Map::Component::IInstance {
protected:
    static uint ms_uiComponentIndex;
    FAutoArchiveClassContainer<GameCore::Map::Terrain::Manager> m_syncArchive;
    GameCore::Map::Terrain::CoastalLowlandDataHandler m_kCoastalLowlandData;
    FAutoVariable<eastl::vector<GameCore::Map::Terrain::Desert, eastl::allocator>, GameCore::Map::Terrain::Manager> m_aDeserts;
    FAutoVariable<eastl::vector<GameCore::Map::Terrain::MountainRange, eastl::allocator>, GameCore::Map::Terrain::Manager> m_aMountainRanges;
    FAutoVariable<eastl::vector<GameCore::Map::Terrain::NamedTerritory, eastl::allocator>, GameCore::Map::Terrain::Manager> m_aNamedLakes;
    FAutoVariable<eastl::vector<GameCore::Map::Terrain::NamedTerritory, eastl::allocator>, GameCore::Map::Terrain::Manager> m_aNamedOceans;
    FAutoVariable<eastl::vector<GameCore::Map::Terrain::NamedTerritory, eastl::allocator>, GameCore::Map::Terrain::Manager> m_aNamedSeas;
public:
    // XP2 declaration 0x2deda20
    static const GameCore::Map::Terrain::Manager & Get();
    // XP2 declaration 0x2deda40
    static const GameCore::Map::Terrain::Manager & Get(const GameCore::Map::IInstance * pkParent);
    // XP2 declaration 0x2deda60
    static const GameCore::Map::Terrain::Manager & Get(const GameCore::Map::IInstance & kParent);
    // XP2 declaration 0x2deda80
    static GameCore::Map::Terrain::Manager & Edit();
    // XP2 declaration 0x2dedaa0
    static GameCore::Map::Terrain::Manager & Edit(GameCore::Map::IInstance * pkParent);
    // XP2 declaration 0x2dedac0
    static GameCore::Map::Terrain::Manager & Edit(GameCore::Map::IInstance & kParent);
    // XP2 declaration 0x2dedae0
    static void RegisterComponent(const char * pszComponentID, GameCore::Map::CreateComponentFunc kFunc);
    // XP2 declaration 0x2dedb50
    static GameCore::Map::Terrain::Manager * CreateComponent(GameCore::Map::IInstance * pkParent);
    // XP2 declaration 0x2df2770
    const GameCore::XP2::Map::Instance & GetParent() const;
    GameCore::XP2::Map::Instance & EditParent();
    // XP2 declaration 0x2defea0
    Manager(GameCore::Map::IInstance * pkParent);
    // XP2 declaration 0x2df0100
    virtual void Initialize(GameCore::Map::IInstance * pkParent);
    // XP2 declaration 0x2df0110
    virtual void Uninitialize();
    // XP2 declaration 0x2df0120
    virtual void Reset();
    // XP2 declaration 0x2df0190
    virtual bool Read(::Serialization::IStream & loadFrom, uint uiBlockSize);
    // XP2 declaration 0x2df02b0
    virtual bool Write(::Serialization::OStream & saveTo) const;
    // XP2 declaration 0x2df0340
    void DiscoverTerritory(GameCore::Map::Territory::Instance * pkTerritory, int iPlotIndex, GameCore::CivilizationTypes eDiscoveringCiv);
    // XP2 declaration 0x21d5420
    const GameCore::Map::Terrain::CoastalLowlandDataModel & GetCoastalLowlands() const;
    // XP2 declaration 0x285fc60
    GameCore::Map::Terrain::CoastalLowlandDataHandler & EditCoastalLowlands();
    // XP2 declaration 0x285fb80
    bool IsFlooded(int iPlotIndex) const;
    // XP2 declaration 0x2861e80
    bool IsSubmerged(int iPlotIndex) const;
    // XP2 declaration 0x2861e60
    GameCore::CoastalLowlandTypes GetCoastalLowlandType(int iPlotIndex) const;
    // XP2 declaration 0x2974540
    void FloodCoast(GameCore::CoastalLowlandTypes eLowlandType, GameCore::RandomEventTypes eEvent);
    // XP2 declaration 0x2974560
    void SubmergeCoast(GameCore::CoastalLowlandTypes eLowlandType, GameCore::RandomEventTypes eEvent);
    // XP2 declaration 0x2bd7ac0
    void ClearCoastalFlooding(const GameCore::City::Instance * pkCity);
    // XP2 declaration 0x2ccea80
    void ClearCoastalFlooding(const GameCore::Player::CityID kCityID);
    // XP2 declaration 0x2df1450
    bool FillCache(int iPlotIndex, GameCore::Map::Reflection::CoastalLowLand1 * pOut) const;
protected:
    // XP2 declaration 0x2df0a20
    GameCore::NamedDesertTypes ChooseDesertName(GameCore::CivilizationTypes eDiscoveringCiv);
    // XP2 declaration 0x2df0820
    GameCore::NamedMountainTypes ChooseMountainName(GameCore::CivilizationTypes eDiscoveringCiv);
    // XP2 declaration 0x2df0c20
    GameCore::NamedLakeTypes ChooseLakeName(GameCore::CivilizationTypes eDiscoveringCiv);
    // XP2 declaration 0x2df1020
    GameCore::NamedOceanTypes ChooseOceanName(GameCore::CivilizationTypes eDiscoveringCiv);
    // XP2 declaration 0x2df0e20
    GameCore::NamedSeaTypes ChooseSeaName(GameCore::CivilizationTypes eDiscoveringCiv);
    // XP2 declaration 0x2df1220
    bool IsDesertInGame(GameCore::NamedDesertTypes eDesert) const;
    // XP2 declaration 0x2df1380
    bool IsMountainInGame(GameCore::NamedMountainTypes eMountain) const;
    // XP2 declaration 0x2df13e0
    bool IsLakeInGame(GameCore::NamedLakeTypes eLake) const;
    // XP2 declaration 0x2df13f0
    bool IsOceanInGame(GameCore::NamedOceanTypes eOcean) const;
    // XP2 declaration 0x2df1400
    bool IsSeaInGame(GameCore::NamedSeaTypes eSea) const;
};

} // namespace GameCore::Map::Terrain
