#pragma once

#if 0 // XP2 scaffold
// GameCore::Cache::City::Gold
namespace GameCore::Cache::City {
class Gold {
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
private:
    struct Values;
public:
    // XP2 declaration 0x2719890
    static void Fill(const GameCore::City::Gold * pkCityGold, GameCore::Cache::City::Gold::Values & kValues);
    // XP2 declaration 0x27198b0
    static void Check(const GameCore::City::Gold * pkCityGold, const GameCore::Cache::City::Gold::Values & kValues);
protected:
    GameCore::Cache::City::Instance * m_pkParent;  // offset 0x0
    GameCore::Cache::City::Gold::Values m_kValues;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::City::Gold::Values
namespace GameCore::Cache::City {
struct Gold::Values {
public:
    GameCore::CityGold::Reflection::Variants1 m_kVariants;  // offset 0x0
};
}
#endif // XP2 scaffold
