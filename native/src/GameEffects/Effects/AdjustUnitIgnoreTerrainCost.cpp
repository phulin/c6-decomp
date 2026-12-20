#include "GameCore/Definitions/Functions.hpp"
#include "GameEffects/Effects/AdjustUnitIgnoreTerrainCost.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Feature.hpp"
#include "GameCore/Definition/Terrain.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Map/Route/Manager.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameCore/Player/Trade.hpp"
#include "GameCore/Unit/Operations/TeleportTo.hpp"
#include "GameCore/Unit/RockBand.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2358c00
const char * AdjustUnitIgnoreTerrainCost::GetTypeName() { return "EFFECT_ADJUST_UNIT_IGNORE_TERRAIN_COST"; }

// Linux XP2 RVA 0x2358c10
void AdjustUnitIgnoreTerrainCost::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2358c20
bool AdjustUnitIgnoreTerrainCost::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Ignore = args.GetBooleanValue("Ignore", false);
    const auto type = args.GetStringValue("Type", "");
    m_IsTerrain = m_IsFeature = false;
    if (type == "ALL") m_Type = -1;
    else if (type == "FOREST") m_Type = -2;
    else if (type == "HILLS") m_Type = -3;
    else {
        for (const auto& row : GameCore::Definitions::GetTerrainDefinitions()) {
            if (type != row->GetTerrainType()) continue;
            m_Type = row->GetCollectionIndex();
            m_IsTerrain = true;
            return true;
        }
        for (const auto& row : GameCore::Definitions::GetFeatureDefinitions()) {
            if (type != row->GetFeatureType()) continue;
            m_Type = row->GetCollectionIndex();
            m_IsFeature = true;
            break;
        }
        // Unmatched names leave the previous index in place, including sentinels.
    }
    return true;
}

} // namespace GameEffects::Effects
