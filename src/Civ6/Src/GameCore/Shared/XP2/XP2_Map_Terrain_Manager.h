#pragma once

#include "Civ6/Src/GameCore/XP2/Target/Target_Map_Instance.h"

#include "Reconstruction/inc/Libraries.hpp"

class AutoVariableString;

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameCore::Map::Terrain {

class Desert {
public:
    GameCore::NamedDesertTypes m_eDesert;
    int m_iTerritory;
    uint m_uiDiscoveringCivHash;
    ::String::Basic m_szCustomName;
    // XP2 declaration 0x2df3110
    AutoVariableString toString() const;
};

} // namespace GameCore::Map::Terrain

class AutoVariableString;

namespace GameCore::Map::Terrain {

class MountainRange {
public:
    GameCore::NamedMountainTypes m_eMountainRange;
    int m_iTerritory;
    uint m_uiDiscoveringCivHash;
    ::String::Basic m_szCustomName;
    // XP2 declaration 0x2df3190
    AutoVariableString toString() const;
};

} // namespace GameCore::Map::Terrain

class AutoVariableString;

namespace GameCore::Map::Terrain {

class NamedTerritory {
public:
    int m_eNamedTerritory;
    int m_iTerritory;
    uint m_uiDiscoveringCivHash;
    ::String::Basic m_szCustomName;
    // XP2 declaration 0x2df3210
    AutoVariableString toString() const;
};

} // namespace GameCore::Map::Terrain

namespace GameCore::Map::Terrain { class NamedTerritory; }

namespace GameCore::Map::Terrain {

using NamedTerritoryList = eastl::vector<GameCore::Map::Terrain::NamedTerritory, eastl::allocator>;

} // namespace GameCore::Map::Terrain

class AutoVariableString;

#include "Civ6/Src/GameCore/Interfaces/GameCore_Map_Reflection.h"

namespace GameCore::Map::Terrain {

class CoastalLowland : public GameCore::Map::Reflection::CoastalLowLand1 {
public:
    // XP2 declaration 0x2df30a0
    AutoVariableString toString() const;
};

} // namespace GameCore::Map::Terrain

namespace GameCore::Map::Terrain { class CoastalLowland; }

namespace GameCore::Map::Terrain {

using CoastalLowlandList = eastl::vector<GameCore::Map::Terrain::CoastalLowland, eastl::allocator>;

} // namespace GameCore::Map::Terrain

class FAutoArchive;
namespace GameCore::Map { class IInstance; }
namespace GameCore::Player { class CityID; }
namespace GameCore { struct PlotCoord; }

#include "CivTech/Libs/AutoVariable/FAutoVariable.h"

namespace GameCore::Map::Terrain {

class CoastalLowlandDataModel {
    using ParentType = GameCore::Map::IInstance;
    using PlotArray = eastl::vector<int, eastl::allocator>;
    using CityLowlandsEnumerator = std::function<void (GameCore::PlotCoord)>;
    using BuildingTypesArray = eastl::vector<GameCore::BuildingTypes, eastl::allocator>;
protected:
    GameCore::Map::Terrain::CoastalLowlandDataModel::BuildingTypesArray m_aFloodProtectionBuildingTypes;
    GameCore::Map::Terrain::CoastalLowlandDataModel::ParentType * m_pkParent;
    FAutoVariable<eastl::vector<GameCore::Map::Terrain::CoastalLowland, eastl::allocator>, GameCore::Map::Terrain::CoastalLowlandDataModel> m_aCoastalLowlands;
public:
    // XP2 declaration 0x2dedbd0
    CoastalLowlandDataModel(GameCore::Map::Terrain::CoastalLowlandDataModel::ParentType * pkParent);
    // XP2 declaration 0x2df1ec0
    const GameCore::Map::Terrain::CoastalLowlandDataModel::ParentType & GetParent() const;
    GameCore::Map::Terrain::CoastalLowlandDataModel::ParentType & EditParent();
    // XP2 declaration 0x2dedd70
    const GameCore::Map::Terrain::CoastalLowland * GetCoastalLowLand(int iPlotIndex) const;
    // XP2 declaration 0x2deddc0
    GameCore::CoastalLowlandTypes GetCoastalLowlandType(int iPlotIndex) const;
    // XP2 declaration 0x2dedde0
    bool IsFlooded(int iPlotIndex) const;
    // XP2 declaration 0x2dede00
    bool IsSubmerged(int iPlotIndex) const;
    // XP2 declaration 0x2dede20
    bool IsProtected(int iPlotIndex) const;
    // XP2 declaration 0x2dede40
    void GetProtectedPlots(GameCore::Map::Terrain::CoastalLowlandDataModel::PlotArray & kPlots, const GameCore::Player::CityID & kCityID, GameCore::CoastalLowlandTypes eLowlandType) const;
    // XP2 declaration 0x2dedf30
    bool HasFloodProtection(const GameCore::Player::CityID & kCityID, GameCore::BuildingTypes * pProtectingBuilding, int * piProgress) const;
    // XP2 declaration 0x2dee130
    bool HasFloodProtectionAt(const GameCore::Player::CityID & kCityID, const GameCore::PlotCoord & kLocation, GameCore::BuildingTypes * pProtectingBuilding, int * piProgress) const;
    // XP2 declaration 0x2dee1e0
    void EnumerateCityCoastalLowlands(const GameCore::Player::CityID & kCityID, GameCore::Map::Terrain::CoastalLowlandDataModel::CityLowlandsEnumerator kEnumerator) const;
    // XP2 declaration 0x2df2700
    const GameCore::Map::Terrain::CoastalLowlandList & GetList() const;
protected:
    // XP2 declaration 0x2dedcd0
    CoastalLowlandDataModel(GameCore::Map::Terrain::CoastalLowlandDataModel::ParentType * pkParent, FAutoArchive & kParentArchive);
    // XP2 declaration 0x2dedc20
    void Initialize();
};

} // namespace GameCore::Map::Terrain

class FAutoArchive;
namespace GameCore::City { class Instance; }
namespace GameCore::Map { class IInstance; }
namespace GameCore::Map { class Instance; }
namespace GameCore::Map::Terrain { class CoastalLowland; }
namespace GameCore::Player { class CityID; }

namespace GameCore::Map::Terrain {

class CoastalLowlandDataHandler : public GameCore::Map::Terrain::CoastalLowlandDataModel {
    using HandlerParentType = GameCore::Map::Instance;
public:
    // XP2 declaration 0x2df1f50
    const GameCore::Map::Terrain::CoastalLowlandDataHandler::HandlerParentType & GetParent() const;
    // XP2 declaration 0x2df1f70
    GameCore::Map::Terrain::CoastalLowlandDataHandler::HandlerParentType & EditParent();
    // XP2 declaration 0x2df22f0
    CoastalLowlandDataHandler(GameCore::Map::IInstance * pkParent, FAutoArchive & kParentArchive);
    // XP2 declaration 0x2dee2b0
    void AddCoastalLowland(int iPlotIndex, GameCore::CoastalLowlandTypes eLowlandType);
    // XP2 declaration 0x2dee610
    GameCore::Map::Terrain::CoastalLowland * EditCoastalLowLand(int iPlotIndex);
    // XP2 declaration 0x2dee660
    void SetFlooded(int iPlotIndex, bool bNewValue);
    // XP2 declaration 0x2dee980
    void SetProtected(int iPlotIndex, bool bNewValue);
    // XP2 declaration 0x2deead0
    void FloodCoast(GameCore::CoastalLowlandTypes eLowlandType, GameCore::RandomEventTypes eEvent);
    // XP2 declaration 0x2def3f0
    void SubmergeCoast(GameCore::CoastalLowlandTypes eLowlandType, GameCore::RandomEventTypes eEvent);
    // XP2 declaration 0x2defd80
    void ClearCoastalFlooding(const GameCore::City::Instance * pkCity);
    // XP2 declaration 0x2defe80
    void ClearCoastalFlooding(const GameCore::Player::CityID kCityID);
    // XP2 declaration 0x2df2660
    GameCore::Map::Terrain::CoastalLowlandList & EditList();
protected:
    // XP2 declaration 0x2def300
    void FloodTile(int iPlotIndex);
    // XP2 declaration 0x2def840
    void SubmergeTile(int iPlotIndex);
    // XP2 declaration 0x2dee7f0
    void SetSubmerged(int iPlotIndex, bool bNewValue);
};

} // namespace GameCore::Map::Terrain

namespace GameCore::City { class Instance; }
namespace GameCore::Map { class IInstance; }
namespace GameCore::Map::Reflection { struct CoastalLowLand1; }
namespace GameCore::Map::Terrain { class CoastalLowlandDataModel; }
namespace GameCore::Map::Territory { class Instance; }
namespace GameCore::Player { class CityID; }
namespace GameCore::XP2::Map { class Instance; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"

#include "Civ6/Src/GameCore/Core/Common/Map_Component.h"
#include "Civ6/Src/GameCore/Core/Common/Map_ComponentAccessor.h"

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

#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
namespace GameCore::Map::Terrain {
inline AutoVariableString Desert::toString() const {
    AutoVariableString text;
    text.reserve(0x100);
    text.sprintf("m_eDesert=%i, m_iTerritory=%i, m_uiDiscoveringCivHash=%i, m_szCustomName=%s",
        m_eDesert, m_iTerritory, m_uiDiscoveringCivHash, m_szCustomName.c_str());
    return text;
}
}

namespace GameCore::Map::Terrain {
inline AutoVariableString MountainRange::toString() const {
    AutoVariableString text;
    text.reserve(0x100);
    text.sprintf("m_eMountainRange=%i, m_iTerritory=%i, m_uiDiscoveringCivHash=%i, m_szCustomName=%s",
        m_eMountainRange, m_iTerritory, m_uiDiscoveringCivHash, m_szCustomName.c_str());
    return text;
}
}

namespace GameCore::Map::Terrain {
inline AutoVariableString NamedTerritory::toString() const {
    AutoVariableString text;
    text.reserve(0x100);
    text.sprintf("m_eNamedTerritory=%i, m_iTerritory=%i, m_uiDiscoveringCivHash=%i, m_szCustomName=%s",
        m_eNamedTerritory, m_iTerritory, m_uiDiscoveringCivHash, m_szCustomName.c_str());
    return text;
}
}

namespace GameCore::Map::Terrain {
inline AutoVariableString CoastalLowland::toString() const {
    AutoVariableString text;
    text.reserve(0x100);
    text.sprintf("m_eLowland=%i, m_iPlotIndex=%i, m_bFlooded=%i, m_bSubmerged=%i, m_bProtected=%i",
        m_eLowland, m_iPlotIndex, m_bFlooded, m_bSubmerged, m_bProtected);
    return text;
}
}

namespace GameCore::Map {
inline const GameCore::Map::Terrain::CoastalLowlandList & Terrain::CoastalLowlandDataModel::GetList() const {
    return m_aCoastalLowlands.get();
}
}
namespace GameCore::Map {
inline const GameCore::Map::Terrain::CoastalLowlandDataModel::ParentType & Terrain::CoastalLowlandDataModel::GetParent() const {
    return *m_pkParent;
}
}

namespace GameCore::Map {
inline Terrain::CoastalLowlandDataHandler::CoastalLowlandDataHandler(GameCore::Map::IInstance * pkParent, FAutoArchive & kParentArchive) : CoastalLowlandDataModel(pkParent, kParentArchive) {}
}

namespace GameCore::Map {
inline const GameCore::Map::Terrain::CoastalLowlandDataHandler::HandlerParentType & Terrain::CoastalLowlandDataHandler::GetParent() const {
    return *static_cast<HandlerParentType*>(m_pkParent);
}
}
namespace GameCore::Map {
inline GameCore::Map::Terrain::CoastalLowlandDataHandler::HandlerParentType & Terrain::CoastalLowlandDataHandler::EditParent() {
    return *static_cast<HandlerParentType*>(m_pkParent);
}
}

namespace GameCore::Map::Terrain {

// Linux XP2 RVA 0x2df2660
inline GameCore::Map::Terrain::CoastalLowlandList & CoastalLowlandDataHandler::EditList() {
    return m_aCoastalLowlands.edit();
}

inline const GameCore::Map::Terrain::CoastalLowlandDataModel & Manager::GetCoastalLowlands() const {
    return m_kCoastalLowlandData;
}

inline bool Manager::IsFlooded(int plot) const {
    return GetCoastalLowlands().IsFlooded(plot);
}

inline GameCore::Map::Terrain::CoastalLowlandDataHandler & Manager::EditCoastalLowlands() {
    return m_kCoastalLowlandData;
}

inline GameCore::CoastalLowlandTypes Manager::GetCoastalLowlandType(int plot) const {
    return GetCoastalLowlands().GetCoastalLowlandType(plot);
}

inline bool Manager::IsSubmerged(int plot) const {
    return GetCoastalLowlands().IsSubmerged(plot);
}

inline void Manager::FloodCoast(CoastalLowlandTypes eLowlandType, RandomEventTypes eEvent) {
    EditCoastalLowlands().FloodCoast(eLowlandType, eEvent);
}

inline void Manager::SubmergeCoast(CoastalLowlandTypes eLowlandType, RandomEventTypes eEvent) {
    EditCoastalLowlands().SubmergeCoast(eLowlandType, eEvent);
}

inline void Manager::ClearCoastalFlooding(const City::Instance * pkCity) {
    EditCoastalLowlands().ClearCoastalFlooding(pkCity);
}

inline void Manager::ClearCoastalFlooding(const GameCore::Player::CityID kCityID) {
    EditCoastalLowlands().ClearCoastalFlooding(kCityID);
}

inline const XP2::Map::Instance & Manager::GetParent() const {
    return *static_cast<const XP2::Map::Instance*>(m_pkParent);
}

} // namespace GameCore::Map::Terrain
