#pragma once

#include "xp2/types.hpp"
#include "GameCore/UnitRockBand/Reflection/Variants1.hpp"

namespace GameCore::Cache::Unit {

class RockBand {
public:
    RockBand(GameCore::Cache::Unit::Instance * pkParent);
    // XP2 declaration 0x2807f20
    void Initialize(const GameCore::Unit::RockBand * pkUnitRockBand, bool bInitailizeChildObjects);
    // XP2 declaration 0x2807f30
    void Update(const GameCore::Unit::RockBand * pkUnitRockBand, bool bUpdateChildObjects, bool bSyncCheck);
    // XP2 declaration 0x2807f80
    static void Fill(const GameCore::Unit::RockBand * pkUnitRockBand, GameCore::UnitRockBand::Reflection::Variants1 * pkBuffer);
    // XP2 declaration 0x2807fc0
    void Update(const GameCore::Cache::UnitRockBand::EventStream::Entry & kEntry, bool bUpdateChildObjects);
    int GetRockBandLevel() const;
    int GetAlbumSales() const;
    bool IsMaxLevel() const;
    bool IsMaxPromotions() const;
    // XP2 declaration 0x2808020
    void GetActivationPlots(GameCore::Cache::Unit::PlotList & kPlots, int range) const;
    GameCore::Cache::Unit::Instance * GetUnit() const;
    // XP2 declaration 0x2808080
    void GetAreaHighlightPlots(GameCore::Cache::Unit::PlotList & kPlots) const;
protected:
    GameCore::Cache::Unit::Instance * m_pkParent;  // 0x0
    GameCore::UnitRockBand::Reflection::Variants1 m_Variants;  // 0x8
};

} // namespace GameCore::Cache::Unit
