#pragma once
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
namespace GameCore::Map {
inline void Landmass::Builder::Initialize() {}
}
namespace GameCore::Map {
inline void Landmass::Builder::Calculate() {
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
}
