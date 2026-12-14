#pragma once

#include "XP2/Types.hpp"
#include "GameCore/UnitArchaeology/Reflection/Variants1.hpp"

namespace GameCore::Cache::Unit {

class Archaeology {
public:
    using Variants = GameCore::UnitArchaeology::Reflection::Variants1;

    int GetArtifactIndex() const;
    GameCore::GreatWorkListIndex GetGreatWorkIndex() const;
    GameCore::IDType GetHomeCityID() const;
    GameCore::BuildingTypes GetHomeBuilding() const;
    Archaeology(GameCore::Cache::Unit::Instance * pkParent);
    void Initialize(const GameCore::Unit::Archaeology * pkUnitArchaeology, bool bInitailizeChildObjects);
    void Update(const GameCore::Unit::Archaeology * pkUnitArchaeology, bool bUpdateChildObjects, bool bSyncCheck);
    // DWARF: static void Fill(const GameCore::Unit::Archaeology * pkUnitArchaeology, GameCore::Cache::Unit::Archaeology::Variants * pkBuffer);
    static void Fill(const GameCore::Unit::Archaeology * pkUnitArchaeology, Variants * pkBuffer);
    void Update(const GameCore::Cache::UnitArchaeology::EventStream::Entry & kEntry, bool bUpdateChildObjects);
    // XP2 declaration 0x27fccf0
    void GetActivationPlots(GameCore::Cache::Unit::PlotList & kPlots, int range) const;
    GameCore::Cache::Unit::Instance * GetUnit() const;
    // XP2 declaration 0x27fcd50
    void GetAreaHighlightPlots(GameCore::Cache::Unit::PlotList & kPlots) const;
protected:
    GameCore::Cache::Unit::Instance * m_pkParent;  // 0x0
    Variants m_Variants;  // 0x8
};

} // namespace GameCore::Cache::Unit
