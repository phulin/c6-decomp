#include "Civ6/Src/GameCore/Shared/ToString_Helpers.h"

#include "Civ6/Src/GameCore/XP2/Common/MapGen/Landmass_Builder.h"

#include "Civ6/Src/GameCore/XP2/Common/MapGen/Area_Builder.h"

#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"

#include "Civ6/Src/GameCore/Core/Common/MapGen/Landmass_Container.h"

#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Landmass.h"

#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"

#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Instance.h"

#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Node.h"

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

#include "CivTech/Libs/Types/Types_FastDelegate.h"

#include "Civ6/Src/GameCore/Shared/GameAttribute.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/MapChanges.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"

#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"

#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"

#include "Civ6/Src/GameCore/Shared/Reflection_BaseInstance.h"

#include "CivTech/Libs/Localization/include/Localization.h"

#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.h"

#include "CivTech/Libs/AutoVariable/FAutoVariable.h"

#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"

#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.h"

#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.inl"

#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"

#include "Civ6/Src/GameCore/Core/Common/Pathfinder_NodeVector.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"

#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"

#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.h"

#include "CivTech/Libs/Types/Types_BaseMath.h"

#include "CivTech/Libs/AutoVariable/FAutoArchive.h"

#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"

#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Types/Types_Array.h"

#include "CivTech/Libs/Types/Types_BlockAllocator.h"

#include "CivTech/Libs/Types/Types_Vector.h"

#include "CivTech/Libs/Types/Types_Pair.h"

#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_MapComponentIDVector.h"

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
