#include "GameCore/ResourceTypes.hpp"
#include "GameCore/Functions.hpp"
#include "GameCore/WorldBuilder/Map/BaseCommand.hpp"
#include "GameCore/WorldBuilder/Map/Functions.hpp"
#include "GameCore/Map/Plot/Instance.inl"
#include "GameCore/Map/Functions.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Resource/Builder.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/WorldBuilder/Map/CommandSetResource.hpp"
#include "au/GameCore/WorldBuilder/Map/CommandSetResource.cpp.h"

namespace GameCore::WorldBuilder::Map {

// Linux XP2 RVA 0x2d5f2d0
const char * CommandSetResource::GetName() const {
    return "Change Resource";
}



} // namespace GameCore::WorldBuilder::Map

namespace GameCore::WorldBuilder::Map {

} // namespace GameCore::WorldBuilder::Map

namespace GameCore::WorldBuilder::Map {

} // namespace GameCore::WorldBuilder::Map

namespace GameCore::WorldBuilder::Map {

// Linux XP2 RVA 0x2d5f2e0
bool CommandSetResource::CanRedo() const {
    return IsValidPlot();
}

// Linux XP2 RVA 0x2d5f300
bool CommandSetResource::CanUndo() const {
    return IsValidPlot();
}

// Linux XP2 RVA 0x2d5f310
bool CommandSetResource::Undo() {
    auto* plot = GetPlot();
    if (plot) {
        const auto resourceType = plot->GetResourceType();
        const auto resourceCount = plot->GetResourceCount();
        auto& resourceBuilder = GameCore::Map::EditInstance().GetResourceBuilder();
        resourceBuilder.SetResourceType(plot, m_eResourceType, m_iAmount);
        m_eResourceType = resourceType;
        m_iAmount = resourceCount;
        return true;
    }
    return false;
}

} // namespace GameCore::WorldBuilder::Map

namespace GameCore::WorldBuilder::Map {

// Linux XP2 RVA 0x2d5f290
CommandSetResource::CommandSetResource(GameCore::ResourceTypes eResourceType, int iAmount, GameCore::Map::Plot::Instance * pkPlot) : GameCore::WorldBuilder::Map::BaseCommand(static_cast<GameCore::WorldBuilder::Map::BaseCommand::Type>(3), pkPlot) {
    m_eResourceType = eResourceType;
    m_iAmount = iAmount;
}

} // namespace GameCore::WorldBuilder::Map
