#pragma once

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
