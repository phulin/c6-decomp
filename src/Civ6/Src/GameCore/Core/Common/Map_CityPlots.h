#pragma once

#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.h"

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Map {

using CityPlotArray = eastl::vector<int, eastl::allocator>;

} // namespace GameCore::Map

namespace GameCore::City { class Instance; }
namespace GameCore::Map { class IInstance; }
namespace GameCore::Map::Plot { class CityAttributes; }
namespace GameCore::Map::Plot { class Instance; }
namespace GameCore { struct PlotCoord; }
namespace GameEffects { class PlotYieldData; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameCore::Map {

class CityPlots {
    enum Values { EMPTY_CITY_ATTRIBUTES = 0, };
protected:
    bool m_Initialized;
    GameCore::Player::CityID m_kEmpty;
    GameCore::Map::IInstance * m_pkParent;
public:
    // XP2 declaration 0x2a41830
    CityPlots(GameCore::Map::IInstance * pkParent);
    // XP2 declaration 0x2a41870
    ~CityPlots();
    // XP2 declaration 0x2a41bb0
    bool Initialize();
    bool IsInitialized() const;
    // XP2 declaration 0x2a41c30
    void Uninitialize();
    const GameCore::Map::Plot::CityAttributes & GetCityAttributes(int, int) const;
    // XP2 declaration 0x2a41890
    const GameEffects::PlotYieldData * GetPlotYieldData(int plotIndex) const;
    // XP2 declaration 0x2a41900
    void RestorePlotYieldData();
    // XP2 declaration 0x2a41a10
    void RestoreValidDomainData();
    // XP2 declaration 0x2a41a80
    void SetValidDomains(GameCore::Map::Plot::Instance * pkPlot);
    // XP2 declaration 0x2a41b40
    bool IsValidForDomain(const GameCore::Map::Plot::Instance * pkPlot, GameCore::DomainTypes eDomain) const;
    // XP2 declaration 0x2a41ca0
    void SetWorkingCity(GameCore::PlotCoord kLocation, GameCore::PlayerTypes ePlayer, int idCity);
    // XP2 declaration 0x2a41ce0
    void SetWorkingCity(GameCore::PlotCoord kLocation, const GameCore::Player::CityID & kID);
    // XP2 declaration 0x2a41d20
    const GameCore::City::Instance * GetWorkingCity(GameCore::PlotCoord kLocation) const;
    // XP2 declaration 0x2a41da0
    GameCore::City::Instance * EditWorkingCity(GameCore::PlotCoord kLocation);
    // XP2 declaration 0x2a41e20
    GameCore::Player::CityID GetWorkingCityID(GameCore::PlotCoord kLocation) const;
    void SetWorkingCityOverride(GameCore::PlotCoord, GameCore::PlayerTypes, int);
    void SetWorkingCityOverride(GameCore::PlotCoord, const GameCore::Player::CityID &);
    const GameCore::City::Instance * GetWorkingCityOverride(GameCore::PlotCoord) const;
    GameCore::City::Instance * EditWorkingCityOverride(GameCore::PlotCoord);
    GameCore::Player::CityID GetWorkingCityOverrideID(GameCore::PlotCoord);
    void SetResourceCityLink(GameCore::PlotCoord, GameCore::PlayerTypes, int);
    void SetResourceCityLink(GameCore::PlotCoord, const GameCore::Player::CityID &);
    const GameCore::City::Instance * GetResourceCityLink(GameCore::PlotCoord) const;
    GameCore::City::Instance * EditResourceCityLink(GameCore::PlotCoord);
    GameCore::Player::CityID GetResourceCityLinkID(GameCore::PlotCoord) const;
    void Purchase(GameCore::PlotCoord, GameCore::PlayerTypes, int);
    void Purchase(GameCore::PlotCoord, const GameCore::Player::CityID &);
    // XP2 declaration 0x2a41e70
    void SetPurchasedByCity(GameCore::PlotCoord kLocation, GameCore::PlayerTypes ePlayer, int idCity);
    // XP2 declaration 0x2a41f70
    void SetPurchasedByCity(GameCore::PlotCoord kLocation, const GameCore::Player::CityID & kID);
    // XP2 declaration 0x2a41fc0
    const GameCore::City::Instance * GetPurchasedByCity(GameCore::PlotCoord kLocation) const;
    // XP2 declaration 0x2a42040
    GameCore::City::Instance * EditPurchasedByCity(GameCore::PlotCoord kLocation);
    // XP2 declaration 0x2a420c0
    GameCore::Player::CityID GetPurchasedByCityID(GameCore::PlotCoord kLocation) const;
    // XP2 declaration 0x2a42110
    uint GetPurchasedPlots(const GameCore::Player::CityID & kID, GameCore::Map::CityPlotArray & kOutput) const;
    // XP2 declaration 0x2a421b0
    void SetPurchasedPlots(const GameCore::Player::CityID & kID, const GameCore::Map::CityPlotArray & kPlots);
    // XP2 declaration 0x2a42370
    void Clear(int iX, int iY);
    void Clear(GameCore::PlotCoord);
    // XP2 declaration 0x2a42400
    void Clear(const GameCore::Player::CityID & kID);
    // XP2 declaration 0x2a423a0
    void Clear(const GameCore::Map::CityPlotArray & kPlots);
    // XP2 declaration 0x2a42500
    static const GameCore::Map::Plot::CityAttributes & GetAttributes(uint uiIndex);
    // XP2 declaration 0x2a42540
    static GameCore::Map::Plot::CityAttributes & EditAttributes(uint uiIndex);
    // XP2 declaration 0x2a42580
    static uint AllocateAttributes();
    // XP2 declaration 0x2a42590
    static void DeallocateAttributes(uint uiIndex);
protected:
    // XP2 declaration 0x2a424a0
    static bool RemovePlotYields(GameCore::Map::Plot::Instance * pkPlot);
};

} // namespace GameCore::Map

#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.h"

namespace GameCore::Map {
inline void CityPlots::SetWorkingCity(PlotCoord location, const GameCore::Player::CityID& id) {
    if (auto* plot = m_pkParent->EditPlot(location.x, location.y))
        plot->EditCityAttributes().SetWorkingCity(id);
}
}
namespace GameCore::Map {
inline void CityPlots::SetPurchasedByCity(PlotCoord location, const GameCore::Player::CityID& id) {
    SetPurchasedByCity(location, id.GetOwner(), static_cast<int>(id.GetID()));
}
}
namespace GameCore::Map {
inline void CityPlots::Clear(int x, int) {
    if (auto* plot = m_pkParent->EditPlot(x, x))
        plot->SetOwner(PlayerTypes::NO_PLAYER, ~0u);
}
}
