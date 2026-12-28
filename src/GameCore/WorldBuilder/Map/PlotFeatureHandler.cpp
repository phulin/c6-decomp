#include "GameCore/WorldBuilder/Map/PlotFeatureHandler.inl"
#include "GameCore/WorldBuilder/ValueEntry.inl"
#include "GameCore/Map/Functions.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Map/Feature/Instance.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "Data/TypedVariantMap.hpp"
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
