#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_UnitNearReligiousCity.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/World_Congress.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"

#include "Civ6/Src/GameCore/XP2/Common/Game_GreatPeople.h"

#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

#include "Civ6/Src/GameCore/Shared/Tag_Repository.h"

#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"

#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_Fortify.h"

#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_TeleportTo.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_CombatProposals.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"

#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_UnitHasPromotion.h"

#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"

#include "Civ6/Src/GameCore/Shared/Signals.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"

#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"

#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"

#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.h"

#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.h"

#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_SimpleRequirementFactory.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x2397a20
const char* UnitNearReligiousCity::GetTypeName() {
    return "REQUIREMENT_NEAR_RELIGIOUS_CITY";
}

// Linux XP2 RVA 0x2397a30
void UnitNearReligiousCity::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2397a40
bool UnitNearReligiousCity::OnInitialize(const GameEffects::RequirementParameters & parameters) {
    GameEffects::ArgumentProcessor args(parameters);
    m_bFriendlyCity = args.GetBooleanValue("FriendlyCity", false);

    const auto* plot = GetSubject()->QueryInterface<IPlotInterface>();
    const auto* unit = plot ? GetSubject()->TryQueryInterface<IUnitInterface>() : nullptr;
    if (unit) {
        {
        auto& signals_ = parameters.GameEffects.GetSignals();
        m_OnUnitMovedEventHandle = signals_.OnUnitMoved.Subscribe(
            // Linux XP2 RVA 0x2409d90
            [this](GameCore::Unit::Instance * unit, const GameCore::PlotCoord & from, const GameCore::PlotCoord & to) {
                OnUnitMoved(unit, from, to);
            });
        }
        {
        auto& signals_ = parameters.GameEffects.GetSignals();
        m_OnCityChangesReligionEventHandle = signals_.OnCityChangesReligion.Subscribe(
            // Linux XP2 RVA 0x2409e70
            [this](GameCore::City::Instance * const & city,
                   const GameCore::ReligionTypes & before,
                   const GameCore::ReligionTypes & after) {
                OnCityChangedReligion(city, before, after);
            });
        }
        {
        auto& signals_ = parameters.GameEffects.GetSignals();
        m_OnCityConqueredEventHandle = signals_.OnCityConquered.Subscribe(
            // Linux XP2 RVA 0x2409f50
            [this](GameCore::PlayerTypes, const GameCore::City::Instance * city) {
                OnCityChanged(city);
            });
        }
    }
    return true;
}

// Linux XP2 RVA 0x2397c90
// Linux XP2 RVA 0x2397d40
UnitNearReligiousCity::~UnitNearReligiousCity() {
    m_OnUnitMovedEventHandle.Unsubscribe();
    m_OnCityChangesReligionEventHandle.Unsubscribe();
    m_OnCityConqueredEventHandle.Unsubscribe();
}

// Linux XP2 RVA 0x2397d60
RequirementState UnitNearReligiousCity::Test() {
    const auto& subject = GetSubject();
    auto* subjectPlotIFace = subject->QueryInterface<IPlotInterface>();
    if (subjectPlotIFace) {
        auto* subjectUnitInterface = subject->TryQueryInterface<IUnitInterface>();
        if (subjectUnitInterface != nullptr) {
            const auto* pkUnit = subjectUnitInterface->GetUnit();
#ifdef _MSC_VER
            // The 2024 game checks for a missing unit first.
            if (pkUnit != nullptr)
#endif
            {
                const auto* map = GameCore::Context::Globals::GetMap();
                const auto* pkPlot = map->GetPlot(pkUnit->GetLocation());
                if (pkPlot != nullptr) {
                    const auto& kPlayer = GameCore::Context::Globals::GetPlayer(pkUnit->GetOwner());
                    auto ePlayerReligion = kPlayer.GetReligion().GetReligionTypeCreated();
                    if (ePlayerReligion == GameCore::ReligionTypes::NO_RELIGION &&
                        kPlayer.GetReligion().GainsFounderBeliefOfMajorityReligion()) {
                        ePlayerReligion = kPlayer.GetReligion().GetReligionInMajorityOfCities();
                    }
                    const auto* pkCity = GameCore::City::CManager::GetCity(pkPlot->GetCityAttributes().GetOwningCity());
                    if (pkCity == nullptr || ePlayerReligion == GameCore::ReligionTypes::NO_RELIGION)
                        return RequirementState::NotMet;

                    if (m_bFriendlyCity) {
                        auto eCityReligion = pkCity->GetReligion().GetMajorityReligion();
                        if (pkCity->GetOwner() == pkUnit->GetOwner() && ePlayerReligion == eCityReligion)
                            return RequirementState::Met;
                        return RequirementState::NotMet;
                    } else {
                        auto eCityReligion = pkCity->GetReligion().GetMajorityReligion();
                        if (pkCity->GetOwner() != pkUnit->GetOwner() && ePlayerReligion == eCityReligion)
                            return RequirementState::Met;
                        return RequirementState::NotMet;
                    }
                }
                return RequirementState::NotMet;
            }
#ifdef _MSC_VER
            return RequirementState::NotMet;
#endif
        }
        return RequirementState::NotMet;
    }
    return RequirementState::NeverMet;
}

// Linux XP2 RVA 0x2397ee0
void UnitNearReligiousCity::OnUnitMoved(
    GameCore::Unit::Instance * pUnit,
    const GameCore::PlotCoord &,
    const GameCore::PlotCoord &) {
    const auto* context = GetContext()->TryQueryInterface<IUnitInterface>();
    if (context && context->GetUnitComponentId() == pUnit->GetComponentID()) Invalidate();
    const auto* subject = GetSubject()->TryQueryInterface<IUnitInterface>();
    if (subject && subject->GetUnitComponentId() == pUnit->GetComponentID()) Invalidate();
}

// Linux XP2 RVA 0x2397f90
void UnitNearReligiousCity::OnCityChangedReligion(
    const GameEffects::CityReference &,
    const GameCore::ReligionTypes & eBefore,
    const GameCore::ReligionTypes & eAfter) {
    if (eBefore != eAfter) Invalidate();
}

// Linux XP2 RVA 0x2397fa0
void UnitNearReligiousCity::OnCityChanged(const GameCore::City::Instance * city) {
    if (city) Invalidate();
}

} // namespace GameEffects::Requirements

namespace {

GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitNearReligiousCity>> autoregUnitNearReligiousCity;

} // namespace
