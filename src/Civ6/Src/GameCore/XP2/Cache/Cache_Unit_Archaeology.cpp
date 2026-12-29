#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Archaeology.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Instance.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Archaeology_EventStream.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Operations_Manager.h"
#include "Reconstruction/inc/GameCore/Cache/Context/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Cache/Cache_Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Core/Common/Unit_CManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Unit_Movement_PlotList.parts/PlotEntry.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/DefaultInline.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Archaeology.h"
#include "au/GameCore/Cache/Unit/Archaeology.cpp.h"

namespace GameCore::Cache::Unit {

// Linux XP2 RVA 0x27fcc60
Archaeology::Archaeology(GameCore::Cache::Unit::Instance * pkParent)
    : m_pkParent(pkParent) {}

// Linux XP2 RVA 0x27fcc70
void Archaeology::Initialize(const GameCore::Unit::Archaeology * pkUnitArchaeology, bool) {
    Update(pkUnitArchaeology, false, false);
}

// Linux XP2 RVA 0x27fcc80
void Archaeology::Update(const GameCore::Unit::Archaeology * pkUnitArchaeology, bool, bool bSyncCheck) {
    if (bSyncCheck) {
        decltype(m_Variants) check;
        Fill(pkUnitArchaeology, &check);
    }
    Fill(pkUnitArchaeology, &m_Variants);
}

// Linux XP2 RVA 0x27fccc0
void Archaeology::Fill(const GameCore::Unit::Archaeology * pkUnitArchaeology, Archaeology::Variants * pkBuffer) {
    if (!pkBuffer) return;
    *pkBuffer = pkUnitArchaeology->m_kVariants;
}

// Linux XP2 RVA 0x27fcce0
void Archaeology::Update(const GameCore::Cache::UnitArchaeology::EventStream::Entry & kEntry, bool) {
    m_Variants = kEntry.m_kVariants;
}

// Linux XP2 RVA 0x27fcd40
GameCore::Cache::Unit::Instance * Archaeology::GetUnit() const {
    return m_pkParent;
}

// Linux XP2 RVA 0x27fccf0
void Archaeology::GetActivationPlots(PlotList& kPlots, int range) const {
    if (const auto* unit = GameCore::Unit::CManager::GetUnit(GetUnit()->GetComponentID())) unit->GetArchaeology().GetActivationPlots(kPlots, range);
}

// Linux XP2 RVA 0x27fcd50
void Archaeology::GetAreaHighlightPlots(PlotList& kPlots) const {
    if (GetUnit()) {
        kPlots.clear();
        const auto& map = Context::GetMap();
        const int radius = GetUnit()->GetMaxMoves();
        for (int dx = -radius; dx <= radius; ++dx) {
            for (int dy = -radius; dy <= radius; ++dy) {
                if (const auto* plot = map.GetPlotFromDeltaWithRangeCheck(GetUnit()->GetLocation(), dx, dy, radius))
                    kPlots.push_back(GameCore::Unit::Movement::PlotEntry(plot->GetIndex()));
            }
        }
    }
}

} // namespace GameCore::Cache::Unit
