#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Cache::City::EventStream { class Entry; }
namespace GameCore::Cache::City { class Instance; }
namespace GameCore::City { class Gold; }
namespace GameCore { struct PlotCoord; }

#include "Civ6/Src/GameCore/Interfaces/GameCore_CityGold_Reflection.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameCore::Cache::City {

class Gold {
public:
    struct Values;
    struct Values {
        GameCore::CityGold::Reflection::Variants1 m_kVariants;
    };
protected:
    GameCore::Cache::City::Instance * m_pkParent;
    GameCore::Cache::City::Gold::Values m_kValues;
public:
    // XP2 declaration 0x2719870
    Gold(GameCore::Cache::City::Instance * pkParent);
    // XP2 declaration 0x2719880
    void Initialize(const GameCore::City::Gold * pkCityGold, bool bInitailizeChildObjects);
    // XP2 declaration 0x27198a0
    void Update(const GameCore::City::Gold * pkCityGold, bool bUpdateChildObjects, bool bSyncCheck);
    // XP2 declaration 0x27198c0
    void Update(const GameCore::Cache::City::EventStream::Entry & kEventData);
    // XP2 declaration 0x27198f0
    int GetPurchaseCost(GameCore::YieldTypes ePurchaseYield, uint eItemHash, GameCore::MilitaryFormationTypes eMilitaryFormation) const;
    // XP2 declaration 0x2719960
    int GetPlotPurchaseCost(GameCore::PlotCoord kCoord) const;
    // XP2 declaration 0x27199c0
    bool CanPlaceUnit(uint iUnitHash) const;
    // XP2 declaration 0x2719a20
    bool IsBuildingFaithPurchaseEnabled(uint iBuildingHash) const;
    // XP2 declaration 0x2719a80
    bool IsUnitFaithPurchaseEnabled(uint iUnitHash) const;
    // XP2 declaration 0x27198e0
    GameCore::Cache::City::Instance * GetCity() const;
    // XP2 declaration 0x2719890
    static void Fill(const GameCore::City::Gold * pkCityGold, GameCore::Cache::City::Gold::Values & kValues);
    // XP2 declaration 0x27198b0
    static void Check(const GameCore::City::Gold * pkCityGold, const GameCore::Cache::City::Gold::Values & kValues);
};

} // namespace GameCore::Cache::City

#include "Civ6/Src/GameCore/XP2/Common/City_Gold.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"

namespace GameCore::Cache::City {
inline void Gold::Update(const GameCore::City::Gold *, bool, bool) {}
}
