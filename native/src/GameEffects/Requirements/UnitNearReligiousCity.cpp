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
        m_OnUnitMovedEventHandle = parameters.GameEffects.GetSignals().OnUnitMoved.Subscribe(
            // Linux XP2 RVA 0x2409d90
            [this](GameCore::Unit::Instance * unit, const GameCore::PlotCoord & from, const GameCore::PlotCoord & to) {
                OnUnitMoved(unit, from, to);
            });
        m_OnCityChangesReligionEventHandle = parameters.GameEffects.GetSignals().OnCityChangesReligion.Subscribe(
            // Linux XP2 RVA 0x2409e70
            [this](GameCore::City::Instance * const & city,
                   const GameCore::ReligionTypes & before,
                   const GameCore::ReligionTypes & after) {
                OnCityChangedReligion(city, before, after);
            });
        m_OnCityConqueredEventHandle = parameters.GameEffects.GetSignals().OnCityConquered.Subscribe(
            // Linux XP2 RVA 0x2409f50
            [this](GameCore::PlayerTypes, const GameCore::City::Instance * city) {
                OnCityChanged(city);
            });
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
    if (!subject->QueryInterface<IPlotInterface>()) return RequirementState::NeverMet;
    const auto* view = subject->TryQueryInterface<IUnitInterface>();
    if (!view) return RequirementState::NotMet;
    const auto* unit = view->GetUnit();
    const auto* plot = GameCore::Context::Globals::GetMap()->GetPlot(unit->GetLocation());
    if (!plot) return RequirementState::NotMet;

    const auto& player = GameCore::Context::Globals::GetPlayer(unit->GetOwner());
    auto religion = player.GetReligion().GetReligionTypeCreated();
    if (religion == GameCore::ReligionTypes::NO_RELIGION &&
        player.GetReligion().GainsFounderBeliefOfMajorityReligion())
        religion = player.GetReligion().GetReligionInMajorityOfCities();
    const auto* city = GameCore::City::CManager::GetCity(plot->GetCityAttributes().GetOwningCity());
    if (religion == GameCore::ReligionTypes::NO_RELIGION || !city) return RequirementState::NotMet;
    const bool friendly = m_bFriendlyCity;
    const auto majority = city->GetReligion().GetMajorityReligion();
    const auto owner = city->GetOwner();
    const bool sameOwner = owner == unit->GetOwner();
    if (friendly)
        return sameOwner && majority == religion ? RequirementState::Met : RequirementState::NotMet;
    return !sameOwner && majority == religion ? RequirementState::Met : RequirementState::NotMet;
}

} // namespace GameEffects::Requirements
