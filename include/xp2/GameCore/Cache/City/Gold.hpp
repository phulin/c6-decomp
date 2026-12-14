#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Cache::City {

class Gold {
public:
    // XP2 declaration 0x2719870
    Gold(GameCore::Cache::City::Instance * pkParent);
    // XP2 declaration 0x2719880
    void Initialize(const GameCore::City::Gold * pkCityGold, bool bInitailizeChildObjects);
    // XP2 declaration 0x2719890
    // DWARF: static void Fill(const GameCore::City::Gold * pkCityGold, GameCore::Cache::City::Gold::Values & kValues);
    static void Fill(const GameCore::City::Gold * pkCityGold, xp2::Type<"GameCore::Cache::City::Gold::Values"> & kValues);
    // XP2 declaration 0x27198a0
    void Update(const GameCore::City::Gold * pkCityGold, bool bUpdateChildObjects, bool bSyncCheck);
    // XP2 declaration 0x27198b0
    // DWARF: static void Check(const GameCore::City::Gold * pkCityGold, const GameCore::Cache::City::Gold::Values & kValues);
    static void Check(const GameCore::City::Gold * pkCityGold, const xp2::Type<"GameCore::Cache::City::Gold::Values"> & kValues);
    // XP2 declaration 0x27198c0
    void Update(const GameCore::Cache::City::EventStream::Entry & kEventData);
    // XP2 declaration 0x27198e0
    GameCore::Cache::City::Instance * GetCity() const;
    // XP2 declaration 0x27198f0
    int GetPurchaseCost(GameCore::YieldTypes ePurchaseYield, unsigned int eItemHash, GameCore::MilitaryFormationTypes eMilitaryFormation) const;
    // XP2 declaration 0x2719960
    int GetPlotPurchaseCost(GameCore::PlotCoord kCoord) const;
    // XP2 declaration 0x27199c0
    bool CanPlaceUnit(unsigned int iUnitHash) const;
    // XP2 declaration 0x2719a20
    bool IsBuildingFaithPurchaseEnabled(unsigned int iBuildingHash) const;
    // XP2 declaration 0x2719a80
    bool IsUnitFaithPurchaseEnabled(unsigned int iUnitHash) const;
private:
    GameCore::Cache::City::Instance * m_pkParent;  // 0x0
    xp2::Type<"GameCore::Cache::City::Gold::Values"> m_kValues;  // 0x8
};

} // namespace xp2::GameCore::Cache::City
