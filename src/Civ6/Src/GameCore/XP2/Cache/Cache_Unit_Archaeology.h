#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Cache::Unit { class Instance; }
namespace GameCore::Cache::UnitArchaeology::EventStream { class Entry; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Core/Cache/Cache_Unit_PlotList.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_IDType.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Archaeology.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_UnitArchaeology_Reflection.h"

namespace GameCore::Cache::Unit {

class Archaeology {
public:
    using Variants = GameCore::Unit::Archaeology::Variants;
protected:
    GameCore::Cache::Unit::Instance * m_pkParent;
    GameCore::Cache::Unit::Archaeology::Variants m_Variants;
public:
    // XP2 declaration 0x27fcc60
    Archaeology(GameCore::Cache::Unit::Instance * pkParent);
    // XP2 declaration 0x27fcc70
    void Initialize(const GameCore::Unit::Archaeology * pkUnitArchaeology, bool bInitailizeChildObjects);
    // XP2 declaration 0x27fcc80
    void Update(const GameCore::Unit::Archaeology * pkUnitArchaeology, bool bUpdateChildObjects, bool bSyncCheck);
    // XP2 declaration 0x27fcce0
    void Update(const GameCore::Cache::UnitArchaeology::EventStream::Entry & kEntry, bool bUpdateChildObjects);
    // XP2 declaration 0x27fccf0
    void GetActivationPlots(GameCore::Cache::Unit::PlotList & kPlots, int range) const;
    // XP2 declaration 0x27fcd50
    void GetAreaHighlightPlots(GameCore::Cache::Unit::PlotList & kPlots) const;
    // XP2 declaration 0x27fcd40
    GameCore::Cache::Unit::Instance * GetUnit() const;
    // XP2 declaration 0x27b0460
    GameCore::IDType GetHomeCityID() const;
    // XP2 declaration 0x27b04c0
    GameCore::BuildingTypes GetHomeBuilding() const;
    // XP2 declaration 0x27b03a0
    int GetArtifactIndex() const;
    // XP2 declaration 0x27b0400
    GameCore::GreatWorkListIndex GetGreatWorkIndex() const;
    // XP2 declaration 0x27fccc0
    static void Fill(const GameCore::Unit::Archaeology * pkUnitArchaeology, GameCore::Cache::Unit::Archaeology::Variants * pkBuffer);
};

inline int Archaeology::GetArtifactIndex() const {
    return m_Variants.m_iArtifactIndex;
}
}
namespace GameCore::Cache::Unit {
inline GameCore::GreatWorkListIndex Archaeology::GetGreatWorkIndex() const {
    return m_Variants.m_iGreatWorkIndex;
}
}
namespace GameCore::Cache::Unit {
inline GameCore::IDType Archaeology::GetHomeCityID() const {
    return m_Variants.m_kHomeCityID;
}
}
namespace GameCore::Cache::Unit {
inline GameCore::BuildingTypes Archaeology::GetHomeBuilding() const {
    return m_Variants.m_eHomeBuilding;
}
}
