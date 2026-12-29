#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Requirements_CityHasXTerrainType.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Terrain.h"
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

    auto& signals = parameters.GameEffects.GetSignals();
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

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_SimpleRequirementFactory.parts/RequirementFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::CityHasXTerrainType>> autoregCityHasXTerrainType;
}
