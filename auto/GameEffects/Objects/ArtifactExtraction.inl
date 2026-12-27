#pragma once
#include "GameEffects/Objects/ArtifactExtraction.hpp"
#include "GameEffects/Logging/Functions.hpp"
#include "Types/Functions.hpp"
#include "GameCore/TPlotCoord2.inl"
#include "Types/guid_t.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/IModifierObjectInterface.hpp"
namespace GameEffects::Objects {
inline ArtifactExtraction::ArtifactExtraction(GameCore::PlotCoord plotId, int turn) {
    m_PlotID = plotId;
    m_Turn = turn;
    m_RandNumbers[0] = GameCore::Context::Globals::GetGame()->GetRandNum(
        100, "Random value for UnitDeath Object");
}
}
namespace GameEffects::Objects {
inline ArtifactExtraction::~ArtifactExtraction() = default;
}
