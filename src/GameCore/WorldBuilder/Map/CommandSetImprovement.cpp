#include "GameCore/ImprovementTypes.hpp"
#include "GameCore/PlayerTypes.hpp"
#include "GameCore/WorldBuilder/Map/BaseCommand.hpp"
#include "GameCore/WorldBuilder/Map/Functions.hpp"
#include "GameCore/Map/Plot/ImprovementOwner.inl"
#include "GameCore/Map/Plot/Instance.inl"
#include "GameCore/Map/Functions.hpp"
#include "GameCore/DirectionTypes.hpp"
#include "GameCore/Functions.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Improvement/Builder.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/WorldBuilder/Map/CommandSetImprovement.hpp"
#include "au/GameCore/WorldBuilder/Map/CommandSetImprovement.cpp.h"

namespace GameCore::WorldBuilder::Map {

// Linux XP2 RVA 0x2d5f1e0
const char * CommandSetImprovement::GetName() const {
    return "Change Improvement";
}



} // namespace GameCore::WorldBuilder::Map

namespace GameCore::WorldBuilder::Map {

} // namespace GameCore::WorldBuilder::Map

namespace GameCore::WorldBuilder::Map {

} // namespace GameCore::WorldBuilder::Map

namespace GameCore::WorldBuilder::Map {

// Linux XP2 RVA 0x2d5f1f0
bool CommandSetImprovement::CanRedo() const {
    return IsValidPlot();
}

// Linux XP2 RVA 0x2d5f210
bool CommandSetImprovement::CanUndo() const {
    return IsValidPlot();
}

// Linux XP2 RVA 0x2d5f220
bool CommandSetImprovement::Undo() {
    auto* plot = GetPlot();
    if (plot) {
        const auto improvementType = plot->GetImprovementType();
        const auto improvementOwner = plot->GetImprovementOwner();
        auto& improvementBuilder = GameCore::Map::EditInstance().GetImprovementBuilder();
        improvementBuilder.SetImprovementType(plot, m_eImprovementType, m_eOwner, static_cast<GameCore::DirectionTypes>(-1), false);
        m_eImprovementType = improvementType;
        m_eOwner = improvementOwner;
        return true;
    }
    return false;
}

} // namespace GameCore::WorldBuilder::Map

namespace GameCore::WorldBuilder::Map {

// Linux XP2 RVA 0x2d5f1a0
CommandSetImprovement::CommandSetImprovement(GameCore::ImprovementTypes eImprovementType, GameCore::PlayerTypes eOwner, GameCore::Map::Plot::Instance * pkPlot) : GameCore::WorldBuilder::Map::BaseCommand(static_cast<GameCore::WorldBuilder::Map::BaseCommand::Type>(1), pkPlot) {
    m_eImprovementType = eImprovementType;
    m_eOwner = eOwner;
}

} // namespace GameCore::WorldBuilder::Map
