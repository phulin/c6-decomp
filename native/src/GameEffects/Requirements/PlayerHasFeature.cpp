#include "GameEffects/Requirements/PlayerHasFeature.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Unit/Operations/TeleportTo.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Map/CityPlots.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Player/Cities.hpp"
#include "GameCore/Player/CityID.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/IPlayerInterface.hpp"
#include "RecycledIDContainer.inl"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x2381a40
void PlayerHasFeature::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2381cd0
// Linux XP2 RVA 0x2381d80
PlayerHasFeature::~PlayerHasFeature() {
    m_OnFeaturePlacedHandle.Unsubscribe();
    m_OnFeatureRemovedHandle.Unsubscribe();
    m_OnPlotAnnexedHandle.Unsubscribe();
}

// Linux XP2 RVA 0x2381a30
const char* PlayerHasFeature::GetTypeName() {
    return "REQUIREMENT_PLAYER_HAS_FEATURE";
}

// Linux XP2 RVA 0x2381da0
RequirementState PlayerHasFeature::Test() {
    const auto* subject = GetSubject()->QueryInterface<IPlayerInterface>();
    if (!subject) return RequirementState::NotMet;
    const auto* player = subject->GetPlayer();
    auto* map = GameCore::Context::Globals::EditMap();
    const auto& cities = map->GetCityPlots();
    for (auto city = player->GetCities().Begin(); city != player->GetCities().End(); ++city) {
        GameCore::Map::CityPlotArray plots;
        cities.GetPurchasedPlots(city->GetComponentID(), plots);
        for (int index : plots) {
            const auto* plot = map->GetPlot(index);
            if (plot && plot->GetFeatureType() == m_Feature) return RequirementState::Met;
        }
    }
    return RequirementState::NotMet;
}

} // namespace GameEffects::Requirements
