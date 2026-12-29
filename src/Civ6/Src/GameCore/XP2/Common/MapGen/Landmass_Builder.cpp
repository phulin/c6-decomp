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
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.parts/CoreComponentContainer.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstanceIsPlot.inl"
#include "Reconstruction/src/GameCore/Map/PlotIndex.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstancePlotXY.inl"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Landmass_Container.parts/Container.inl"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Landmass.parts/Instance.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/ContinentAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/GeographyAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/FeatureAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/LandmassAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/RiverAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/ImprovementOwner.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/TerrainAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/UnitCount.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/RouteType.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.parts/UnitContainer.inl"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Instance.parts/ScratchPointers.inl"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Instance.parts/Coordinates.inl"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_NodeVector.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAssignment.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAccess.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDEquality.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDFromPointer.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDNotEqual.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "Reconstruction/src/GameCore/PlotCoordDefault.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordOperations.inl"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.parts/StaticHeapAllocator.inl"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.parts/RecycledIDContainer.inl"
#include "CivTech/Libs/Types/Types_BaseMath.inl"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/FastDelegate1.inl"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/FastDelegate4.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchivePriority.inl"
#include "Reconstruction/src/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableDestructor.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableConstructor.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Reconstruction/src/String/TempT.inl"
#include "CivTech/Libs/Types/Types_Array.parts/ArrayWrapper.inl"
#include "CivTech/Libs/Types/Types_BlockAllocator.parts/BlockAllocator.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/DefaultInline.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorLifetime.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorAt.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorCapacity.inl"
#include "CivTech/Libs/Types/Types_Pair.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.inl"
#include "Reconstruction/auto/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchiveHeader.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Area_Builder.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_MapComponentIDVector.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstance.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Landmass.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Node.parts/PackedCoord.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Node.parts/WorkingNode.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Node.parts/WorkingNodeCacheData.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.auto.inl"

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

// Linux XP2 RVA 0x2cee7b0
void Landmass::Builder::Initialize() {}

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

} // namespace GameCore::Map
