#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_GreatPerson.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Instance.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_GreatPerson_EventStream.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_GreatPerson.h"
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
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatPersonIndividual.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "au/GameCore/Cache/Unit/GreatPerson.cpp.h"

namespace GameCore::Cache::Unit {

// Linux XP2 RVA 0x2803100
GreatPerson::GreatPerson(GameCore::Cache::Unit::Instance * pkParent)
    : m_pkParent(pkParent) {}

// Linux XP2 RVA 0x28031e0
void GreatPerson::Update(const GameCore::Cache::UnitGreatPerson::EventStream::Entry & kEntry, bool) {
    m_Variants = kEntry.m_kVariants;
}

// Linux XP2 RVA 0x2803210
int GreatPerson::GetActionCharges() const {
    return m_Variants.m_iActionCharges;
}

// Linux XP2 RVA 0x2803220
bool GreatPerson::HasPassiveEffect() const {
    return m_Variants.m_bHasPassiveEffect;
}

// Linux XP2 RVA 0x28032c0
GameCore::Cache::Unit::Instance * GreatPerson::GetUnit() const {
    return m_pkParent;
}

// Linux XP2 RVA 0x2803430
bool GreatPerson::IsGreatPerson() const {
    return static_cast<int>(m_Variants.m_eIndividual) != -1 && static_cast<int>(m_Variants.m_eClass) != -1;
}

} // namespace GameCore::Cache::Unit

namespace GameCore::Cache::Unit {

// Linux XP2 RVA 0x2803230
String::Basic GreatPerson::GetPassiveNameText() const {
    return m_Variants.m_sPassiveNameText;
}

// Linux XP2 RVA 0x2803250
String::Basic GreatPerson::GetPassiveEffectText() const {
    return m_Variants.m_sPassiveEffectText;
}

// Linux XP2 RVA 0x2803270
void GreatPerson::GetActivationPlots(PlotList& kPlots, int range) const {
    if (const auto* unit = GameCore::Unit::CManager::GetUnit(GetUnit()->GetComponentID())) unit->GetGreatPerson().GetActivationPlots(kPlots, range);
}

// Linux XP2 RVA 0x28032d0
void GreatPerson::GetAreaHighlightPlots(PlotList& kPlots) const {
    const auto* individual = GameCore::Definitions::GetGreatPersonIndividualDefinitions().At(static_cast<uint>(GetIndividual()));
    const auto* unit = GetUnit();
    if (individual && unit && individual->GetAreaHighlightRadius().IsValid()) {
        kPlots.clear();
        const int radius = individual->GetAreaHighlightRadius().Get();
        const auto& map = Context::GetMap();
        for (int dx = -radius; dx <= radius; ++dx) {
            for (int dy = -radius; dy <= radius; ++dy) {
                if (const auto* plot = map.GetPlotFromDeltaWithRangeCheck(GetUnit()->GetLocation(), dx, dy, radius))
                    kPlots.push_back(GameCore::Unit::Movement::PlotEntry(plot->GetIndex()));
            }
        }
    }
}

} // namespace GameCore::Cache::Unit

#include "au/GameCore/Cache/Unit/GreatPersonUpdate.cpp.h"

namespace GameCore::Cache::Unit {

// Linux XP2 RVA 0x2803110
void GreatPerson::Initialize(const GameCore::Unit::GreatPerson* pkSource, bool) { Update(pkSource, false, false); }

// Linux XP2 RVA 0x2803120
void GreatPerson::Update(const GameCore::Unit::GreatPerson* pkSource, bool, bool bSyncCheck) {
    if (bSyncCheck) {
        GameCore::UnitGreatPerson::Reflection::Variants1 kVariants;
        Fill(pkSource, &kVariants);
    }
    Fill(pkSource, &m_Variants);
}

// Linux XP2 RVA 0x2803180
void GreatPerson::Fill(const GameCore::Unit::GreatPerson* pkSource, GameCore::UnitGreatPerson::Reflection::Variants1* pkBuffer) {
    pkBuffer->m_eIndividual = pkSource->GetIndividual();
    pkBuffer->m_eClass = pkSource->GetClass();
    pkBuffer->m_iActionCharges = pkSource->GetActionCharges();
    pkBuffer->m_bHasPassiveEffect = pkSource->HasPassiveEffect();
    pkSource->GetPassiveNameText(pkBuffer->m_sPassiveNameText);
    pkSource->GetPassiveEffectText(pkBuffer->m_sPassiveEffectText);
}

} // namespace GameCore::Cache::Unit
