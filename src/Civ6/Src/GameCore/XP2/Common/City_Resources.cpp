#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Resources.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Terrain.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/GameCore_IndexTypes_Serializer.parts/Functions.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.parts/FieldStreams.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "au/Serialization/GameCore/City/Resources.cpp.h"

namespace Serialization {

static const int CurrentVersion_City_Resources = 10;

// Linux XP2 RVA 0x28c6190
OStream& operator<<(OStream& stream, const GameCore::City::Resources& value) {
    stream << CurrentVersion_City_Resources;
    stream << value.GetCity().GetComponentID();
    stream << value.m_HarvestBonusModifier;
    stream << value.m_aResourceYieldByCount;
    stream << value.m_aYieldByNumberOfResources;
    stream << value.m_iExtraAccumulationModifier;
    stream << value.m_iExtraAccumulationForStrategicDiversityModifier;
    stream << value.m_iExtraAmenityModifier;
    WriteIndexHashArray(stream, value.m_aiExtraAccumulationTerrainModifier.data(),
                        GameCore::Definitions::GetTerrainDefinitions());
    WriteIndexHashArray(stream, value.m_aiExtraAccumulationSpecificResourceModifier.data(),
                        GameCore::Definitions::GetResourceDefinitions());
    return stream;
}

// Linux XP2 RVA 0x28c6270
IStream& operator>>(IStream& stream, GameCore::City::Resources& value) {
    int version;
    stream >> version;

    GameCore::Player::ComponentID cityID;
    stream >> cityID;
    value.Initialize(GameCore::City::CManager::EditCity(cityID));

    if (version <= 2) {
        if (version == 2) {
            Types::Vector<Types::Vector<int, Types::LinearAlloc::Default<1, 0> >,
                          Types::LinearAlloc::Default<1, 0> > v;
            int numResources = static_cast<int>(
                GameCore::Definitions::GetResourceDefinitions().GetCount());
            v.resize(numResources);
            for (auto& vOwnership : v) {
                int zero = 0;
                vOwnership.resize(3, zero);
            }
            ReadIndexHashArray(stream, v.data(),
                               GameCore::Definitions::GetResourceDefinitions());
        } else {
            Types::Vector<int, Types::LinearAlloc::Default<1, 0> > v;
            int numResources =
                GameCore::Definitions::GetResourceDefinitions().GetCount();
            int zero = 0;
            v.resize(numResources, zero);
            ReadIndexHashArray(stream, v.data(),
                               GameCore::Definitions::GetResourceDefinitions());
        }
    }

    ReadVersioned(stream, value.m_HarvestBonusModifier, version, 4, 0);
    if (version >= 9) {
        GameCore::IndexSerializer::YieldTypes_ReadArray(stream, value.m_aResourceYieldByCount, false);
        if (version >= 10) {
            GameCore::IndexSerializer::YieldTypes_ReadArray(
                stream, value.m_aYieldByNumberOfResources, false);
        } else {
            value.m_aYieldByNumberOfResources.Reset(0);
        }
    } else {
        value.m_aResourceYieldByCount.Reset(0);
    }

    ReadVersioned(stream, value.m_iExtraAccumulationModifier, version, 5, 0);
    ReadVersioned(stream, value.m_iExtraAccumulationForStrategicDiversityModifier,
                  version, 7, 0);
    ReadVersioned(stream, value.m_iExtraAmenityModifier, version, 5, 0);

    value.m_aiExtraAccumulationTerrainModifier.resize(
        GameCore::Definitions::GetTerrainDefinitions().GetCount(), 0);
    ReadIndexHashArrayVersioned(stream, value.m_aiExtraAccumulationTerrainModifier.data(),
                                GameCore::Definitions::GetTerrainDefinitions(), version, 6, 0);
    value.m_aiExtraAccumulationSpecificResourceModifier.resize(
        GameCore::Definitions::GetResourceDefinitions().GetCount(), 0);
    ReadIndexHashArrayVersioned(stream, value.m_aiExtraAccumulationSpecificResourceModifier.data(),
                                GameCore::Definitions::GetResourceDefinitions(), version, 8, 0);
    return stream;
}

} // namespace Serialization

#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/IndexList.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.parts/ParentPtr.inl"

#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.h"
#include "Reconstruction/inc/GameCore/AI/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"
#include "Civ6/Src/GameCore/Core/Common/City_Utility.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Converter.h"
#include "Reconstruction/inc/GameCore/Definitions/GetResourceDefinitions.hpp"
#include "Reconstruction/inc/GameCore/Definitions/GetTerrainDefinitions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Formation_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_NameManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.h"
#include "Civ6/Src/GameCore/Core/Common/Map_CityPlots.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Yields.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Terrain_Builder.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Trade.h"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Appeal.h"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Placement.h"
#include "Civ6/Src/GameCore/Shared/Base/Unit_Manager.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_FoundCity.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_HarvestResource.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Manager.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_TeleportTo.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Validation.h"
#include "au/GameCore/City/Resources.cpp.h"

namespace GameCore::City {

// Linux XP2 RVA 0x28c66b0
Resources::Resources() : m_pCity(nullptr) {}

// Linux XP2 RVA 0x28c65d0
void Resources::Initialize(GameCore::City::Instance * city) {
    m_pCity = city;
    m_HarvestBonusModifier = 0;
    m_aResourceYieldByCount.Reset(0);
    m_aYieldByNumberOfResources.Reset(0);
    m_iExtraAccumulationModifier = 0;
    m_iExtraAccumulationForStrategicDiversityModifier = 0;
    m_iExtraAmenityModifier = 0;

    const int terrainCount = GameCore::Definitions::GetTerrainDefinitions().GetCount();
    m_aiExtraAccumulationTerrainModifier.clear();
    {
        int zero = 0;
        m_aiExtraAccumulationTerrainModifier.resize(terrainCount, zero);
    }

    const int resourceCount = GameCore::Definitions::GetResourceDefinitions().GetCount();
    m_aiExtraAccumulationSpecificResourceModifier.clear();
    {
        int zero = 0;
        m_aiExtraAccumulationSpecificResourceModifier.resize(resourceCount, zero);
    }
}

// Linux XP2 RVA 0x28c6780
int Resources::CountLocalResources(GameCore::ResourceClassTypes eResourceClass) const {
    const auto & city = GetCity();
    const auto & player = GameCore::Context::Globals::GetPlayer(city.GetOwner());
    int count = 0;
    for (int i = 0, n_end = GameCore::City::CityHexspace::GetNumPlots(); i < n_end; ++i) {
        const auto * plot = GameCore::City::CityHexspace::GetPlotFromCityIndex(m_pCity.get(), i);
        if (plot == nullptr) continue;

        const auto * workingCity = GameCore::Context::Globals::GetMap()->GetCityPlots().GetWorkingCity(plot->GetLocation());
        if (workingCity == nullptr) continue;
        if (workingCity->GetID() != GetCity().GetID()) continue;

        const auto visibleResource = player.GetResources().GetVisibleResource(plot->GetResourceType());
        if (visibleResource == GameCore::ResourceTypes::NO_RESOURCE) continue;

        switch (eResourceClass) {
        case GameCore::ResourceClassTypes::RESOURCECLASS_BONUS:
            count += GameCore::Definition::Utility::IsResourceBonus(visibleResource);
            break;
        case GameCore::ResourceClassTypes::RESOURCECLASS_LUXURY:
            count += GameCore::Definition::Utility::IsResourceLuxury(visibleResource);
            break;
        case GameCore::ResourceClassTypes::RESOURCECLASS_STRATEGIC:
            count += GameCore::Definition::Utility::IsResourceStrategic(visibleResource);
            break;
        case GameCore::ResourceClassTypes::RESOURCECLASS_ARTIFACT:
            count += GameCore::Definition::Utility::IsResourceArtifact(visibleResource);
            break;
        }
    }
    return count;
}

// Linux XP2 RVA 0x28c68f0
int Resources::CountLocalResourceTypes(GameCore::ResourceTypes eResourceType, bool bImproved) const {
    const auto & city = GetCity();
    const auto & player = GameCore::Context::Globals::GetPlayer(city.GetOwner());
    int count = 0;
    const int numPlots = GameCore::City::CityHexspace::GetNumPlots();
    for (int i = 0; i < numPlots; ++i) {
        const auto * plot = GameCore::City::CityHexspace::GetPlotFromCityIndex(m_pCity.get(), i);
        if (plot == nullptr) continue;

        const auto * workingCity = GameCore::Context::Globals::GetMap()->GetCityPlots().GetWorkingCity(plot->GetLocation());
        if (workingCity == nullptr) continue;
        if (workingCity->GetID() != GetCity().GetID()) continue;

        const auto visibleResource = player.GetResources().GetVisibleResource(plot->GetResourceType());
        if (visibleResource == GameCore::ResourceTypes::NO_RESOURCE) continue;
        if (visibleResource != eResourceType) continue;
        if (bImproved) {
            if (plot->GetImprovementType() == GameCore::ImprovementTypes::NO_IMPROVEMENT) continue;
            count += !plot->IsImprovementPillaged();
            continue;
        }
        ++count;
    }
    return count;
}

// Linux XP2 RVA 0x28c6a40
void Resources::GetLocalResourceTypes(::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> > & resourceCounts, bool improved) const {
    if (resourceCounts.size() != GameCore::Definitions::GetResourceDefinitions().GetCount()) return;

    resourceCounts.assign(GameCore::Definitions::GetResourceDefinitions().GetCount(), 0);
    const auto & player = GameCore::Context::Globals::GetPlayer(GetCity().GetOwner());
    const int numPlots = GameCore::City::CityHexspace::GetNumPlots();
    for (int i = 0; i < numPlots; ++i) {
        const auto * plot = GameCore::City::CityHexspace::GetPlotFromCityIndex(m_pCity.get(), i);
        if (plot == nullptr) continue;

        const auto * workingCity = GameCore::Context::Globals::GetMap()->GetCityPlots().GetWorkingCity(plot->GetLocation());
        if (workingCity == nullptr || workingCity->GetID() != GetCity().GetID()) continue;

        const auto visibleResource = player.GetResources().GetVisibleResource(plot->GetResourceType());
        if (visibleResource == GameCore::ResourceTypes::NO_RESOURCE) continue;
        if (improved) {
            if (plot->GetImprovementType() != GameCore::ImprovementTypes::NO_IMPROVEMENT && !plot->IsImprovementPillaged())
                ++resourceCounts[static_cast<std::uint64_t>(visibleResource)];
        } else {
            ++resourceCounts[static_cast<std::uint64_t>(visibleResource)];
        }
    }
}

// Linux XP2 RVA 0x28c6bc0
int Resources::GetCalculatedResourceYieldByCount(GameCore::YieldTypes eYield) const {
    int total = 0;
    if (eYield == GameCore::YieldTypes::NO_YIELD || GetResourceYieldByCount(eYield) <= 0) return total;

    const int yield = GetResourceYieldByCount(eYield);
    for (auto it = GameCore::Definitions::GetResourceDefinitions().begin(); it != GameCore::Definitions::GetResourceDefinitions().end(); ++it) {
        const int count = CountLocalResourceTypes(
            static_cast<GameCore::ResourceTypes>((*it)->GetCollectionIndex()), true);
        if (count > 0) total += count * yield * count;
    }
    return total;
}

} // namespace GameCore::City

// Linux XP2 RVA 0x28c6d50
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::City::Resources & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}

namespace GameCore::City {
Resources::~Resources() = default;
}
