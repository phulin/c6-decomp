#pragma once

#include "Civ6/Src/GameCore/Core/Common/Pathfinder_TwoLayer.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/UnitPlanning_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Player.h"
#include "Civ6/Src/GameCore/XP2/Common/Formation_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Movement.h"
#include "Civ6/Src/GameCore/Shared/Base/Rules_Player_Shared.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
namespace GameCore::Pathfinder {
inline bool TwoLayer::GeneratePathTo(const GameCore::Formation::Instance* pkFormation,
                              int iXdest, int iYdest, int iInfo, bool bReuse) {
    const int iXstart = pkFormation->GetLocation().x;
    const int iYstart = pkFormation->GetLocation().y;
    return GeneratePath(pkFormation, iXstart, iYstart, iXdest, iYdest, iInfo, bReuse);
}
}
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Node.h"
namespace GameCore::Pathfinder {
inline const GameCore::Map::Plot::Instance* TwoLayer::GetPathEndTurnPlot() const {
    const WorkingNode* node = m_pBest;
    if (!node) return nullptr;
    if (node->m_pParent && node->m_iData2 != 1) {
        for (;;) {
            const WorkingNode* parent = node->m_pParent;
            if (!parent) return nullptr;
            if (parent->m_iData2 == 1) {
                return GameCore::Context::Globals::GetMap()->GetPlotUnchecked(
                    node->m_pParent->m_iX, node->m_pParent->m_iY);
            }
            node = parent;
        }
    }
    return GameCore::Context::Globals::GetMap()->GetPlotUnchecked(node->m_iX, node->m_iY);
}
}
