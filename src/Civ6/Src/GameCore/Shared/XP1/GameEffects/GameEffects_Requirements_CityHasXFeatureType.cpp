#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Requirements_CityHasXFeatureType.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Power.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Yields.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/ObjectPairingManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_TeleportTo.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_RockBand.h"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_CityHasAnyWonder.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_CityHasResourceTypeImproved.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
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

    auto& signals = parameters.GameEffects.GetSignals();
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

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_SimpleRequirementFactory.parts/RequirementFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::CityHasXFeatureType>> autoregCityHasXFeatureType;
}
