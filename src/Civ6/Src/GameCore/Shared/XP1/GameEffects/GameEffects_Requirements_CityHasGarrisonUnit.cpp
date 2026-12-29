#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Requirements_CityHasGarrisonUnit.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Reconstruction/inc/c6elems.hpp"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Converter.h"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/TPlotCoord2.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Power.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Yields.h"
#include "Civ6/Src/GameCore/Shared/Base/ObjectPairingManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_TeleportTo.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_RockBand.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_CityHasAnyWonder.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_CityHasResourceTypeImproved.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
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

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_SimpleRequirementFactory.parts/RequirementFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::CityHasGarrisonUnit>> autoregCityHasGarrisonUnit;
}
