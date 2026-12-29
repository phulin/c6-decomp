#include "Civ6/Src/GameCore/XP2/Common/MapGen/Landmass_Builder.h"

#include "Civ6/Src/GameCore/XP2/Common/MapGen/Area_Builder.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Landmass_Container.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Landmass.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Node.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordXY.inl"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/MakeDelegate.inl"
#include "au/GameCore/Map/Landmass/Builder.cpp.h"

namespace GameCore::Map {

// Linux XP2 RVA 0x2cee7a0
Landmass::Builder::Builder(GameCore::Map::Instance * pkParent) : m_pkBuildLandmass(nullptr), m_pkParent(pkParent) {}

// Linux XP2 RVA 0x2cee7c0
void Landmass::Builder::Recalculate() {
    const int plotCount = m_pkParent->GetPlotCount();
    for (int i = 0; i < plotCount; ++i) {
        m_pkParent->EditPlotUnchecked(i)->m_pkLandmass = nullptr;
    }
    m_pkParent->EditLandmasses().Clear();
    Calculate();
}

// Linux XP2 RVA 0x2cee9b0
int Landmass::Builder::LandmassValid(GameCore::Pathfinder::WorkingNode * parent, GameCore::Pathfinder::WorkingNode * node, int, const void *, GameCore::Pathfinder::Instance *) {
    if (parent == nullptr) {
        return 1;
    }
    GameCore::Map::Instance * parentMap = m_pkParent;
    const bool parentIsWater = parentMap->GetPlotUnchecked(parent->m_iX, parent->m_iY)->IsWater();
    const bool nodeIsWater = parentMap->GetPlotUnchecked(node->m_iX, node->m_iY)->IsWater();
    return parentIsWater == nodeIsWater;
}

// Linux XP2 RVA 0x2ceea20
int Landmass::Builder::JoinLandmass(GameCore::Pathfinder::WorkingNode *, GameCore::Pathfinder::WorkingNode * node, int data, const void *, GameCore::Pathfinder::Instance *) {
    if (data == 3) {
        GameCore::Map::Plot::Instance * plot = m_pkParent->EditPlotUnchecked(node->m_iX, node->m_iY);
        if (plot->m_pkLandmass != m_pkBuildLandmass) {
            plot->m_pkLandmass = m_pkBuildLandmass;
            m_pkBuildLandmass->ChangePlotCount(1);
            GameCore::Map::Landmass::Instance * landmass = m_pkBuildLandmass;
            const GameCore::PlotCoord location(node->m_iX, node->m_iY);
            landmass->ChangeCentroid(location);
        }
    }
    return 1;
}

} // namespace GameCore::Map
