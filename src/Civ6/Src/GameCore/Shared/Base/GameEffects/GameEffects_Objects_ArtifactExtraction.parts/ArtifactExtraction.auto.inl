#pragma once
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Objects_ArtifactExtraction.h"
#include "Reconstruction/inc/GameEffects/Logging/Functions.hpp"
#include "CivTech/Libs/Types/Types_GUID.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/TPlotCoord2.inl"
#include "CivTech/Libs/Types/Types_GUID.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Yields.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
namespace GameEffects::Objects {
inline ArtifactExtraction::ArtifactExtraction(GameCore::PlotCoord plotId, int turn) {
    m_PlotID = plotId;
    m_Turn = turn;
    m_RandNumbers[0] = GameCore::Context::Globals::GetGame()->GetRandNum(
        100, "Random value for UnitDeath Object");
}
}
namespace GameEffects::Objects {
}
