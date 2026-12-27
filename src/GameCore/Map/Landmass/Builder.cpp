#include "GameCore/Map/Landmass/Builder.hpp"

#include "GameCore/Map/Area/Builder.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Landmass/Container.hpp"
#include "GameCore/Map/Landmass/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Pathfinder/Instance.hpp"
#include "GameCore/Pathfinder/WorkingNode.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/PlotCoordXY.inl"
#include "fastdelegate/MakeDelegate.inl"
#include "au/GameCore/Map/Landmass/Builder.cpp.h"

namespace GameCore::Map {

// Linux XP2 RVA 0x2cee7a0
Landmass::Builder::Builder(GameCore::Map::Instance * pkParent) : m_pkBuildLandmass(nullptr), m_pkParent(pkParent) {}

// Linux XP2 RVA 0x2cee7b0
void Landmass::Builder::Initialize() {}

// Linux XP2 RVA 0x2cee7c0
void Landmass::Builder::Recalculate() {
    const int plotCount = m_pkParent->GetPlotCount();
    for (int i = 0; i < plotCount; ++i) {
        m_pkParent->EditPlotUnchecked(i)->m_pkLandmass = nullptr;
    }
    m_pkParent->EditLandmasses().Clear();
    Calculate();
}

// Linux XP2 RVA 0x2cee820
void Landmass::Builder::Calculate() {
    GameCore::Map::Area::Builder & areaBuilder = m_pkParent->GetAreaBuilder();
    GameCore::Pathfinder::Instance * finder = areaBuilder.GetPathfinder();
    finder->SetValidDelegate(fastdelegate::MakeDelegate(this, &Landmass::Builder::LandmassValid));
    finder->SetNotifyListDelegate(fastdelegate::MakeDelegate(this, &Landmass::Builder::JoinLandmass));

    const int plotCount = m_pkParent->GetPlotCount();
    for (int i = 0; i < plotCount; ++i) {
        const GameCore::Map::Plot::Instance * plot = m_pkParent->GetPlotUnchecked(i);
        if (plot->GetLandmass() != nullptr) {
            continue;
        }

        GameCore::Map::Landmass::Instance * landmass = m_pkParent->EditLandmasses().Add();
        landmass->Initialize(landmass->GetID(), plot->IsWater());
        m_pkParent->EditPlotUnchecked(i)->m_pkLandmass = landmass;
        landmass->ChangePlotCount(1);
        const GameCore::PlotCoord location = plot->GetLocation();
        landmass->ChangeCentroid(location);
        m_pkBuildLandmass = landmass;
        finder->GeneratePath(plot->GetX(), plot->GetY(), -1, -1, 0, false);
    }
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
