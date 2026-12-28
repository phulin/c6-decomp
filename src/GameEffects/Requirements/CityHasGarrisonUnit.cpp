#include "GameEffects/Requirements/CityHasGarrisonUnit.hpp"
#include "GameCore/Game/Signals.hpp"
#include "c6elems.hpp"
#include "GameCore/City/Districts.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Utility.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/TPlotCoord2.inl"
#include "GameEffects/ICityInterface.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/BuildQueue.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/City/Power.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/ObjectPairing/Manager.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/UnitID.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Operations/TeleportTo.hpp"
#include "GameCore/Unit/RockBand.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/Requirements/CityHasAnyWonder.hpp"
#include "GameEffects/Requirements/CityHasResourceTypeImproved.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Requirements/CityHasGarrisonUnit.cpp.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23b0cd0
const char * CityHasGarrisonUnit::GetTypeName() { return "REQUIREMENT_CITY_HAS_GARRISON_UNIT"; }

// Linux XP2 RVA 0x23b0ce0
void CityHasGarrisonUnit::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23b0cf0
bool CityHasGarrisonUnit::OnInitialize(const GameEffects::RequirementParameters & parameters) {
    const GameEffects::ArgumentProcessor arguments(parameters);
    m_MilitaryFormation = GameCore::Definition::Utility::NameToMilitaryFormationType(
        GameCore::Utilities::MakeHash(arguments.GetStringValue("MilitaryFormation", "").c_str()));

    if (GetSubject()->TryQueryInterface<GameEffects::ICityInterface>()) {
        auto& signals = parameters.GameEffects.GetSignals();
        m_OnUnitMovedEventHandle = signals.OnUnitMoved.Subscribe(
            // Linux XP2 RVA 0x240f850
            [this](GameCore::Unit::Instance * unit, const GameCore::PlotCoord & from,
                   const GameCore::PlotCoord & to) {
                OnUnitMoved(unit, from, to);
            });
    }
    return true;
}

// Linux XP2 RVA 0x23b0e50
// Linux XP2 RVA 0x23b0eb0
CityHasGarrisonUnit::~CityHasGarrisonUnit() {
    m_OnUnitMovedEventHandle.Unsubscribe();
}

// Linux XP2 RVA 0x23b0ed0
RequirementState CityHasGarrisonUnit::Test() {
    const auto* view = GetSubject()->QueryInterface<ICityInterface>();
    const auto* city = view ? view->GetCity() : nullptr;
    if (!city) return RequirementState::NotMet;
    const auto& districtIDs = city->GetDistricts();
    for (auto id = districtIDs.begin(), end = districtIDs.end(); id != end; ++id) {
        const auto* district = city->GetDistricts().GetDistrictByID(*id);
        if (!district) continue;
        const auto* movedUnit = pMovedUnit;
        const bool defensible = district->IsDefensible();
        if (movedUnit) {
            if (!defensible) continue;
            if (district->GetDefinition()->IsInternalOnly()) continue;
            if (!(district->GetLocation() == pMovedUnit->GetLocation())) continue;
            if (m_MilitaryFormation != GameCore::MilitaryFormationTypes::NO_MILITARY_FORMATION &&
                m_MilitaryFormation != pMovedUnit->GetMilitaryFormation()) continue;
            return RequirementState::Met;
        } else {
            if (!defensible) continue;
            if (!district->HasGarrisonedUnit()) continue;
            const auto* unit = district->GetGarrisonedUnit();
            if (!unit) continue;
            if (m_MilitaryFormation != GameCore::MilitaryFormationTypes::NO_MILITARY_FORMATION &&
                m_MilitaryFormation != unit->GetMilitaryFormation()) continue;
            return RequirementState::Met;
        }
    }
    return RequirementState::NotMet;
}

// Linux XP2 RVA 0x23b1050
void CityHasGarrisonUnit::OnUnitMoved(
    GameCore::Unit::Instance * pUnit,
    const GameCore::PlotCoord &,
    const GameCore::PlotCoord & to) {
    const auto * city = GetSubject()->QueryInterface<GameEffects::ICityInterface>();
    // XP2 performs this read before the interface-null check.
    (void)city->GetCityComponentId().GetPlayer();
    if (!city) return;
    if (city->GetCityComponentId().GetPlayer() != pUnit->GetComponentID().GetPlayer()) return;
    if (!pUnit->CanAttack()) return;

    if (city->GetCity()->GetLocation() == to) {
        pMovedUnit = pUnit;
        Invalidate();
        return;
    }
    pMovedUnit = nullptr;
    Invalidate();
}

} // namespace GameEffects::Requirements

#include "GameEffects/IRequirementFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/RequirementFactory.inl"
#include "GameEffects/Requirements/CityHasGarrisonUnit.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::CityHasGarrisonUnit>> autoregCityHasGarrisonUnit;
}
