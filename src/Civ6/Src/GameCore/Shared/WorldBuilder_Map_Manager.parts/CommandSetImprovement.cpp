#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Map_Manager.h"
#include "Reconstruction/inc/GameCore/WorldBuilder/Map/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/ImprovementOwner.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.inl"
#include "Reconstruction/inc/GameCore/Map/Functions.hpp"
#include "Reconstruction/inc/GameCore/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Builder.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "au/GameCore/WorldBuilder/Map/CommandSetImprovement.cpp.h"

namespace GameCore::WorldBuilder::Map {

// Linux XP2 RVA 0x2d5f1e0
const char * CommandSetImprovement::GetName() const {
    return "Change Improvement";
}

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
