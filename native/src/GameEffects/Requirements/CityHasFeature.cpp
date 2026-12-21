#include "GameEffects/Requirements/CityHasFeature.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Map/CityPlots.hpp"
#include "GameCore/Map/Functions.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Player/CityID.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/BuildQueue.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/City/Power.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/ObjectPairing/Manager.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Unit/Operations/TeleportTo.hpp"
#include "GameCore/Unit/RockBand.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/Requirements/CityHasAnyWonder.hpp"
#include "GameEffects/Requirements/CityHasResourceTypeImproved.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/ICityInterface.hpp"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x2375e20
const char * CityHasFeature::GetTypeName() { return "REQUIREMENT_CITY_HAS_FEATURE"; }

// Linux XP2 RVA 0x2375e30
void CityHasFeature::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2376190
// Linux XP2 RVA 0x2376280
CityHasFeature::~CityHasFeature() {
    m_OnFeaturePlacedHandle.Unsubscribe();
    m_OnFeatureRemovedHandle.Unsubscribe();
    m_OnPlotAnnexedHandle.Unsubscribe();
    m_OnCityBuiltHandle.Unsubscribe();
    m_OnCityDestroyedHandle.Unsubscribe();
}

// Linux XP2 RVA 0x2376410
void CityHasFeature::OnCityChanged(const CityReference& city) {
    const auto* view = GetSubject()->QueryInterface<ICityInterface>();
    if (!view || !city) return;
    const auto* subject = view->GetCity();
    if (subject && subject->GetID() == city->GetID()) Invalidate();
}

// Linux XP2 RVA 0x23762a0
RequirementState CityHasFeature::Test() {
    const auto* view = GetSubject()->QueryInterface<ICityInterface>();
    if (view) {
        const auto* city = view->GetCity();
        if (city) {
            const auto& player = GameCore::Context::Globals::GetPlayer(city->GetOwner());
            const auto& map = GameCore::Map::GetInstance();
            const auto id = city->GetID();
            const GameCore::Player::CityID key(player.GetID(), id);
            const auto& plots = map.GetCityPlots();
            eastl::vector<int> purchased;
            plots.GetPurchasedPlots(key, purchased);
            for (auto plotIndex = purchased.begin(), end = purchased.end(); plotIndex != end; ++plotIndex) {
                const int index = *plotIndex;
                const auto* plot = map.GetPlot(index);
                if (plot && m_FeatureType == plot->GetFeatureType())
                    return RequirementState::Met;
            }
        }
    }
    return RequirementState::NotMet;
}

} // namespace GameEffects::Requirements
