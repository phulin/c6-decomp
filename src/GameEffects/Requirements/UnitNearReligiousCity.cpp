#include "GameEffects/Requirements/UnitNearReligiousCity.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Congress/Manager.hpp"
#include "GameCore/Definition/Era.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Game/GreatPeople.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Tag/Repository.hpp"
#include "GameCore/Unit/HealthModifiers.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Operations/Fortify.hpp"
#include "GameCore/Unit/Operations/TeleportTo.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/ProposedCombat.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/Requirements/UnitHasPromotion.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Message/Signal.inl"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/IUnitInterface.hpp"
#include "GameCore/Player/UnitID.hpp"
#include "GameEffects/IPlotInterface.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Religion.hpp"
#include "GameCore/Map/Plot/CityAttributes.hpp"
#include "GameCore/Player/CityID.hpp"
#include "GameCore/City/CManager.hpp"
#include "GameCore/City/Religion.hpp"
#include "au/GameEffects/Requirements/UnitNearReligiousCity.cpp.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x2397a30
void UnitNearReligiousCity::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2397a40
bool UnitNearReligiousCity::OnInitialize(const GameEffects::RequirementParameters & parameters) {
    GameEffects::ArgumentProcessor args(parameters);
    m_bFriendlyCity = args.GetBooleanValue("FriendlyCity", false);

    const auto & subject = GetSubject();
    const auto* plot = subject->QueryInterface<IPlotInterface>();
    const auto* unit = plot ? subject->TryQueryInterface<IUnitInterface>() : nullptr;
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

// Linux XP2 RVA 0x2397fa0
void UnitNearReligiousCity::OnCityChanged(const GameCore::City::Instance * city) {
    if (city) Invalidate();
}

// Linux XP2 RVA 0x2397c90
// Linux XP2 RVA 0x2397d40
UnitNearReligiousCity::~UnitNearReligiousCity() {
    m_OnUnitMovedEventHandle.Unsubscribe();
    m_OnCityChangesReligionEventHandle.Unsubscribe();
    m_OnCityConqueredEventHandle.Unsubscribe();
}

// Linux XP2 RVA 0x2397a20
const char* UnitNearReligiousCity::GetTypeName() {
    return "REQUIREMENT_NEAR_RELIGIOUS_CITY";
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

// Linux XP2 RVA 0x2397d60
RequirementState UnitNearReligiousCity::Test() {
    const auto& subject = GetSubject();
    auto* subjectPlotIFace = subject->QueryInterface<IPlotInterface>();
    if (subjectPlotIFace) {
        auto* subjectUnitInterface = subject->TryQueryInterface<IUnitInterface>();
        if (subjectUnitInterface != nullptr) {
            const auto* pkUnit = subjectUnitInterface->GetUnit();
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
        }
        return RequirementState::NotMet;
    }
    return RequirementState::NeverMet;
}

} // namespace GameEffects::Requirements

#include "GameEffects/IRequirementFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/RequirementFactory.inl"
#include "GameEffects/Requirements/UnitNearReligiousCity.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitNearReligiousCity>> autoregUnitNearReligiousCity;
}
