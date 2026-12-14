#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Cache::Unit {

class Archaeology {
public:
    // XP2 declaration 0x27b03a0
    int GetArtifactIndex() const;
    // XP2 declaration 0x27b0400
    GameCore::GreatWorkListIndex GetGreatWorkIndex() const;
    // XP2 declaration 0x27b0460
    GameCore::IDType GetHomeCityID() const;
    // XP2 declaration 0x27b04c0
    GameCore::BuildingTypes GetHomeBuilding() const;
    // XP2 declaration 0x27fcc60
    Archaeology(GameCore::Cache::Unit::Instance * pkParent);
    // XP2 declaration 0x27fcc70
    void Initialize(const GameCore::Unit::Archaeology * pkUnitArchaeology, bool bInitailizeChildObjects);
    // XP2 declaration 0x27fcc80
    void Update(const GameCore::Unit::Archaeology * pkUnitArchaeology, bool bUpdateChildObjects, bool bSyncCheck);
    // XP2 declaration 0x27fccc0
    // DWARF: static void Fill(const GameCore::Unit::Archaeology * pkUnitArchaeology, GameCore::Cache::Unit::Archaeology::Variants * pkBuffer);
    static void Fill(const GameCore::Unit::Archaeology * pkUnitArchaeology, xp2::Type<"GameCore::Cache::Unit::Archaeology::Variants"> * pkBuffer);
    // XP2 declaration 0x27fcce0
    void Update(const GameCore::Cache::UnitArchaeology::EventStream::Entry & kEntry, bool bUpdateChildObjects);
    // XP2 declaration 0x27fccf0
    void GetActivationPlots(GameCore::Cache::Unit::PlotList & kPlots, int range) const;
    // XP2 declaration 0x27fcd40
    GameCore::Cache::Unit::Instance * GetUnit() const;
    // XP2 declaration 0x27fcd50
    void GetAreaHighlightPlots(GameCore::Cache::Unit::PlotList & kPlots) const;
private:
    GameCore::Cache::Unit::Instance * m_pkParent;  // 0x0
    xp2::Type<"GameCore::Cache::Unit::Archaeology::Variants"> m_Variants;  // 0x8
};

} // namespace xp2::GameCore::Cache::Unit
