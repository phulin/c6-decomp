#include "GameCore/Cache/Unit/GreatPerson.hpp"
#include "GameCore/Cache/Unit/Instance.hpp"
#include "GameCore/Cache/UnitGreatPerson/EventStream/Entry.hpp"
#include "GameCore/Unit/GreatPerson.hpp"
#include "GameCore/Cache/Context/Functions.hpp"
#include "GameCore/Cache/Map/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/Player/UnitID.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Unit/CManager.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Movement/PlotEntry.inl"
#include "Types/LinearAlloc/DefaultInline.inl"
#include "Types/Vector.inl"
#include "GameCore/Definition/GreatPersonIndividual.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "au/GameCore/Cache/Unit/GreatPerson.cpp.h"

namespace GameCore::Cache::Unit {

// Linux XP2 RVA 0x2803100
GreatPerson::GreatPerson(GameCore::Cache::Unit::Instance * pkParent)
    : m_pkParent(pkParent) {}

// Linux XP2 RVA 0x28031e0
void GreatPerson::Update(const GameCore::Cache::UnitGreatPerson::EventStream::Entry & kEntry, bool) {
    m_Variants = kEntry.m_kVariants;
}

// Linux XP2 RVA 0x28031f0
GameCore::GreatPersonIndividualTypes GreatPerson::GetIndividual() const {
    return m_Variants.m_eIndividual;
}

// Linux XP2 RVA 0x2803200
GameCore::GreatPersonClassTypes GreatPerson::GetClass() const {
    return m_Variants.m_eClass;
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
