#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_AdjustUnitIgnoreTerrainCost.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.parts/Feature.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Terrain.parts/Terrain.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Yields.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Route_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Trade.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_TeleportTo.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_RockBand.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "au/GameEffects/Effects/AdjustUnitIgnoreTerrainCost.cpp.h"

#include <algorithm>

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2358c00
const char * AdjustUnitIgnoreTerrainCost::GetTypeName() { return "EFFECT_ADJUST_UNIT_IGNORE_TERRAIN_COST"; }

// Linux XP2 RVA 0x2358c10
void AdjustUnitIgnoreTerrainCost::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2358c20
bool AdjustUnitIgnoreTerrainCost::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Ignore = args.GetBooleanValue("Ignore", false);
    auto type = args.GetStringValue("Type", "");
    m_IsTerrain = m_IsFeature = false;
    if (type == "ALL") m_Type = -1;
    else if (type == "FOREST") m_Type = -2;
    else if (type == "HILLS") m_Type = -3;
    else {
        const auto& terrains = GameCore::Definitions::GetTerrainDefinitions();
        const auto terrain = std::find_if(terrains.begin(), terrains.end(),
            // Linux XP2 RVA 0x23fcac0
            [&type](const GameCore::Definition::Terrain* const& row) {
                return type == row->GetTerrainType();
            });
        if (terrain != terrains.end()) {
            m_Type = (*terrain)->GetCollectionIndex();
            m_IsTerrain = true;
            return true;
        }

        const auto& features = GameCore::Definitions::GetFeatureDefinitions();
        const auto feature = std::find_if(features.begin(), features.end(),
            // Linux XP2 RVA 0x23fcb30
            [&type](const GameCore::Definition::Feature* const& row) {
                return type == row->GetFeatureType();
            });
        if (feature != features.end()) {
            m_Type = (*feature)->GetCollectionIndex();
            m_IsFeature = true;
        }
        // Unmatched names leave the previous index in place, including sentinels.
    }
    return true;
}

// Linux XP2 RVA 0x2358f10
bool AdjustUnitIgnoreTerrainCost::Apply(GameEffects::UnitReference object) {
    if (m_Type >= 0) {
        if (m_IsTerrain) {
            object->SetIgnoreTerrain(GameCore::TerrainTypes(m_Type), m_Ignore);
            return true;
        }
        if (m_IsFeature) {
            object->SetIgnoreFeature(GameCore::FeatureTypes(m_Type), m_Ignore);
            return true;
        }
        return false;
    }

    if (m_Type == -1) {
        const auto& terrains = GameCore::Definitions::GetTerrainDefinitions();
        for (auto terrain = terrains.begin(); terrain != terrains.end(); ++terrain) {
            object->SetIgnoreTerrain(GameCore::TerrainTypes((*terrain)->GetCollectionIndex()), m_Ignore);
        }
        const auto& features = GameCore::Definitions::GetFeatureDefinitions();
        for (auto feature = features.begin(); feature != features.end(); ++feature) {
            object->SetIgnoreFeature(GameCore::FeatureTypes((*feature)->GetCollectionIndex()), m_Ignore);
        }
    } else if (m_Type == -2) {
        const auto& features = GameCore::Definitions::GetFeatureDefinitions();
        for (auto feature = features.begin(); feature != features.end(); ++feature) {
            if ((*feature)->IsForest()) {
                object->SetIgnoreFeature(GameCore::FeatureTypes((*feature)->GetCollectionIndex()), m_Ignore);
            }
        }
    } else if (m_Type == -3) {
        const auto& terrains = GameCore::Definitions::GetTerrainDefinitions();
        for (auto terrain = terrains.begin(); terrain != terrains.end(); ++terrain) {
            if ((*terrain)->IsHills()) {
                object->SetIgnoreTerrain(GameCore::TerrainTypes((*terrain)->GetCollectionIndex()), m_Ignore);
            }
        }
    }
    return true;
}

// Linux XP2 RVA 0x23590d0
bool AdjustUnitIgnoreTerrainCost::Remove(GameEffects::UnitReference object) {
    if (m_Type >= 0) {
        if (m_IsTerrain) {
            object->SetIgnoreTerrain(GameCore::TerrainTypes(m_Type), !m_Ignore);
            return true;
        }
        if (m_IsFeature) {
            object->SetIgnoreFeature(GameCore::FeatureTypes(m_Type), !m_Ignore);
            return true;
        }
        return false;
    }

    if (m_Type == -1) {
        const auto& terrains = GameCore::Definitions::GetTerrainDefinitions();
        for (auto terrain = terrains.begin(); terrain != terrains.end(); ++terrain) {
            object->SetIgnoreTerrain(GameCore::TerrainTypes((*terrain)->GetCollectionIndex()), !m_Ignore);
        }
    } else if (m_Type == -2) {
        const auto& features = GameCore::Definitions::GetFeatureDefinitions();
        for (auto feature = features.begin(); feature != features.end(); ++feature) {
            if ((*feature)->IsForest()) {
                object->SetIgnoreFeature(GameCore::FeatureTypes((*feature)->GetCollectionIndex()), !m_Ignore);
            }
        }
    } else if (m_Type == -3) {
        const auto& terrains = GameCore::Definitions::GetTerrainDefinitions();
        for (auto terrain = terrains.begin(); terrain != terrains.end(); ++terrain) {
            if ((*terrain)->IsHills()) {
                object->SetIgnoreTerrain(GameCore::TerrainTypes((*terrain)->GetCollectionIndex()), !m_Ignore);
            }
        }
    }
    return true;
}

} // namespace GameEffects::Effects

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitIgnoreTerrainCost>> autoregAdjustUnitIgnoreTerrainCost;
}
