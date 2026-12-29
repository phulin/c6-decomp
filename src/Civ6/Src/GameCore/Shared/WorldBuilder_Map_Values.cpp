#include "Civ6/Src/GameCore/Shared/WorldBuilder_Map_Values.parts/PlotFeatureHandler.inl"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Value_Manager.parts/ValueEntry.inl"
#include "Reconstruction/inc/GameCore/Map/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Feature_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "au/GameCore/WorldBuilder/Map/PlotFeatureHandler.cpp.h"

namespace GameCore::WorldBuilder::Map {

// Linux XP2 RVA 0x2d67170
bool PlotFeatureHandler::Validate(const GameCore::Player::ComponentID&, uint) { return true; }

// Linux XP2 RVA 0x2d67180
bool PlotFeatureHandler::SetOriginal(const GameCore::Player::ComponentID& kID, ValueEntry& kEntry) {
    const auto* plot = GameCore::Map::GetInstance().GetPlot(kID.GetID());
    if (plot) {
        const auto& properties = plot->GetFeature().GetProperties();
        const uint key = properties.GetManager()->CreateKey(kEntry.GetName());
        if (const Data::TypedVariant* value = properties.FindVariant(key)) kEntry.SetValue(Data::TypedVariant(*value));
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x2d67250
bool PlotFeatureHandler::SetTarget(const GameCore::Player::ComponentID& kID, const ValueEntry& kEntry) {
    auto* plot = GameCore::Map::EditInstance().EditPlot(kID.GetID());
    if (plot) {
        auto& properties = plot->EditFeature().EditProperties();
        const uint key = properties.GetManager()->RegisterKey(kEntry.GetName());
        properties.SetVariant(key, kEntry.GetValue());
        return true;
    }
    return false;
}

} // namespace GameCore::WorldBuilder::Map
