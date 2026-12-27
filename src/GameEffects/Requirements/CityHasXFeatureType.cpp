#include "GameEffects/Requirements/CityHasXFeatureType.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/Feature.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/BuildQueue.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/City/Power.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/ObjectPairing/Manager.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Unit/Operations/TeleportTo.hpp"
#include "GameCore/Unit/RockBand.hpp"
#include "GameCore/Message/Signal.inl"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/ICityInterface.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/RequirementState.hpp"
#include "GameEffects/Requirements/CityHasAnyWonder.hpp"
#include "GameEffects/Requirements/CityHasResourceTypeImproved.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Requirements/CityHasXFeatureType.cpp.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23b23e0
const char * CityHasXFeatureType::GetTypeName() { return "REQUIREMENT_CITY_HAS_X_FEATURE_TYPE"; }

// Linux XP2 RVA 0x23b23f0
void CityHasXFeatureType::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23b2400
bool CityHasXFeatureType::OnInitialize(const GameEffects::RequirementParameters & parameters) {
    const GameEffects::ArgumentProcessor args(parameters);
    m_Amount = args.GetNumericValue("Amount", FixedPointT<8>(0)).AsInt();
    m_eFeatureType = static_cast<GameCore::FeatureTypes>(args.GetDefinitionIndex(
        "FeatureType", GameCore::Definitions::GetFeatureDefinitions(), UINT32_MAX));

    auto & signals = parameters.GameEffects.GetSignals();
    m_OnCityConqueredHandle = signals.OnCityConquered.Subscribe(
        // Linux XP2 RVA 0x24101f0
        [this](GameCore::PlayerTypes ePlayer, const GameCore::City::Instance * city) {
            OnConstCityInstancePlayerTypes(city, ePlayer);
        });
    m_OnPlotAnnexedHandle = signals.OnPlotAnnexed.Subscribe(
        // Linux XP2 RVA 0x2410300
        [this](GameCore::PlayerTypes ePlayer, GameCore::City::Instance * city,
               GameCore::Map::Plot::Instance *, GameCore::Player::CityID) {
            OnConstCityInstancePlayerTypes(city, ePlayer);
        });
    return true;
}

// Linux XP2 RVA 0x23b26a0
GameEffects::RequirementState CityHasXFeatureType::Test() {
    const auto * view = GetSubject()->QueryInterface<GameEffects::ICityInterface>();
    if (view) {
        const auto * city = view->GetCity();
        if (city) {
            int count = 0;
            const auto * map = GameCore::Context::Globals::GetMap();
            const auto * cityPlot = map->GetPlot(city->GetLocation());
            const auto feature = m_eFeatureType;
            map->IterateNeighbors(cityPlot, 3,
                // Linux XP2 RVA 0x24103e0
                [&count, feature, &city](const GameCore::Map::Plot::Instance * plot) {
                    if (!plot) return;
                    if (plot->GetOwner() == city->GetOwner() && plot->GetFeatureType() == feature) ++count;
                });
            if (count >= m_Amount) return RequirementState::Met;
        }
    }
    return RequirementState::NotMet;
}

// Linux XP2 RVA 0x23b27d0
void CityHasXFeatureType::OnConstCityInstancePlayerTypes(
    const GameCore::City::Instance * city, GameCore::PlayerTypes ePlayer) {
    if (!city) return;
    const auto * view = GetSubject()->QueryInterface<GameEffects::ICityInterface>();
    const auto * subject = view ? view->GetCity() : nullptr;
    if (subject && subject->GetOwner() == ePlayer) Invalidate();
}

// Linux XP2 RVA 0x23b2600
// Linux XP2 RVA 0x23b2680
CityHasXFeatureType::~CityHasXFeatureType() {
    m_OnCityConqueredHandle.Unsubscribe();
    m_OnPlotAnnexedHandle.Unsubscribe();
}

} // namespace GameEffects::Requirements

#include "GameEffects/IRequirementFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/RequirementFactory.inl"
#include "GameEffects/Requirements/CityHasXFeatureType.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::CityHasXFeatureType>> autoregCityHasXFeatureType;
}
