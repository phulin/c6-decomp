#include "GameEffects/Requirements/CityHasXTerrainType.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/Terrain.hpp"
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
#include "au/GameEffects/Requirements/CityHasXTerrainType.cpp.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23b3070
const char * CityHasXTerrainType::GetTypeName() { return "REQUIREMENT_CITY_HAS_X_TERRAIN_TYPE"; }

// Linux XP2 RVA 0x23b3080
void CityHasXTerrainType::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23b3090
bool CityHasXTerrainType::OnInitialize(const GameEffects::RequirementParameters & parameters) {
    const GameEffects::ArgumentProcessor args(parameters);
    m_Amount = args.GetNumericValue("Amount", FixedPointT<8>(0)).AsInt();
    m_bHills = args.GetBooleanValue("Hills", false);
    m_eTerrainType = static_cast<GameCore::TerrainTypes>(args.GetDefinitionIndex(
        "TerrainType", GameCore::Definitions::GetTerrainDefinitions(), UINT32_MAX));

    auto & signals = parameters.GameEffects.GetSignals();
    m_OnCityConqueredHandle = signals.OnCityConquered.Subscribe(
        // Linux XP2 RVA 0x24107a0
        [this](GameCore::PlayerTypes ePlayer, const GameCore::City::Instance * city) {
            OnConstCityInstancePlayerTypes(city, ePlayer);
        });
    m_OnPlotAnnexedHandle = signals.OnPlotAnnexed.Subscribe(
        // Linux XP2 RVA 0x24108b0
        [this](GameCore::PlayerTypes ePlayer, GameCore::City::Instance * city,
               GameCore::Map::Plot::Instance *, GameCore::Player::CityID) {
            OnConstCityInstancePlayerTypes(city, ePlayer);
        });
    return true;
}

// Linux XP2 RVA 0x23b3360
GameEffects::RequirementState CityHasXTerrainType::Test() {
    const auto * view = GetSubject()->QueryInterface<GameEffects::ICityInterface>();
    if (view) {
        const auto * city = view->GetCity();
        if (city) {
            int count = 1;
            const auto * map = GameCore::Context::Globals::GetMap();
            const auto * cityPlot = map->GetPlot(city->GetLocation());
            const auto terrain = m_eTerrainType;
            const bool hills = m_bHills != 0;
            map->IterateNeighbors(cityPlot, 3,
                // Linux XP2 RVA 0x2410990
                [&count, terrain, hills, &city](const GameCore::Map::Plot::Instance * plot) {
                    if (!plot) return;
                    if (plot->GetOwner() != city->GetOwner()) return;
                    if (plot->GetTerrainType() == terrain) ++count;
                    if (!hills) return;
                    switch (terrain) {
                    case GameCore::TerrainTypes::TERRAIN_SNOW:
                        if (plot->GetTerrainType() == GameCore::TerrainTypes::TERRAIN_SNOW_HILLS) ++count;
                        break;
                    case GameCore::TerrainTypes::TERRAIN_GRASS:
                        if (plot->GetTerrainType() == GameCore::TerrainTypes::TERRAIN_GRASS_HILLS) ++count;
                        break;
                    case GameCore::TerrainTypes::TERRAIN_PLAINS:
                        if (plot->GetTerrainType() == GameCore::TerrainTypes::TERRAIN_PLAINS_HILLS) ++count;
                        break;
                    case GameCore::TerrainTypes::TERRAIN_DESERT:
                        if (plot->GetTerrainType() == GameCore::TerrainTypes::TERRAIN_DESERT_HILLS) ++count;
                        break;
                    case GameCore::TerrainTypes::TERRAIN_TUNDRA:
                        if (plot->GetTerrainType() == GameCore::TerrainTypes::TERRAIN_TUNDRA_HILLS) ++count;
                        break;
                    default:
                        break;
                    }
                });
            if (count >= m_Amount) return RequirementState::Met;
        }
    }
    return RequirementState::NotMet;
}

// Linux XP2 RVA 0x23b34a0
void CityHasXTerrainType::OnConstCityInstancePlayerTypes(
    const GameCore::City::Instance * city, GameCore::PlayerTypes ePlayer) {
    if (!city) return;
    const auto * view = GetSubject()->QueryInterface<GameEffects::ICityInterface>();
    const auto * subject = view ? view->GetCity() : nullptr;
    if (subject && subject->GetOwner() == ePlayer) Invalidate();
}

// Linux XP2 RVA 0x23b32c0
// Linux XP2 RVA 0x23b3340
CityHasXTerrainType::~CityHasXTerrainType() {
    m_OnCityConqueredHandle.Unsubscribe();
    m_OnPlotAnnexedHandle.Unsubscribe();
}

} // namespace GameEffects::Requirements

#include "GameEffects/IRequirementFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/RequirementFactory.inl"
#include "GameEffects/Requirements/CityHasXTerrainType.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::CityHasXTerrainType>> autoregCityHasXTerrainType;
}
