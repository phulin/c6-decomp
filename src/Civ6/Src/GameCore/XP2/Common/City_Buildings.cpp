#include "CivTech/Libs/AutoVariable/FAutoVariable.h"

#include "CivTech/Libs/Types/Types_Vector.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"

#include "Civ6/Src/GameCore/XP2/Common/GameCoreTypes_Conversion.h"

#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.h"

#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"

#include "Civ6/Src/GameCore/Shared/GameAttribute.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/SiteEvaluator.h"

#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"

#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.h"

#include "Civ6/Src/GameCore/Shared/Base/Game_EconomicManager.h"

#include "Civ6/Src/GameCore/XP2/Common/Game_History_Moment.h"

#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Node.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"

#include "CivTech/Libs/Localization/include/Localization.h"

#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeUtility.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"

#include "Civ6/Src/GameCore/Shared/Optional.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Memory.h"

#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"

#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.h"

#include "CivTech/Libs/String/Common/String_Base.h"

#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/String/Common/String_Buffer.h"

#include "CivTech/Libs/Types/Types_Array.h"

#include "CivTech/Libs/Types/Types_Pair.h"

#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"

#include "CivTech/Libs/DataVariant/Data_Variant.h"

#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"

#include "CivTech/Libs/Platform/Common/Platform_Memory.h"

#include "CivTech/Libs/Database/include/Database_Interfaces.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"

#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"

#include "CivTech/Libs/AutoVariable/ToString_CommonTypes.h"

#include "Civ6/Src/GameCore/Shared/ToString_Helpers.h"

#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.h"

#include "Civ6/Src/GameCore/Shared/Utilities_Queue.h"

#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Sparse_Plot_Vector.h"

#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Culture.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building_GreatWork.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building_XP2.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building_YieldDistrictCopy.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatPersonIndividual.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWork.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWorkObjectType.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWork_YieldChange.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit_BuildingPrereq.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Converter.h"

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

#include "Civ6/Src/GameCore/XP2/Common/MapGen/Start_Positioner.h"

#include "Civ6/Src/GameCore/XP2/Common/MapGen/MapAnalysis.h"

#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.h"

#include "Civ6/Src/GameCore/XP2/Common/Game_Culture.h"

#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"

#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.h"

#include "Civ6/Src/GameCore/XP2/Common/Game_FalloutManager.h"

#include "Civ6/Src/GameCore/XP2/Common/Rules_Cities.h"

#include "Civ6/Src/GameCore/Shared/Base/Rules_Cities_Shared.h"

#include "Civ6/Src/GameCore/XP2/Common/Rules_Appeal.h"

#include "Civ6/Src/GameCore/XP2/Common/Improvement_Builder.h"

#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.h"

#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"

#include "Civ6/Src/GameCore/Shared/Reporting_Event.h"

#include "Civ6/Src/GameCore/Core/Common/Notifications/Notification_Instance.h"

#include "Civ6/Src/GameCore/Shared/Reporting_Notification.h"

#include "Civ6/Src/GameCore/XP2/Common/Rules_Buildings.h"

#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"

#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"

#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/Game_Eras.h"

#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Instance.h"

#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"

#include "Civ6/Src/GameCore/XP2/Common/Trade_Graph.h"

#include "Civ6/Src/GameCore/Core/Common/Core_Component.h"

#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Contract.h"

#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Instance.h"

#include "Civ6/Src/GameCore/Shared/Utilities.h"

#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.h"

#include "Civ6/Src/GameCore/Core/Common/City_IInstance.h"

#include "Civ6/Src/GameCore/Shared/Base/CityOperations/City_Operations_Build.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Placement.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Power.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Resources.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era_XP2.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_GameComponentID.h"

#include "Civ6/Src/GameCore/Core/Common/Map_Utility.h"

#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.h"

#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.inl"

#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"

#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"

#include "Civ6/Src/GameCore/Shared/Signals.h"

#include "Civ6/Src/GameCore/Shared/Random.h"

#include "Civ6/Src/GameCore/Shared/SharedParameters.h"

#include "Civ6/Src/GameCore/Shared/Utilities_WeightedVector.h"

#include "CivTech/Libs/Types/Types_BaseMath.h"

#include "CivTech/Libs/AutoVariable/FAutoArchive.h"

#include "CivTech/Libs/String/Common/String_PaletteAllocator.h"

#include "CivTech/Libs/Types/Types_BlockAllocator.h"

#include "CivTech/Libs/Types/Types_HashTable.h"

#include "Civ6/Src/GameCore/Core/Common/City_CInstance.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Citizens.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Combat.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Gold.h"

#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_BaseHandler.h"

#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_Request.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_MapComponentIDVector.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_Plot_Reflection.h"

#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"

#include "Civ6/Src/GameCore/Shared/Base/Game_HeroesManager.h"

#include "Civ6/Src/GameCore/Core/Common/City_Utility.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_Definition_Properties.h"

#include "Civ6/Src/GameCore/XP2/Common/Improvement_Yields.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"

#include "Civ6/Src/GameCore/Core/Common/Rules_Manager.h"

#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_TeleportTo.h"

#include "CivTech/Libs/Platform/MultiPlatform/Platform_TBBJobManager.h"

#include "CivTech/Libs/Platform/Common/Platform_JobManager.h"

#include <EASTL/algorithm.h>

#include <algorithm>

#include <cstring>

#include <cstdint>

#include <utility>

#include <EASTL/vector.h>

namespace GameCore::Events::BuildingEvent {

 struct BuildingVisState1;

} // namespace GameCore::Events::BuildingEvent

namespace GameCore::City {

using BuildingVisStateArray = eastl::vector<GameCore::Events::BuildingEvent::BuildingVisState1, eastl::allocator>;

} // namespace GameCore::City

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_MutuallyExclusiveBuilding.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_Events.h"

#include <new>

namespace Serialization {

static const int CurrentVersion = 10;

} // namespace Serialization

namespace GameCore {

extern GreatWorkObjectTypes GREATWORKOBJECT_ARTIFACT;

extern GreatWorkObjectTypes GREATWORKOBJECT_WRITING;

extern GreatWorkObjectTypes GREATWORKOBJECT_MUSIC;

extern GreatWorkObjectTypes GREATWORKOBJECT_RELIC;

extern GreatWorkObjectTypes GREATWORKOBJECT_HERO;

extern GreatWorkObjectTypes GREATWORKOBJECT_PRODUCT;

} // namespace GameCore

namespace Serialization {

// Linux XP2 RVA 0x2862690
OStream& operator<<(OStream& stream, const GameCore::City::GreatWorkSlot& value) {
    stream << CurrentVersion;
    stream << value.m_eSlotType;
    stream << value.m_eGreatWorkIndex;
    return stream;
}

// Linux XP2 RVA 0x28626d0
IStream& operator>>(IStream& stream, GameCore::City::GreatWorkSlot& value) {
    int version;
    stream >> version;
    stream >> value.m_eSlotType;
    if (version <= 4) {
        GameCore::GreatWorkObjectTypes oldObjectType;
        stream >> oldObjectType;
    }
    if (version <= 5) {
        stream >> value.m_eGreatWorkIndex;
        value.m_eGreatWorkIndex = GameCore::GreatWorkListIndex::NO_GREAT_WORK_LIST_ITEM;
    } else {
        stream >> value.m_eGreatWorkIndex;
    }
    return stream;
}

// Linux XP2 RVA 0x2862740
OStream& operator<<(OStream& stream, const GameCore::City::YieldChangeFromFeatures& value) {
    stream << CurrentVersion;
    stream << value.m_eFeature;
    stream << value.m_eYield;
    stream << value.m_iAmount;
    return stream;
}

// Linux XP2 RVA 0x2862790
IStream& operator>>(IStream& stream, GameCore::City::YieldChangeFromFeatures& value) {
    int version;
    stream >> version;
    stream >> value.m_eFeature;
    stream >> value.m_eYield;
    stream >> value.m_iAmount;
    return stream;
}

// Linux XP2 RVA 0x28627e0
OStream& operator<<(OStream& stream, const GameCore::City::BuildingName& value) {
    stream << CurrentVersion;
    stream << value.m_eBuilding;
    stream << value.m_sNameLocString;
    return stream;
}

// Linux XP2 RVA 0x2862820
IStream& operator>>(IStream& stream, GameCore::City::BuildingName& value) {
    int version;
    stream >> version;
    stream >> value.m_eBuilding;
    stream >> value.m_sNameLocString;
    return stream;
}

// Linux XP2 RVA 0x2862860
OStream& operator<<(OStream& stream, const GameCore::City::Buildings& value) {
    const auto& buildingDefinitions = GameCore::Definitions::GetBuildingDefinitions();
    GameCore::Definitions::GetYieldDefinitions();

    stream << CurrentVersion;
    WriteIndexHashArray(stream, &value.m_aiBuildingLoc.front(), buildingDefinitions);
    WriteIndexHashArray(stream, &value.m_abPillaged.front(), buildingDefinitions);
    WriteIndexHashArray(stream, &value.m_aeEraCreated.front(), buildingDefinitions);
    WriteIndexHashArray(stream, &value.m_aiNumUnitsSupported.front(), buildingDefinitions);

    {
        uint count = value.m_aYieldModifiers.size();
        stream << count;
        for (uint i = 0; i < count; ++i) {
            GameCore::BuildingTypes building = value.m_aYieldModifiers[i].m_eBuilding;
            stream << building;
            GameCore::YieldTypes yield = value.m_aYieldModifiers[i].m_eYield;
            stream << static_cast<uint>(GameCore::Types::GetHash(yield));
            stream << value.m_aYieldModifiers[i].m_iModifier;
        }
    }

    {
        uint count = value.m_aYieldChanges.size();
        stream << count;
        for (uint i = 0; i < count; ++i) {
            GameCore::BuildingTypes building = value.m_aYieldChanges[i].m_eBuilding;
            stream << building;
            GameCore::YieldTypes yield = value.m_aYieldChanges[i].m_eYield;
            stream << static_cast<uint>(GameCore::Types::GetHash(yield));
            stream << value.m_aYieldChanges[i].m_iModifier;
        }
    }

    {
        uint count = value.m_aYieldChangesCityStates.size();
        stream << count;
        for (uint i = 0; i < count; ++i) {
            GameCore::BuildingTypes building = value.m_aYieldChangesCityStates[i].m_eBuilding;
            stream << building;
            GameCore::YieldTypes yield = value.m_aYieldChangesCityStates[i].m_eYield;
            stream << static_cast<uint>(GameCore::Types::GetHash(yield));
            stream << value.m_aYieldChangesCityStates[i].m_iModifier;
        }
    }

    {
        uint count = value.m_aWonderYieldChanges.size();
        stream << count;
        for (uint i = 0; i < count; ++i) {
            GameCore::YieldTypes yield = value.m_aWonderYieldChanges[i].m_eYield;
            stream << static_cast<uint>(GameCore::Types::GetHash(yield));
            stream << value.m_aWonderYieldChanges[i].m_iModifier;
        }
    }

    {
        uint count = value.m_aGreatWorkBuildings.size();
        stream << count;
        for (uint i = 0; i < count; ++i) {
            GameCore::BuildingTypes building = value.m_aGreatWorkBuildings[i].m_eBuilding;
            stream << building;
            stream << value.m_aGreatWorkBuildings[i].m_kSlots;
        }
    }

    {
        uint count = value.m_aExtraGreatWorks.size();
        stream << count;
        for (uint i = 0; i < count; ++i) {
            GameCore::BuildingTypes building = value.m_aExtraGreatWorks[i].m_eBuilding;
            stream << building;
            stream << value.m_aExtraGreatWorks[i].m_eSlot;
            stream << value.m_aExtraGreatWorks[i].m_iAmount;
        }
    }

    stream << value.m_aYieldChangeFromFeatures;
    stream << value.m_aBuildingNameOverrides;
    return stream;
}

// Linux XP2 RVA 0x2862c70
IStream& operator>>(IStream& stream, GameCore::City::Buildings& value) {
    value.Reset();

    const auto& buildingDefinitions = GameCore::Definitions::GetBuildingDefinitions();
    const auto& yieldDefinitions = GameCore::Definitions::GetYieldDefinitions();

    int version;
    stream >> version;
    ReadIndexHashArray(stream, &value.m_aiBuildingLoc.front(), buildingDefinitions);
    ReadIndexHashArray(stream, &value.m_abPillaged.front(), buildingDefinitions);

    if (version >= 7) {
        ReadIndexHashArray(stream, &value.m_aeEraCreated.front(), buildingDefinitions);
    } else {
        value.m_aeEraCreated.clear();
        const uint buildingCount = buildingDefinitions.GetCount();
        const short noEra = -1;
        value.m_aeEraCreated.resize(buildingCount, noEra);
    }

    if (version >= 3) {
        ReadIndexHashArray(stream, &value.m_aiNumUnitsSupported.front(), buildingDefinitions);
    } else {
        value.m_aiNumUnitsSupported.clear();
        const uint buildingCount = buildingDefinitions.GetCount();
        const short noUnits = -1;
        value.m_aiNumUnitsSupported.resize(buildingCount, noUnits);
    }

    uint count;
    uint hash;
    {
        stream >> count;
        value.m_aYieldModifiers.clear();
        GameCore::City::BuildingYieldModifier modifier;
        for (uint i = 0; i < count; ++i) {
            stream >> hash;
            modifier.m_eBuilding = static_cast<GameCore::BuildingTypes>(
                HashToIndex(hash, buildingDefinitions));
            stream >> hash;
            modifier.m_eYield = static_cast<GameCore::YieldTypes>(HashToIndex(hash, yieldDefinitions));
            stream >> modifier.m_iModifier;
            if (modifier.m_eBuilding != static_cast<GameCore::BuildingTypes>(-1) &&
                modifier.m_eYield != static_cast<GameCore::YieldTypes>(-1)) {
                value.m_aYieldModifiers.push_back(modifier);
            }
        }

        stream >> count;
        value.m_aYieldChanges.clear();
        for (uint i = 0; i < count; ++i) {
            stream >> hash;
            modifier.m_eBuilding = static_cast<GameCore::BuildingTypes>(
                HashToIndex(hash, buildingDefinitions));
            stream >> hash;
            modifier.m_eYield = static_cast<GameCore::YieldTypes>(HashToIndex(hash, yieldDefinitions));
            stream >> modifier.m_iModifier;
            if (modifier.m_eBuilding != static_cast<GameCore::BuildingTypes>(-1) &&
                modifier.m_eYield != static_cast<GameCore::YieldTypes>(-1)) {
                value.m_aYieldChanges.push_back(modifier);
            }
        }

        if (version > 7) {
            stream >> count;
            value.m_aYieldChangesCityStates.clear();
            for (uint i = 0; i < count; ++i) {
                stream >> hash;
                modifier.m_eBuilding = static_cast<GameCore::BuildingTypes>(
                    HashToIndex(hash, buildingDefinitions));
                stream >> hash;
                modifier.m_eYield = static_cast<GameCore::YieldTypes>(HashToIndex(hash, yieldDefinitions));
                stream >> modifier.m_iModifier;
                if (modifier.m_eBuilding != static_cast<GameCore::BuildingTypes>(-1) &&
                    modifier.m_eYield != static_cast<GameCore::YieldTypes>(-1)) {
                    value.m_aYieldChangesCityStates.push_back(modifier);
                }
            }
        }
    }

    if (version >= 4) {
        stream >> count;
        value.m_aWonderYieldChanges.clear();
        {
            GameCore::City::WonderYieldModifier wonderChange;
            for (uint i = 0; i < count; ++i) {
                stream >> hash;
                wonderChange.m_eYield = static_cast<GameCore::YieldTypes>(HashToIndex(hash, yieldDefinitions));
                stream >> wonderChange.m_iModifier;
                value.m_aWonderYieldChanges.push_back(wonderChange);
            }
        }
    }

    if (version >= 2) {
        stream >> count;
        value.m_aGreatWorkBuildings.clear();
        for (uint i = 0; i < count; ++i) {
            GameCore::City::GreatWorkBuilding building;
            stream >> hash;
            building.m_eBuilding = static_cast<GameCore::BuildingTypes>(
                HashToIndex(hash, buildingDefinitions));
            stream >> building.m_kSlots;
            if (building.m_eBuilding != static_cast<GameCore::BuildingTypes>(-1)) {
                value.m_aGreatWorkBuildings.push_back(building);
            }
        }
    }

    if (version >= 5) {
        stream >> count;
        value.m_aExtraGreatWorks.clear();
        for (uint i = 0; i < count; ++i) {
            GameCore::City::ExtraGreatWorkSlots extra;
            stream >> hash;
            extra.m_eBuilding = static_cast<GameCore::BuildingTypes>(
                HashToIndex(hash, buildingDefinitions));
            stream >> extra.m_eSlot;
            stream >> extra.m_iAmount;
            if (extra.m_eBuilding != static_cast<GameCore::BuildingTypes>(-1)) {
                value.m_aExtraGreatWorks.push_back(extra);
            }
        }
    }

    ReadVersioned(stream, value.m_aYieldChangeFromFeatures, version, 9,
                  value.m_aYieldChangeFromFeatures);
    ReadVersioned(stream, value.m_aBuildingNameOverrides, version, 10,
                  value.m_aBuildingNameOverrides);
    return stream;
}

} // namespace Serialization

namespace GameCore::City {

// Linux XP2 RVA 0x2863320
AutoVariableString BuildingYieldModifier::toString() const {
    AutoVariableString text;
    text.reserve(0x20);
    text.sprintf("m_eBuilding=%i, m_eYield=%i, m_iModifier=%i", m_eBuilding, m_eYield, m_iModifier);
    return text;
}

// Linux XP2 RVA 0x2863510
GreatWorkBuilding::GreatWorkBuilding(const GameCore::City::GreatWorkBuilding& rhs) {
    m_eBuilding = rhs.m_eBuilding;
    m_kSlots = rhs.m_kSlots;
}

// Linux XP2 RVA 0x2863580
Buildings::Buildings() : m_pCity(nullptr) {}

// Linux XP2 RVA 0x2863730
Buildings::~Buildings() {
    if (Game::GetInstance().IsInitialized() && !m_pCity.IsNULL()) RemoveAllBuildings();
}

// Linux XP2 RVA 0x28638e0
Buildings::Buildings(const Buildings& source) {
    Initialize(const_cast<GameCore::City::Instance*>(source.m_pCity.get()));
    const auto& kBuildings = Definitions::GetBuildingDefinitions();
    for (int iI = 0; iI < static_cast<int>(kBuildings.GetCount()); ++iI) {
        m_aiBuildingLoc[iI] = source.m_aiBuildingLoc[iI];
        m_abPillaged[iI] = source.m_abPillaged[iI];
        m_aeEraCreated[iI] = source.m_aeEraCreated[iI];
        m_aiNumUnitsSupported[iI] = source.m_aiNumUnitsSupported[iI];
    }
    m_aGreatWorkBuildings = source.m_aGreatWorkBuildings;
    m_aExtraGreatWorks = source.m_aExtraGreatWorks;
    m_aBuildingNameOverrides = source.m_aBuildingNameOverrides;
}

// Linux XP2 RVA 0x2863c30
Buildings& Buildings::operator=(const Buildings& source) {
    Initialize(const_cast<Instance*>(source.m_pCity.get()));
    const auto& buildings = Definitions::GetBuildingDefinitions();
    for (int i = 0; i < int(buildings.GetCount()); ++i) {
        m_aiBuildingLoc[i] = source.m_aiBuildingLoc[i];
        m_abPillaged[i] = source.m_abPillaged[i];
        m_aeEraCreated[i] = source.m_aeEraCreated[i];
        m_aiNumUnitsSupported[i] = source.m_aiNumUnitsSupported[i];
    }
    m_aGreatWorkBuildings = source.m_aGreatWorkBuildings;
    m_aExtraGreatWorks = source.m_aExtraGreatWorks;
    m_aBuildingNameOverrides = source.m_aBuildingNameOverrides;
    return *this;
}

// Linux XP2 RVA 0x2863bf0
void Buildings::Initialize(GameCore::City::Instance * pCity) {
    m_pCity = pCity;
    Reset();
}

// Linux XP2 RVA 0x2863db0
void Buildings::InitializePostLoad() {
    for (auto& gwBuilding : m_aGreatWorkBuildings) {
        for (auto& slot : gwBuilding.m_kSlots) {
            if (slot.m_eGreatWorkIndex == GreatWorkListIndex::NO_GREAT_WORK_LIST_ITEM) continue;
            const auto& kCulture = Game::Culture::Get();
            if (kCulture.GetGreatWorks().at(static_cast<uint>(slot.m_eGreatWorkIndex)).m_eType == GreatWorkTypes::NO_GREATWORK)
                slot.m_eGreatWorkIndex = GreatWorkListIndex::NO_GREAT_WORK_LIST_ITEM;
        }
    }
}

// Linux XP2 RVA 0x28631a0
void Buildings::Reset() {
    const int iBuildingCount = Definitions::GetBuildingDefinitions().GetCount();
    const auto& kPrereqs = Definitions::GetUnit_BuildingPrereqDefinitions();

    m_aiBuildingLoc.clear();
    m_aiBuildingLoc.resize(iBuildingCount, -1);
    m_abPillaged.clear();
    m_abPillaged.resize(iBuildingCount, false);
    m_aeEraCreated.clear();
    m_aeEraCreated.resize(iBuildingCount, -1);
    m_aiNumUnitsSupported.clear();
    m_aiNumUnitsSupported.resize(iBuildingCount, -1);
    m_aYieldModifiers.clear();
    m_aYieldChanges.clear();
    m_aYieldChangesCityStates.clear();
    m_aWonderYieldChanges.clear();
    m_aGreatWorkBuildings.clear();
    m_aYieldChangeFromFeatures.clear();
    m_aBuildingNameOverrides.clear();

    for (const auto& kPrereq : kPrereqs) {
        if (static_cast<short>(kPrereq->GetNumSupported()) == -1) continue;
        const auto* buildingReference = kPrereq->GetPrereqBuildingReference();
        if (!buildingReference) continue;
        m_aiNumUnitsSupported[buildingReference->GetCollectionIndex()] =
            static_cast<short>(kPrereq->GetNumSupported());
    }
}

} // namespace GameCore::City

// Linux XP2 RVA 0x2863e60
void GameCore::City::Buildings::DoFoundCity() {
}

namespace GameCore::City {

// Linux XP2 RVA 0x2863e70
bool Buildings::HasBuilding(GameCore::BuildingTypes eBuilding) const {
    return eBuilding != BuildingTypes::NO_BUILDING && GetBuildingLocation(eBuilding) >= 0;
}

// Linux XP2 RVA 0x2863ed0
bool Buildings::HasAnyWonders() const {
    const auto& definitions = Definitions::GetBuildingDefinitions();
    definitions.GetCount();
    auto it = definitions.begin();
    const auto end = definitions.end();
    for (; it != end; ++it) {
        if (m_aiBuildingLoc[(*it)->GetCollectionIndex()] >= 0 && (*it)->IsIsWonder()) return true;
    }
    return false;
}

// Linux XP2 RVA 0x2863f50
void Buildings::SetBuildingLocation(GameCore::BuildingTypes eBuilding, int iPlotIndex) {
    if (static_cast<uint>(eBuilding) >= m_aiBuildingLoc.size()) return;
    const auto index = static_cast<int>(eBuilding);
    const short prevPlotIndex = m_aiBuildingLoc[index];
    if (prevPlotIndex == static_cast<short>(iPlotIndex)) return;
    m_aiBuildingLoc[index] = iPlotIndex;

    const auto* buildingInfo = Definitions::GetBuildingDefinitions().At(index);
    if (iPlotIndex != -1) {
        if (buildingInfo->IsCapital()) EditCity().SetAsCapital(true);
        AddGreatWorkSlots(eBuilding);
    }
    if (!buildingInfo->IsRequiresPlacement()) return;

    if (prevPlotIndex != -1) {
        auto* pkPlot = Context::Globals::EditMap()->EditPlot(prevPlotIndex);
        if (CManager::GetAttributes(pkPlot).GetWonderType() == eBuilding)
            Context::Globals::EditMap()->GetImprovementBuilder().SetWonderType(
                pkPlot, BuildingTypes::NO_BUILDING, GetCity().GetOwner());
    }
    if (iPlotIndex != -1) {
        auto* pkPlot = Context::Globals::EditMap()->EditPlot(iPlotIndex);
        Context::Globals::EditMap()->GetImprovementBuilder().SetWonderType(
            pkPlot, eBuilding, GetCity().GetOwner());
    }
}

// Linux XP2 RVA 0x2864270
void Buildings::SetBuildingLocation(GameCore::BuildingTypes eBuilding, const GameCore::PlotCoord & kLocation) {
    if (!kLocation.IsValid()) return;
    if (const auto* plot = Context::Globals::GetMap()->GetPlot(kLocation))
        SetBuildingLocation(eBuilding, plot->GetIndex());
}

// Linux XP2 RVA 0x28642c0
void Buildings::RemoveBuilding(GameCore::BuildingTypes eBuilding) {
    if (static_cast<uint>(eBuilding) >= m_aiBuildingLoc.size()) return;
    const auto index = static_cast<int>(eBuilding);
    const short iBuildingLocation = m_aiBuildingLoc[index];
    if (iBuildingLocation == -1) return;

    auto& signals = Context::Globals::GetGame()->GetSignals();
    signals.OnBuildingDestroyed.Dispatch(m_pCity.edit(), eBuilding, iBuildingLocation, true);
    RemoveGreatWorkSlots(eBuilding);

    if (iBuildingLocation >= 0) {
        const auto* building = Definitions::GetBuildingDefinitions().At(index);
        const auto* xp2 = Definitions::GetBuilding_XP2Definitions().Find(building->GetTypeHash());
        if (xp2 && xp2->IsNuclearReactor())
            Game::Fallout::Manager::GetInstance().RemoveNuclearReactor(iBuildingLocation);
    }

    Rules::Cities::Get().OnBuildingRemoved(eBuilding, Map::Get().GetPlotXY(iBuildingLocation), &EditCity(), true);
    SetBuildingLocation(eBuilding, -1);
    m_abPillaged[index] = false;
    m_aeEraCreated[index] = -1;

    Reporting::Event::Send(0xe074eef4,
                           Context::Globals::GetMap()->GetPlotXY(iBuildingLocation), static_cast<int>(eBuilding));
}

// Linux XP2 RVA 0x2863880
void Buildings::RemoveAllBuildings() {
    int eBuilding = 0;
    auto& kSignals = Context::Globals::GetGame()->GetSignals();
    const Map::Instance& kMap = Map::GetInstance();
    for (short uiBuildingLoc : m_aiBuildingLoc) {
        RemoveBuilding(static_cast<BuildingTypes>(eBuilding));
        ++eBuilding;
    }
}

// Linux XP2 RVA 0x2863e90
int Buildings::GetBuildingLocation(GameCore::BuildingTypes eBuilding) const {
    return static_cast<uint>(eBuilding) < m_aiBuildingLoc.size() ? m_aiBuildingLoc[int(eBuilding)] : -1;
}

// Linux XP2 RVA 0x2864540
uint Buildings::GetBuildingsAtLocation(int iPlotIndex, GameCore::City::Buildings::BuildingTypeArray & kOut) const {
    kOut.clear();
    const auto& definitions = Definitions::GetBuildingDefinitions();
    for (int i = 0; i < static_cast<int>(definitions.GetCount()); ++i)
        if (GetBuildingLocation(BuildingTypes(i)) == iPlotIndex) kOut.push_back(BuildingTypes(i));
    return kOut.size();
}

// Linux XP2 RVA 0x28645d0
uint Buildings::GetBuildingsAtLocation(int iPlotIndex, GameCore::City::Buildings::PlotBuildingTypeFixedArray & kOut) const {
    kOut.clear();
    const auto& definitions = Definitions::GetBuildingDefinitions();
    for (int i = 0; i < static_cast<int>(definitions.GetCount()); ++i)
        if (GetBuildingLocation(BuildingTypes(i)) == iPlotIndex) kOut.push_back(BuildingTypes(i));
    return kOut.size();
}

// Linux XP2 RVA 0x2864660
uint Buildings::GetNumBuildings() const {
    uint count = 0;
    const auto& definitions = Definitions::GetBuildingDefinitions();
    const int size = definitions.GetCount();
    for (int i = 0; i < size; ++i)
        if (!definitions.At(i)->IsIsWonder() && HasBuilding(BuildingTypes(definitions.At(i)->GetCollectionIndex()))) ++count;
    return count;
}

// Linux XP2 RVA 0x28646f0
uint Buildings::GetNumBuildingsAtLocation(int iPlotIndex) const {
    const auto& kBuildings = Definitions::GetBuildingDefinitions();
    int iCount = 0;
    for (int iI = 0, n_end = static_cast<int>(kBuildings.GetCount()); iI < n_end; ++iI) {
        const int pID = iI;
        if (HasBuilding(static_cast<BuildingTypes>(pID)))
            if (GetBuildingLocation(static_cast<BuildingTypes>(pID)) == iPlotIndex) ++iCount;
    }
    return iCount;
}

// Linux XP2 RVA 0x2864760
uint Buildings::GetNumWonders() const {
    uint count = 0;
    const auto& definitions = Definitions::GetBuildingDefinitions();
    const int size = definitions.GetCount();
    for (int i = 0; i < size; ++i)
        if (definitions.At(i)->IsIsWonder() && HasBuilding(BuildingTypes(definitions.At(i)->GetCollectionIndex()))) ++count;
    return count;
}

// Linux XP2 RVA 0x28647f0
GameCore::BuildingTypes Buildings::GetWonderAtLocation(int iPlotIndex) const {
    const auto& definitions = Definitions::GetBuildingDefinitions();
    const int size = definitions.GetCount();
    for (int i = 0; i < size; ++i)
        if (definitions.At(i)->IsIsWonder() && HasBuilding(BuildingTypes(i)) &&
            GetBuildingLocation(BuildingTypes(i)) == iPlotIndex) return BuildingTypes(i);
    return BuildingTypes::NO_BUILDING;
}

// Linux XP2 RVA 0x2864880
void Buildings::CopyBuildings(GameCore::City::Buildings && rhs) {
    m_aiBuildingLoc = std::move(rhs.m_aiBuildingLoc);
    m_abPillaged = std::move(rhs.m_abPillaged);
    m_aeEraCreated = std::move(rhs.m_aeEraCreated);
    m_aiNumUnitsSupported = std::move(rhs.m_aiNumUnitsSupported);
    m_aGreatWorkBuildings = std::move(rhs.m_aGreatWorkBuildings);
    m_aExtraGreatWorks = std::move(rhs.m_aExtraGreatWorks);
    m_aBuildingNameOverrides = std::move(rhs.m_aBuildingNameOverrides);
    m_aYieldModifiers = std::move(rhs.m_aYieldModifiers);
    m_aYieldChanges = std::move(rhs.m_aYieldChanges);
}

// Linux XP2 RVA 0x2864920
void Buildings::ReplaceBuilding(GameCore::BuildingTypes eBuildingToReplace,
                                GameCore::BuildingTypes eNewBuilding) {
    const auto& kOwner = Context::Globals::GetPlayer(GetCity().GetOwner());
    if (kOwner.GetCities().GetBuildBuilding(eBuildingToReplace) != eNewBuilding) return;
    if (!HasBuilding(eBuildingToReplace)) return;
    if (!kOwner.GetCities().CanEverConstruct(eNewBuilding)) return;

    ExtraGreatWorkSlotsArray vReplacedBuildingExtraSlots;
    for (const auto& it : m_aExtraGreatWorks)
        if (it.m_eBuilding == eBuildingToReplace) vReplacedBuildingExtraSlots.push_back(it);

    RemoveBuilding(eBuildingToReplace);
    PlotCoord kBuildingPlot;
    EditCity().EditBuildQueue().CreateBuilding(eNewBuilding, kBuildingPlot, 100, true, false);
    if (!vReplacedBuildingExtraSlots.empty()) {
        for (const auto& it : vReplacedBuildingExtraSlots)
            ChangeExtraGreatWorkSlots(eNewBuilding, it.m_eSlot, it.m_iAmount);
    }
}

// Linux XP2 RVA 0x2864b60
bool Buildings::IsPillaged(GameCore::BuildingTypes eBuilding) const {
    return int(eBuilding) >= 0 && int(eBuilding) < int(m_abPillaged.size()) ? m_abPillaged[int(eBuilding)] : false;
}

// Linux XP2 RVA 0x2864ba0
void Buildings::SetPillaged(GameCore::BuildingTypes eBuilding, bool bNewValue,
                            bool fromCityTransfer,
                            GameCore::PlayerTypes ePillagingPlayerForNotification) {
    if (m_abPillaged[static_cast<int>(eBuilding)] != bNewValue || fromCityTransfer) {
        const auto* pkBuildingInfo = Definitions::GetBuildingDefinitions().At(static_cast<uint>(eBuilding));
        const auto* buildingDefXp2 = Definitions::GetBuilding_XP2Definitions().Find(
            pkBuildingInfo->GetBuildingTypeHash());
        auto* pkMap = Context::Globals::EditMap();
        if (pkBuildingInfo && pkMap) {
            const int iBuildingLocationIndex = GetBuildingLocation(eBuilding);
            auto* pkPlot = pkMap->EditPlot(iBuildingLocationIndex);
            if (pkPlot) {
                m_abPillaged[static_cast<int>(eBuilding)] = bNewValue;
                if (bNewValue) {
                    const int iPercentBuilt = 100 - Context::Globals::GetParameters()->PILLAGE_BUILDING_REPAIR_PERCENT();
                    EditCity().EditBuildQueue().SetBuildingPercentComplete(eBuilding, iPercentBuilt);
                    if (ePillagingPlayerForNotification != PlayerTypes::NO_PLAYER) {
                        auto& kPillagingPlayer = Context::Globals::GetPlayer(ePillagingPlayerForNotification);
                        Localization::String szMessage = Localization::Lookup("LOC_NOTIFICATION_BUILDING_PILLAGED_MESSAGE");
                        Localization::String szSummary = Localization::Lookup("LOC_NOTIFICATION_BUILDING_PILLAGED_SUMMARY");
                        szSummary << pkBuildingInfo->GetName();
                        szSummary << GetCity().GetName();
                        szSummary << kPillagingPlayer.GetCivilizationDescription();
                        Reporting::Notification::Send(
                            GetCity().GetOwner(),
                            0x0cfc1e1c, pkPlot->GetLocation(), szMessage, szSummary);
                    }
                } else {
                    EditCity().EditBuildQueue().SetBuildingPercentComplete(eBuilding, 100);
                }
                if (buildingDefXp2 && buildingDefXp2->IsBridge())
                    pkPlot->EditCityAttributes().SetDomainValid(DomainMask::DOMAIN_MASK_LAND, !bNewValue);
            }
        }

        auto* pkGame = Context::Globals::GetGame();
        if (pkGame)
            pkGame->GetSignals().OnBuildingPillageChanged.Dispatch(m_pCity.get(), eBuilding, bNewValue);

        const auto kBuildingLocation = Context::Globals::GetMap()->GetPlotXY(GetBuildingLocation(eBuilding));
        Reporting::Event::Send(Reporting::Event::Type(0xe66012a7, 0x51330671),
                               GetCity().GetComponentID(), kBuildingLocation, static_cast<int>(eBuilding), static_cast<int>(bNewValue));
        Rules::Appeal::Get().Update(kBuildingLocation);
    }
}

// Linux XP2 RVA 0x2864f00
void Buildings::SetEraCreatedToGameEra(GameCore::BuildingTypes eBuilding) {
    m_aeEraCreated[int(eBuilding)] = static_cast<short>(Game::Eras::Get().GetCurrentEra());
}

int Buildings::GetFreeSlotOfType(GameCore::BuildingTypes eBuilding, GameCore::GreatWorkSlotTypes slotType) const {
    for (const auto& row : m_aGreatWorkBuildings) {
        if (row.m_eBuilding != eBuilding) continue;
        for (int i = 0; i < static_cast<int>(row.m_kSlots.size()); ++i)
            if (row.m_kSlots[i].m_eGreatWorkIndex == GreatWorkListIndex::NO_GREAT_WORK_LIST_ITEM &&
                row.m_kSlots[i].m_eSlotType == slotType) return i;
    }
    return -1;
}

bool Buildings::GetBuildingNameOverride(GameCore::BuildingTypes eBuilding, Localization::String & OutNameLocString) const {
    if (eBuilding == BuildingTypes::NO_BUILDING) return false;
    for (const auto row : m_aBuildingNameOverrides) {
        if (row.m_eBuilding != eBuilding) continue;
        OutNameLocString = row.m_sNameLocString;
        return true;
    }
    return false;
}

static BuildingVisStateArray ms_VisualStateArray;

static Reporting::Event::ParameterMap ms_VisualStateRestore;

// Linux XP2 RVA 0x2864f30
void Buildings::RestoreVisualState() {
    const auto& kBuildQueue = GetCity().GetBuildQueue();
    constexpr uint DEFAULT_BUILDING_BUFFER_COUNT = 15;
    if (ms_VisualStateArray.capacity() < DEFAULT_BUILDING_BUFFER_COUNT)
        ms_VisualStateArray.reserve(DEFAULT_BUILDING_BUFFER_COUNT);

    const auto& kDistricts = GetCity().GetDistricts();
    for (auto itrDistrict = kDistricts.Begin(); itrDistrict != kDistricts.End(); ++itrDistrict) {
        const auto* pkDistrict = kDistricts.GetDistrictByID(*itrDistrict);
        int iDistrictPlotIndex = Context::Globals::GetMap()->GetPlotIndex(pkDistrict->GetLocation());
        ms_VisualStateArray.clear();

        int iBuilding = 0;
        for (auto itr = m_aiBuildingLoc.begin(); itr != m_aiBuildingLoc.end(); ++itr, ++iBuilding) {
            int iBuiltPlotIndex = *itr;
            int iConstructPlotIndex = kBuildQueue.GetConstructionPlot(static_cast<BuildingTypes>(iBuilding));
            if (iBuiltPlotIndex != iDistrictPlotIndex && iConstructPlotIndex != iDistrictPlotIndex)
                continue;

            bool bMutualExclusiveBuildingAlreadyExists = false;
            const auto* pBuildingInfo = Definitions::GetBuildingDefinitions().At(iBuilding);
            for (const auto& sharedIt : pBuildingInfo->GetMutuallyExclusiveBuildingReference()) {
                if (sharedIt) {
                    const auto eOtherBuilding = static_cast<BuildingTypes>(
                        sharedIt->GetMutuallyExclusiveBuildingReference()->GetCollectionIndex());
                    for (auto& rBldg : ms_VisualStateArray) {
                        if (rBldg.eBuilding == eOtherBuilding) {
                            bMutualExclusiveBuildingAlreadyExists = true;
                            break;
                        }
                    }
                    break;
                }
            }
            if (bMutualExclusiveBuildingAlreadyExists) continue;

            ::new (ms_VisualStateArray.push_back_uninitialized()) Events::BuildingEvent::BuildingVisState1;
            auto& kVisState = ms_VisualStateArray.back();
            kVisState.eBuilding = static_cast<BuildingTypes>(iBuilding);
            if (iConstructPlotIndex == -1)
                kVisState.iPercentComplete = 100;
            else
                kVisState.iPercentComplete = kBuildQueue.GetPercentComplete(kVisState.eBuilding);
            kVisState.eVisState = Context::Globals::GetLocalPlayerVisibility().GetRevealedState(iDistrictPlotIndex);
            kVisState.bPillaged = IsPillaged(kVisState.eBuilding);
        }
        if (ms_VisualStateArray.size()) {
            ms_VisualStateRestore.SetVariant(0xf343dc5a, pkDistrict->GetComponentID(),
                                             Data::VariantValueType::dvt_UserType, 0x1000000);
            ms_VisualStateRestore.SetVariant(0x23739f42, GetCity().GetComponentID(),
                                             Data::VariantValueType::dvt_UserType, 0x1000000);
            ms_VisualStateRestore.SetVariant(0xc1641d80, ms_VisualStateArray.data(),
                                             ms_VisualStateArray.size(), Data::VariantValueType::dvt_None, 0);
            Reporting::Event::Send(0xd4d926b0, ms_VisualStateRestore);
        }
    }
}

// Linux XP2 RVA 0x2865260
void Buildings::RestoreVisibility() {
    const auto& kBuildQueue = GetCity().GetBuildQueue();
    int iBuilding = 0;
    for (auto itr = m_aiBuildingLoc.begin(); itr != m_aiBuildingLoc.end(); ++itr, ++iBuilding) {
        int iPlotIndex = kBuildQueue.GetConstructionPlot(static_cast<BuildingTypes>(iBuilding));
        if (iPlotIndex == -1) iPlotIndex = *itr;
        if (iPlotIndex == -1) continue;
        const PlotCoord kLocation = Context::Globals::GetMap()->GetPlotXY(iPlotIndex);
        if (!kLocation.IsValid()) continue;
        const int iState = static_cast<int>(Context::Globals::GetLocalPlayerVisibility().GetRevealedState(kLocation));
        if (iState)
            Reporting::Event::Send(Reporting::Event::Type(0x037a1bee, static_cast<uint>(iBuilding)), kLocation, iState);
    }
}

// Linux XP2 RVA 0x2865350
void Buildings::ChangeYieldModifier(GameCore::BuildingTypes eBuilding, GameCore::YieldTypes eYield, int iChange) {
    const auto it = FindUpdateModifier(eBuilding, eYield);
    if (it != m_aYieldModifiers.end()) {
        if (unsigned(it->m_iModifier) == -unsigned(iChange)) RemoveYieldModifier(eBuilding, eYield);
        else it->m_iModifier = static_cast<int>(unsigned(it->m_iModifier) + unsigned(iChange));
    } else if (eBuilding != BuildingTypes::NO_BUILDING && eYield != YieldTypes::NO_YIELD) {
        const BuildingYieldModifier kModifier{eBuilding, eYield, iChange};
        m_aYieldModifiers.push_back(kModifier);
    }
}

// Linux XP2 RVA 0x28654c0
int Buildings::GetYieldModifier(GameCore::BuildingTypes eBuilding, GameCore::YieldTypes eYield) const {
    const auto it = FindYieldModifier(Rules::Buildings::Get().GetGenericEquivalent(eBuilding), eYield);
    if (it != m_aYieldModifiers.end()) return it->m_iModifier;
    return 0;
}

// Linux XP2 RVA 0x2865510
::Types::Vector<GameCore::City::BuildingYieldModifier, ::Types::LinearAlloc::Default<1, 0> >::const_iterator Buildings::FindYieldModifier(GameCore::BuildingTypes eBuilding, GameCore::YieldTypes eYield) const {
    m_aYieldModifiers.end();
    auto it = m_aYieldModifiers.begin();
    for (; it != m_aYieldModifiers.end(); ++it) {
        if (it->m_eBuilding == eBuilding && it->m_eYield == eYield) return it;
    }
    return it;
}

// Linux XP2 RVA 0x28653f0
::Types::Vector<GameCore::City::BuildingYieldModifier, ::Types::LinearAlloc::Default<1, 0> >::iterator Buildings::FindUpdateModifier(GameCore::BuildingTypes eBuilding, GameCore::YieldTypes eYield) {
    m_aYieldModifiers.end();
    auto it = m_aYieldModifiers.begin();
    for (; it != m_aYieldModifiers.end(); ++it) {
        if (it->m_eBuilding == eBuilding && it->m_eYield == eYield) return it;
    }
    return it;
}

// Linux XP2 RVA 0x2865450
void Buildings::RemoveYieldModifier(GameCore::BuildingTypes eBuilding, GameCore::YieldTypes eYield) {
    const auto it = FindUpdateModifier(eBuilding, eYield);
    if (it == m_aYieldModifiers.end()) return;
    if (m_aYieldModifiers.size() == 1) m_aYieldModifiers.clear();
    else {
        const auto last = m_aYieldModifiers.back();
        const auto building = last.m_eBuilding;
        const auto yield = last.m_eYield;
        const int modifier = last.m_iModifier;
        it->m_eBuilding = building;
        it->m_eYield = yield;
        it->m_iModifier = modifier;
        m_aYieldModifiers.pop_back();
    }
}

// Linux XP2 RVA 0x2865570
void Buildings::ChangeWonderYieldChange(GameCore::YieldTypes eYield, int iChange) {
    for (auto& row : m_aWonderYieldChanges) {
        if (row.m_eYield != eYield) continue;
        row.m_iModifier += iChange;
        return;
    }
    const WonderYieldModifier row{eYield, iChange};
    m_aWonderYieldChanges.push_back(row);
}

// Linux XP2 RVA 0x28655e0
void Buildings::ChangeYieldChange(GameCore::BuildingTypes eBuilding, GameCore::YieldTypes eYield, int iChange) {
    const auto it = FindUpdateChange(eBuilding, eYield);
    if (it != m_aYieldChanges.end()) {
        if (unsigned(it->m_iModifier) == -unsigned(iChange)) RemoveYieldChange(eBuilding, eYield);
        else it->m_iModifier = static_cast<int>(unsigned(it->m_iModifier) + unsigned(iChange));
    } else if (eBuilding != BuildingTypes::NO_BUILDING && eYield != YieldTypes::NO_YIELD) {
        const BuildingYieldModifier kModifier{eBuilding, eYield, iChange};
        m_aYieldChanges.push_back(kModifier);
    }
}

// Linux XP2 RVA 0x2865780
int Buildings::GetYieldChange(GameCore::BuildingTypes eBuilding, GameCore::YieldTypes eYield) const {
    int iReturnValue = 0;
    const auto& kBuildings = Definitions::GetBuildingDefinitions();
    const auto* buildingInfo = kBuildings.At(static_cast<uint>(eBuilding));
    GameCore::YieldTypes eOldYield = YieldTypes::NO_YIELD;
    GameCore::YieldTypes eNewYield = YieldTypes::NO_YIELD;
    int iDistrictCopyBonus = 0;
    for (const auto& pCopyInfo : buildingInfo->GetYieldDistrictCopyReference()) {
        if (!pCopyInfo) continue;
        eOldYield = static_cast<YieldTypes>(pCopyInfo->GetOldYieldTypeReference()->GetCollectionIndex());
        eNewYield = static_cast<YieldTypes>(pCopyInfo->GetNewYieldTypeReference()->GetCollectionIndex());
    }
    if (eOldYield != YieldTypes::NO_YIELD && eNewYield == eYield) {
        const auto* districtInfo = buildingInfo->GetPrereqDistrictReference();
        if (districtInfo) {
            const auto eDistrict = static_cast<DistrictTypes>(districtInfo->GetCollectionIndex());
            const auto& kPlayer = Context::Globals::GetPlayer(GetCity().GetOwner());
            const auto buildingDistrict = kPlayer.GetDistricts().GetBuildDistrict(eDistrict);
            const auto* pkDistrict = GetCity().GetDistricts().GetDistrict(buildingDistrict, false);
            if (pkDistrict) iDistrictCopyBonus = pkDistrict->GetYield(eOldYield);
        }
    }
    int iWonderBonus = 0;
    if (buildingInfo->IsIsWonder()) {
        for (const auto& it : m_aWonderYieldChanges) {
            if (it.m_eYield == eYield) {
                iWonderBonus = it.m_iModifier;
                break;
            }
        }
    }
    iReturnValue = iDistrictCopyBonus + iWonderBonus;
    const auto change = FindYieldChange(eBuilding, eYield);
    if (change != m_aYieldChanges.end())
        return change->m_iModifier + iReturnValue;
    return iReturnValue;
}

// Linux XP2 RVA 0x2865a00
void Buildings::ChangeYieldChangeFromFeature(GameCore::FeatureTypes eFeature, GameCore::YieldTypes eYield, int iChange) {
    if (iChange < 0) {
        // XP2 discards this temporary. It only copies rows preceding the first match.
        bool bRemoved = false;
        YieldChangeFromFeaturesArray kYields;
        for (auto& row : m_aYieldChangeFromFeatures) {
            if (!bRemoved) {
                if (row.m_eFeature == eFeature && row.m_eYield == eYield &&
                    static_cast<int>(0u - unsigned(iChange)) == row.m_iAmount)
                    bRemoved = true;
                else
                    kYields.push_back(row);
            }
        }
    } else if (int(eFeature) != -1 && eYield != YieldTypes::NO_YIELD) {
        const YieldChangeFromFeatures kModifier{eFeature, eYield, iChange};
        m_aYieldChangeFromFeatures.push_back(kModifier);
    }
}

// Linux XP2 RVA 0x2865b00
int Buildings::GetYieldChangeFromFeature(GameCore::FeatureTypes eFeature, GameCore::YieldTypes eYield) const {
    unsigned total = 0;
    for (const auto& row : m_aYieldChangeFromFeatures)
        if (row.m_eFeature == eFeature && row.m_eYield == eYield) total += row.m_iAmount;
    return static_cast<int>(total);
}

// Linux XP2 RVA 0x2865b70
void Buildings::ChangeYieldChangeCityStates(GameCore::BuildingTypes eBuilding, GameCore::YieldTypes eYield, int iChange) {
    const auto it = FindUpdateChangeCityStates(eBuilding, eYield);
    if (it != m_aYieldChangesCityStates.end()) {
        if (unsigned(it->m_iModifier) == -unsigned(iChange)) RemoveYieldChangeCityStates(eBuilding, eYield);
        else it->m_iModifier = static_cast<int>(unsigned(it->m_iModifier) + unsigned(iChange));
    } else if (eBuilding != BuildingTypes::NO_BUILDING && eYield != YieldTypes::NO_YIELD) {
        const BuildingYieldModifier kModifier{eBuilding, eYield, iChange};
        m_aYieldChangesCityStates.push_back(kModifier);
    }
}

// Linux XP2 RVA 0x2865d10
int Buildings::GetYieldChangeCityStates(GameCore::BuildingTypes eBuilding, GameCore::YieldTypes eYield) const {
    const auto it = FindYieldChangeCityStates(eBuilding, eYield);
    if (it != m_aYieldChangesCityStates.end()) return it->m_iModifier;
    return 0;
}

// Linux XP2 RVA 0x2865de0
bool Buildings::CanAddGreatWork(GameCore::GreatWorkListIndex iIndex,
                                GameCore::BuildingTypes* pBuilding) const {
    const auto& greatWorks = Definitions::GetGreatWorkDefinitions();
    for (const auto& kBuilding : m_aGreatWorkBuildings) {
        for (const auto& kSlot : kBuilding.m_kSlots) {
            if (kSlot.m_eGreatWorkIndex != GreatWorkListIndex::NO_GREAT_WORK_LIST_ITEM) continue;
            const auto& culture = Game::Culture::Get();
            const auto eGreatWork = culture.GetGreatWorks()[static_cast<uint>(iIndex)].m_eType;
            if (eGreatWork == GreatWorkTypes::NO_GREATWORK) continue;
            const auto eSlotType = kSlot.m_eSlotType;
            const auto* pkGreatWorkInfo = greatWorks.At(static_cast<uint>(eGreatWork));
            const auto* object = pkGreatWorkInfo->GetGreatWorkObjectReference();
            if (!culture.IsValidObjectForSlot(eSlotType,
                                                            static_cast<GreatWorkObjectTypes>(object->GetCollectionIndex())))
                continue;
            if (pBuilding) *pBuilding = kBuilding.m_eBuilding;
            return true;
        }
    }
    return false;
}

// Linux XP2 RVA 0x2865ee0
bool Buildings::CanTradeGreatWorks(GameCore::GreatWorkListIndex iExistingWork,
                                   GameCore::GreatWorkListIndex iTradedWork) const {
    const auto& greatWorks = Definitions::GetGreatWorkDefinitions();
    for (const auto& kBuilding : m_aGreatWorkBuildings) {
        for (const auto& kSlot : kBuilding.m_kSlots) {
            if (kSlot.m_eGreatWorkIndex != iExistingWork) continue;
            const auto& culture = Game::Culture::Get();
            const auto eGreatWork = culture.GetGreatWorks()[static_cast<uint>(iTradedWork)].m_eType;
            if (eGreatWork == GreatWorkTypes::NO_GREATWORK) continue;
            const auto eSlotType = kSlot.m_eSlotType;
            const auto* pkGreatWorkInfo = greatWorks.At(static_cast<uint>(eGreatWork));
            const auto* object = pkGreatWorkInfo->GetGreatWorkObjectReference();
            if (culture.IsValidObjectForSlot(eSlotType,
                    static_cast<GreatWorkObjectTypes>(object->GetCollectionIndex()))) return true;
        }
    }
    return false;
}

// Linux XP2 RVA 0x2865fe0
bool Buildings::CanAddGreatWorkToBuilding(GameCore::GreatPersonIndividualTypes eGreatPerson,
                                           GameCore::PlotCoord kCoord) const {
    const int iPlotIndex = Context::Globals::GetMap()->GetPlotIndex(kCoord);
    for (const auto& kBuilding : m_aGreatWorkBuildings) {
        if (GetBuildingLocation(kBuilding.m_eBuilding) != iPlotIndex) continue;
        for (const auto& kSlot : kBuilding.m_kSlots) {
            if (kSlot.m_eGreatWorkIndex != GreatWorkListIndex::NO_GREAT_WORK_LIST_ITEM) continue;
            const auto eGreatWork = Game::Culture::Get().GetFreeGreatWorkForSlot(
                eGreatPerson, kSlot.m_eSlotType, GreatWorkObjectTypes::NO_GREATWORKOBJECTTYPE);
            if (eGreatWork != GreatWorkTypes::NO_GREATWORK) return true;
        }
    }
    return false;
}

// Linux XP2 RVA 0x28660c0
GameCore::GreatWorkTypes Buildings::AddGreatWorkToBuilding(
    GameCore::GreatPersonIndividualTypes eGreatPerson, GameCore::PlotCoord kCoord,
    GameCore::BuildingTypes& eReturnBuilding) {
    const auto& kCulture = Game::Culture::Get();
    const int iPlotIndex = Context::Globals::GetMap()->GetPlotIndex(kCoord);
    for (auto& kBuilding : m_aGreatWorkBuildings) {
        if (GetBuildingLocation(kBuilding.m_eBuilding) != iPlotIndex) continue;
        for (auto& kSlot : kBuilding.m_kSlots) {
            if (kSlot.m_eGreatWorkIndex != GreatWorkListIndex::NO_GREAT_WORK_LIST_ITEM) continue;
            const auto eGreatWork = kCulture.GetFreeGreatWorkForSlot(
                eGreatPerson, kSlot.m_eSlotType, GreatWorkObjectTypes::NO_GREATWORKOBJECTTYPE);
            if (eGreatWork == GreatWorkTypes::NO_GREATWORK) continue;
            kSlot.m_eGreatWorkIndex = static_cast<GreatWorkListIndex>(kCulture.GetGreatWorks().size());
            eReturnBuilding = kBuilding.m_eBuilding;
            return eGreatWork;
        }
    }
    return GreatWorkTypes::NO_GREATWORK;
}

// Linux XP2 RVA 0x28661e0
void Buildings::AddGreatWorkToSlot(GameCore::GreatWorkListIndex iIndex, GameCore::BuildingTypes eBuilding, int iSlot) {
    for (auto& row : m_aGreatWorkBuildings) {
        if (row.m_eBuilding == eBuilding) {
            if (iSlot < 0) {
                for (int i = 0; i < static_cast<int>(row.m_kSlots.size()); ++i) {
                    if (row.m_kSlots[i].m_eGreatWorkIndex == GreatWorkListIndex::NO_GREAT_WORK_LIST_ITEM) {
                        iSlot = i;
                        break;
                    }
                }
            }
            if (!(iSlot >= 0 && iSlot < static_cast<int>(row.m_kSlots.size()))) return;
            if (iSlot >= 0 && iSlot < static_cast<int>(row.m_kSlots.size())) {
                row.m_kSlots[iSlot].m_eGreatWorkIndex = iIndex;
                CheckForThemedBuilding(eBuilding);
                return;
            }
        }
    }
}

// Linux XP2 RVA 0x2866360
int Buildings::GetNumGreatWorks(GameCore::GreatWorkObjectTypes eGreatWorkObjectTypeFilter) const {
    int iCount = 0;
    for (const auto& kBuilding : m_aGreatWorkBuildings) {
        for (const auto& kSlot : kBuilding.m_kSlots) {
            if (kSlot.m_eGreatWorkIndex == GreatWorkListIndex::NO_GREAT_WORK_LIST_ITEM) continue;
            if (eGreatWorkObjectTypeFilter == GreatWorkObjectTypes::NO_GREATWORKOBJECTTYPE) {
                ++iCount;
                continue;
            }
            const auto& kCulture = Game::Culture::Get();
            const auto eGWType = kCulture.GetGreatWorks()[static_cast<uint>(kSlot.m_eGreatWorkIndex)].m_eType;
            if (eGWType == GreatWorkTypes::NO_GREATWORK) continue;
            const auto* pkGreatWorkInfo = Definitions::GetGreatWorkDefinitions().At(static_cast<uint>(eGWType));
            if (!pkGreatWorkInfo || !pkGreatWorkInfo->GetGreatWorkObjectType()) continue;
            const auto eGreatWorkObjectType = Definition::Utility::NameToGreatWorkObjectType(
                static_cast<int>(pkGreatWorkInfo->GetGreatWorkObjectTypeHash()));
            if (eGreatWorkObjectTypeFilter == eGreatWorkObjectType) ++iCount;
        }
    }
    return iCount;
}

// Linux XP2 RVA 0x2866480
void Buildings::GetGreatWorks(GameCore::City::GreatWorkListIndexArray& kList,
                              GameCore::GreatWorkObjectTypes eGreatWorkObjectTypeFilter) const {
    const auto& kGreatWorksList = Game::Culture::Get().GetGreatWorks();
    for (const auto& kBuilding : m_aGreatWorkBuildings) {
        for (const auto& kSlot : kBuilding.m_kSlots) {
            const auto& eIndex = kSlot.m_eGreatWorkIndex;
            if (eIndex == GreatWorkListIndex::NO_GREAT_WORK_LIST_ITEM ||
                static_cast<int>(eIndex) >= static_cast<int>(kGreatWorksList.size())) continue;
            const auto eGWType = kGreatWorksList[static_cast<uint>(eIndex)].m_eType;
            if (eGWType == GreatWorkTypes::NO_GREATWORK) continue;
            const auto* pkGreatWorkInfo = Definitions::GetGreatWorkDefinitions().At(static_cast<uint>(eGWType));
            if (!pkGreatWorkInfo || !pkGreatWorkInfo->GetGreatWorkObjectType()) continue;
            const auto eGreatWorkObjectType = Definition::Utility::NameToGreatWorkObjectType(
                static_cast<int>(pkGreatWorkInfo->GetGreatWorkObjectTypeHash()));
            if (eGreatWorkObjectTypeFilter != GreatWorkObjectTypes::NO_GREATWORKOBJECTTYPE &&
                eGreatWorkObjectTypeFilter != eGreatWorkObjectType) continue;
            kList.push_back(eIndex);
        }
    }
}

// Linux XP2 RVA 0x28665c0
int Buildings::GetNumGreatWorkSlots(GameCore::BuildingTypes eBuilding) const {
    for (const auto& row : m_aGreatWorkBuildings)
        if (row.m_eBuilding == eBuilding) return row.m_kSlots.size();
    return 0;
}

// Linux XP2 RVA 0x2866620
GameCore::GreatWorkListIndex Buildings::GetGreatWorkInSlot(GameCore::BuildingTypes eBuilding, int iSlot) const {
    if (iSlot < 0) return GreatWorkListIndex::NO_GREAT_WORK_LIST_ITEM;
    for (const auto& row : m_aGreatWorkBuildings)
        if (row.m_eBuilding == eBuilding)
            return iSlot < static_cast<int>(row.m_kSlots.size()) ? row.m_kSlots[iSlot].m_eGreatWorkIndex : GreatWorkListIndex::NO_GREAT_WORK_LIST_ITEM;
    return GreatWorkListIndex::NO_GREAT_WORK_LIST_ITEM;
}

// Linux XP2 RVA 0x28666b0
GameCore::GreatWorkSlotTypes Buildings::GetGreatWorkSlotType(GameCore::BuildingTypes eBuilding, int iSlot) const {
    if (iSlot < 0) return GreatWorkSlotTypes::NO_GREATWORKSLOT;
    for (const auto& row : m_aGreatWorkBuildings)
        if (row.m_eBuilding == eBuilding)
            return iSlot < static_cast<int>(row.m_kSlots.size()) ? row.m_kSlots[iSlot].m_eSlotType : GreatWorkSlotTypes::NO_GREATWORKSLOT;
    return GreatWorkSlotTypes::NO_GREATWORKSLOT;
}

// Linux XP2 RVA 0x2866740
int Buildings::GetFreeSlot(GameCore::BuildingTypes eBuilding) const {
    for (const auto& row : m_aGreatWorkBuildings) {
        if (row.m_eBuilding != eBuilding) continue;
        for (int i = 0; i < static_cast<int>(row.m_kSlots.size()); ++i)
            if (row.m_kSlots[i].m_eGreatWorkIndex == GreatWorkListIndex::NO_GREAT_WORK_LIST_ITEM) return i;
    }
    return -1;
}

// Linux XP2 RVA 0x28668b0
int Buildings::GetNumFreeSlots(GameCore::GreatWorkSlotTypes slotType) const {
    int count = 0;
    for (const auto& row : m_aGreatWorkBuildings)
        for (const auto& slot : row.m_kSlots)
            if (slot.m_eSlotType == slotType && slot.m_eGreatWorkIndex == GreatWorkListIndex::NO_GREAT_WORK_LIST_ITEM)
                ++count;
    return count;
}

// Linux XP2 RVA 0x2866950
void Buildings::AddGreatWork(GameCore::GreatWorkListIndex iIndex) {
    const auto& kCulture = Game::Culture::Get();
    const auto& greatWorks = Definitions::GetGreatWorkDefinitions();
    for (auto& kBuilding : m_aGreatWorkBuildings) {
        for (auto& kSlot : kBuilding.m_kSlots) {
            if (kSlot.m_eGreatWorkIndex == GreatWorkListIndex::NO_GREAT_WORK_LIST_ITEM) {
                const GreatWorkTypes eGreatWork = kCulture.GetGreatWorks()[static_cast<uint>(iIndex)].m_eType;
                if (kCulture.IsValidObjectForSlot(kSlot.m_eSlotType, Definition::Utility::NameToGreatWorkObjectType(
                        static_cast<int>(greatWorks.At(static_cast<uint>(eGreatWork))->GetGreatWorkObjectTypeHash())))) {
                    kSlot.m_eGreatWorkIndex = iIndex;
                    CheckForThemedBuilding(kBuilding.m_eBuilding);
                    return;
                }
            }
        }
    }
}

// Linux XP2 RVA 0x2866a50
int Buildings::RemoveGreatWork(GameCore::GreatWorkListIndex iIndex) {
    for (auto& row : m_aGreatWorkBuildings) {
        for (int i = 0; i < static_cast<int>(row.m_kSlots.size()); ++i) {
            if (row.m_kSlots[i].m_eGreatWorkIndex != iIndex) continue;
            row.m_kSlots[i].m_eGreatWorkIndex = GreatWorkListIndex::NO_GREAT_WORK_LIST_ITEM;
            return i;
        }
    }
    return -1;
}

// Linux XP2 RVA 0x2866b00
bool Buildings::IsInCity(GameCore::GreatWorkListIndex iIndex) const {
    for (const auto& row : m_aGreatWorkBuildings) {
        for (int i = 0; i < static_cast<int>(row.m_kSlots.size()); ++i)
            if (row.m_kSlots[i].m_eGreatWorkIndex == iIndex) return true;
    }
    return false;
}

// Linux XP2 RVA 0x2866ba0
int Buildings::GetExtraGreatWorkSlotsAnyType(GameCore::BuildingTypes eBuilding) const {
    unsigned total = 0;
    for (const auto& row : m_aExtraGreatWorks)
        if (row.m_eBuilding == eBuilding) total += row.m_iAmount;
    return static_cast<int>(total);
}

// Linux XP2 RVA 0x2866bf0
int Buildings::GetExtraGreatWorkSlots(GameCore::BuildingTypes eBuilding, GameCore::GreatWorkSlotTypes eSlot) const {
    for (const auto& row : m_aExtraGreatWorks)
        if (row.m_eBuilding == eBuilding && row.m_eSlot == eSlot) return row.m_iAmount;
    return 0;
}

// Linux XP2 RVA 0x2864ab0
void Buildings::ChangeExtraGreatWorkSlots(GameCore::BuildingTypes eBuilding, GameCore::GreatWorkSlotTypes eSlot, int iAmount) {
    bool bFound = false;
    for (auto& it : m_aExtraGreatWorks) {
        if (it.m_eBuilding == eBuilding && it.m_eSlot == eSlot) {
            it.m_iAmount += iAmount;
            bFound = true;
            break;
        }
    }
    if (!bFound) {
        ExtraGreatWorkSlots kExtraSlots;
        kExtraSlots.m_eBuilding = eBuilding;
        kExtraSlots.m_eSlot = eSlot;
        kExtraSlots.m_iAmount = iAmount;
        m_aExtraGreatWorks.push_back(kExtraSlots);
    }
    if (iAmount != 0 && HasBuilding(eBuilding)) {
        RemoveGreatWorkSlots(eBuilding);
        AddGreatWorkSlots(eBuilding);
    }
}

// Linux XP2 RVA 0x2866c60
int Buildings::GetYieldFromGreatWorks(GameCore::YieldTypes eYield) const {
    unsigned total = 0;
    for (const auto& row : m_aGreatWorkBuildings) total += GetBuildingYieldFromGreatWorks(eYield, row.m_eBuilding);
    return static_cast<int>(total);
}

// Linux XP2 RVA 0x28671a0
int Buildings::GetTourismFromGreatWorks(bool bReligious) const {
    unsigned total = 0;
    for (const auto& row : m_aGreatWorkBuildings) total += GetBuildingTourismFromGreatWorks(bReligious, row.m_eBuilding);
    return static_cast<int>(total);
}

// Linux XP2 RVA 0x2867670
int Buildings::GetTourismFromWonders() const {
    unsigned total = 0;
    const auto& definitions = Definitions::GetBuildingDefinitions();
    for (int i = 0; i < static_cast<int>(definitions.GetCount()); ++i) {
        const auto* def = definitions.At(i);
        if (HasBuilding(BuildingTypes(i)) && !IsPillaged(BuildingTypes(i)) && def->IsIsWonder())
            total += GetTourismFromOneWonder(BuildingTypes(i));
    }
    return static_cast<int>(total);
}

// Linux XP2 RVA 0x2867710
int Buildings::GetTourismFromOneWonder(GameCore::BuildingTypes eBuilding) const {
    const auto* buildingDef = Definitions::GetBuildingDefinitions().At(static_cast<uint>(eBuilding));
    int iReturnValue = Context::Globals::GetParameters()->TOURISM_BASE_FROM_WONDER();
    const bool bAdvancedTourism = Context::Globals::GetParameters()->TOURISM_ADVANCED_ERA_WONDER();
    if (bAdvancedTourism == true) {
        int iChronologyIndex = 1;
        if (const auto* prereqCivic = buildingDef->GetPrereqCivicReference()) {
            iChronologyIndex = prereqCivic->GetEraReference()->GetChronologyIndex();
        } else if (const auto* prereqTech = buildingDef->GetPrereqTechReference()) {
            iChronologyIndex = prereqTech->GetEraReference()->GetChronologyIndex();
        }
        const auto& kEras = Definitions::GetEraDefinitions();
        const auto& kPlayer = Context::Globals::GetPlayer(GetCity().GetOwner());
        const int iPlayerChronologyIndex = kEras.At(static_cast<uint>(kPlayer.GetEra()))->GetChronologyIndex();
        if (iPlayerChronologyIndex > iChronologyIndex)
            iReturnValue += iPlayerChronologyIndex - iChronologyIndex;
        if (GetCity().GetCulture().GetWonderTourismModifier() != 100)
            iReturnValue = GetCity().GetCulture().GetWonderTourismModifier() * iReturnValue / 100;
    }
    return iReturnValue;
}

// Linux XP2 RVA 0x2867840
void Buildings::RecordTourismFromGreatWorks() {
    auto& kPlayerCulture = Context::Globals::EditPlayer(m_pCity->GetOwner()).EditCulture();
    for (auto& kBuilding : m_aGreatWorkBuildings) {
        const int iTourism = GetBuildingTourismFromGreatWorks(true, kBuilding.m_eBuilding) +
                             GetBuildingTourismFromGreatWorks(false, kBuilding.m_eBuilding);
        if (iTourism > 0)
            kPlayerCulture.AddTourismAtPlot(GetBuildingLocation(kBuilding.m_eBuilding), iTourism);
    }
}

// Linux XP2 RVA 0x28678f0
void Buildings::RecordTourismFromWonders() {
    auto& kPlayerCulture = Context::Globals::EditPlayer(m_pCity->GetOwner()).EditCulture();
    const auto& kBuildings = Definitions::GetBuildingDefinitions();
    for (int iI = 0; iI < static_cast<int>(kBuildings.GetCount()); ++iI) {
        const auto* buildingDef = kBuildings.At(iI);
        const auto eBuilding = static_cast<BuildingTypes>(iI);
        if (!HasBuilding(eBuilding) || IsPillaged(eBuilding) || !buildingDef->IsIsWonder()) continue;
        int iTourism = Context::Globals::GetParameters()->TOURISM_BASE_FROM_WONDER();
        if (Context::Globals::GetParameters()->TOURISM_ADVANCED_ERA_WONDER() == true) {
            int iEraIndex = 1;
            if (const auto* civic = buildingDef->GetPrereqCivicReference())
                iEraIndex = civic->GetEraReference()->GetChronologyIndex();
            else if (const auto* tech = buildingDef->GetPrereqTechReference())
                iEraIndex = tech->GetEraReference()->GetChronologyIndex();
            const auto& eras = Definitions::GetEraDefinitions();
            const auto& player = Context::Globals::GetPlayer(GetCity().GetOwner());
            const int iPlayerEraIndex = eras.At(static_cast<uint>(player.GetEra()))->GetChronologyIndex();
            if (iPlayerEraIndex > iEraIndex) iTourism += iPlayerEraIndex - iEraIndex;
            if (GetCity().GetCulture().GetWonderTourismModifier() != 100)
                iTourism = GetCity().GetCulture().GetWonderTourismModifier() * iTourism / 100;
        }
        kPlayerCulture.AddTourismAtPlot(GetBuildingLocation(eBuilding), iTourism);
    }
}

// Linux XP2 RVA 0x2867ae0
bool Buildings::IsBuildingThemedCorrectly(GameCore::BuildingTypes eBuilding) const {
    const auto* buildingInfo = Definitions::GetBuildingDefinitions().Find(static_cast<uint>(eBuilding));
    if (buildingInfo) {
        const auto eAutoThemedBuilding = Context::Globals::GetPlayer(GetCity().GetOwner()).GetCulture().GetAutoThemedBuilding();
        if (eAutoThemedBuilding != BuildingTypes::NO_BUILDING && eBuilding == eAutoThemedBuilding) {
            for (const auto& kBuilding : m_aGreatWorkBuildings) {
                if (kBuilding.m_eBuilding != eBuilding) continue;
                for (const auto& kSlot : kBuilding.m_kSlots)
                    if (kSlot.m_eGreatWorkIndex == GreatWorkListIndex::NO_GREAT_WORK_LIST_ITEM) return false;
                return true;
            }
        }

        const auto& kBuildingGreatWorkInfo = buildingInfo->GetGreatWorkCollection();
        const int iRequiredSlots = buildingInfo->IsIsWonder()
            ? Context::Globals::GetPlayer(GetCity().GetOwner()).GetCulture().GetAutoThemedWondersWithXSlots()
            : Context::Globals::GetPlayer(GetCity().GetOwner()).GetCulture().GetAutoThemedBuildingsWithXSlots();
        int iBuildingSlots = GetExtraGreatWorkSlotsAnyType(eBuilding);
        for (auto it = kBuildingGreatWorkInfo.begin(); it != kBuildingGreatWorkInfo.end(); ++it)
            iBuildingSlots += (*it)->GetNumSlots();
        if (iBuildingSlots >= iRequiredSlots) {
            for (const auto& kBuilding : m_aGreatWorkBuildings) {
                if (kBuilding.m_eBuilding != eBuilding) continue;
                for (const auto& kSlot : kBuilding.m_kSlots)
                    if (kSlot.m_eGreatWorkIndex == GreatWorkListIndex::NO_GREAT_WORK_LIST_ITEM) return false;
                return true;
            }
        }

        if (kBuildingGreatWorkInfo.GetCount() == 0) return false;
        if (kBuildingGreatWorkInfo.GetCount() > 1) return false;
        if (kBuildingGreatWorkInfo.At(0)->GetThemingTourismMultiplier() <= 0 &&
            kBuildingGreatWorkInfo.At(0)->GetThemingYieldMultiplier() <= 0) return false;

        eastl::vector<GameCore::GreatWorkListIndex, eastl::allocator> aWorks;
        for (const auto& kBuilding : m_aGreatWorkBuildings) {
            if (kBuilding.m_eBuilding != eBuilding) continue;
            for (const auto& kSlot : kBuilding.m_kSlots) {
                if (kSlot.m_eGreatWorkIndex == GreatWorkListIndex::NO_GREAT_WORK_LIST_ITEM) return false;
                aWorks.push_back(kSlot.m_eGreatWorkIndex);
            }
        }

        const auto& greatWorks = Definitions::GetGreatWorkDefinitions();
        const auto& gwList = Game::Culture::Get().GetGreatWorks();
        if (kBuildingGreatWorkInfo.At(0)->IsThemingUniquePerson()) {
            for (int jJ = 0; jJ < static_cast<int>(aWorks.size()) - 1; ++jJ) {
                const auto eWorkTypeToAvoid = gwList[static_cast<uint>(aWorks[jJ])].m_eType;
                if (eWorkTypeToAvoid != GreatWorkTypes::NO_GREATWORK) {
                    const char* szNameToAvoid = greatWorks.At(static_cast<uint>(eWorkTypeToAvoid))->GetGreatPersonIndividualType();
                    if (szNameToAvoid) {
                        for (int iI = jJ + 1; iI < static_cast<int>(aWorks.size()); ++iI) {
                            const auto eWorkType = gwList[static_cast<uint>(aWorks[iI])].m_eType;
                            if (eWorkType != GreatWorkTypes::NO_GREATWORK) {
                                const char* szName = greatWorks.At(static_cast<uint>(eWorkType))->GetGreatPersonIndividualType();
                                if (szName) {
                                    if (std::strcmp(szNameToAvoid, szName) == 0) return false;
                                }
                            }
                        }
                    }
                }
            }
        }
        if (kBuildingGreatWorkInfo.At(0)->IsThemingUniqueCivs()) {
            for (int i = 0; i < static_cast<int>(aWorks.size()) - 1; ++i) {
                const auto player = gwList[static_cast<uint>(aWorks[i])].m_ePlayer;
                for (int j = i + 1; j < static_cast<int>(aWorks.size()); ++j) {
                    const auto otherPlayer = gwList[static_cast<uint>(aWorks[j])].m_ePlayer;
                    if (otherPlayer != PlayerTypes::NO_PLAYER && player == otherPlayer) return false;
                }
            }
        }
        // XP2 assumes a themed building has at least one filled slot and valid work definitions.
        if (kBuildingGreatWorkInfo.At(0)->IsThemingSameObjectType()) {
            if (gwList[uint(aWorks[0])].m_eType != GreatWorkTypes::NO_GREATWORK) {
                const auto eObjectToMatch = GreatWorkObjectTypes(
                    greatWorks.At(uint(gwList[uint(aWorks[0])].m_eType))->GetGreatWorkObjectReference()->GetCollectionIndex());
                for (int iI = 1; iI < static_cast<int>(aWorks.size()); ++iI) {
                    if (gwList[uint(aWorks[iI])].m_eType == GreatWorkTypes::NO_GREATWORK ||
                        eObjectToMatch != GreatWorkObjectTypes(greatWorks.At(uint(gwList[uint(aWorks[iI])].m_eType))
                            ->GetGreatWorkObjectReference()->GetCollectionIndex()))
                        return false;
                }
            }
        }
        if (kBuildingGreatWorkInfo.At(0)->IsThemingSameEras()) {
            const auto eEraToMatch = greatWorks.At(uint(gwList[uint(aWorks[0])].m_eType))->GetEraReference()
                ? EraTypes(greatWorks.At(uint(gwList[uint(aWorks[0])].m_eType))->GetEraReference()->GetCollectionIndex())
                : EraTypes(-1);
            for (int iI = 1; iI < static_cast<int>(aWorks.size()); ++iI) {
                const auto eMatchingEra = gwList[uint(aWorks[iI])].m_eType == GreatWorkTypes::NO_GREATWORK ||
                        greatWorks.At(uint(gwList[uint(aWorks[iI])].m_eType))->GetEraReference()
                    ? EraTypes(greatWorks.At(uint(gwList[uint(aWorks[iI])].m_eType))->GetEraReference()->GetCollectionIndex())
                    : EraTypes(-1);
                if (eEraToMatch == EraTypes(-1) || eEraToMatch != eMatchingEra) return false;
            }
        }
    }
    return true;
}

// Linux XP2 RVA 0x2866300
void Buildings::CheckForThemedBuilding(GameCore::BuildingTypes eBuilding) const {
    if (!IsBuildingThemedCorrectly(eBuilding)) return;
    auto& signal = Context::Globals::GetGame()->GetSignals().OnBuildingThemed;
    const auto cityID = GetCity().GetComponentID();
    auto* city = CManager::EditCity(cityID);
    signal.Dispatch(city, eBuilding);
}

// Linux XP2 RVA 0x2866cd0
int Buildings::GetBuildingYieldFromGreatWorks(GameCore::YieldTypes eYield,
                                               GameCore::BuildingTypes eBuilding) const {
    int iReturnValue = 0;
    const auto& greatWorks = Definitions::GetGreatWorkDefinitions();
    for (const auto& kBuilding : m_aGreatWorkBuildings) {
        if (kBuilding.m_eBuilding != eBuilding) continue;
        eastl::vector<uint, eastl::allocator> aCreatorNameHashes;
        for (const auto& kSlot : kBuilding.m_kSlots) {
            int iThisSlotValue = 0;
            if (kSlot.m_eGreatWorkIndex == GreatWorkListIndex::NO_GREAT_WORK_LIST_ITEM) continue;
            const auto& kCulture = Game::Culture::Get();
            const auto eGWType = kCulture.GetGreatWorks()[static_cast<uint>(kSlot.m_eGreatWorkIndex)].m_eType;
            if (eGWType == GreatWorkTypes::NO_GREATWORK) continue;
            const auto* pGWRef = greatWorks.At(static_cast<uint>(eGWType));
            const auto eObject = Definition::Utility::NameToGreatWorkObjectType(
                static_cast<int>(pGWRef->GetGreatWorkObjectTypeHash()));
            for (const auto* pYieldChangeInfo : pGWRef->GetYieldChanges()) {
                if (!pYieldChangeInfo) continue;
                const auto* pYield = pYieldChangeInfo->GetYieldReference();
                if (!pYield || pYield->GetCollectionIndex() != static_cast<uint>(eYield)) continue;
                const auto objectIndex = static_cast<int>(pGWRef->GetGreatWorkObjectReference()->GetCollectionIndex());
                const bool bStandardObject = objectIndex == static_cast<int>(GREATWORKOBJECT_RELIC) ||
                    objectIndex == static_cast<int>(GREATWORKOBJECT_ARTIFACT) ||
                    objectIndex == static_cast<int>(GREATWORKOBJECT_WRITING) ||
                    objectIndex == static_cast<int>(GREATWORKOBJECT_MUSIC) ||
                    objectIndex == static_cast<int>(GREATWORKOBJECT_HERO) ||
                    objectIndex == static_cast<int>(GREATWORKOBJECT_PRODUCT);
                if (bStandardObject || IsBuildingThemedCorrectly(eBuilding)) {
                    iThisSlotValue += pYieldChangeInfo->GetYieldChange();
                } else if (const char* pszName = pGWRef->GetGreatPersonIndividualType()) {
                    uint uiCreatorHash = Utilities::MakeHash(pszName);
                    if (eastl::find(aCreatorNameHashes.begin(), aCreatorNameHashes.end(), uiCreatorHash)
                        != aCreatorNameHashes.end()) {
                        const auto* const buildingInfo = Definitions::GetBuildingDefinitions().At(static_cast<uint>(eBuilding));
                        if (buildingInfo && buildingInfo->GetGreatWorkCollection().GetCount()) {
                            const auto& info = buildingInfo->GetGreatWorkCollection();
                            iThisSlotValue += info.At(0)->GetNonUniquePersonYield();
                        }
                    } else {
                        iThisSlotValue += pYieldChangeInfo->GetYieldChange();
                        aCreatorNameHashes.push_back(uiCreatorHash);
                    }
                }
            }
            iThisSlotValue += GetCity().GetCulture().GetGreatWorkYieldChange(eObject, eYield);
            const int iModifier = GetCity().GetCulture().GetGreatWorkYieldModifier(eObject, eYield);
            if (iModifier != 100) iThisSlotValue = iModifier * iThisSlotValue / 100;
            iReturnValue += iThisSlotValue;
        }

        int iThemingModifier = 100;
        if (IsBuildingThemedCorrectly(eBuilding)) {
            const auto* const buildingInfo = Definitions::GetBuildingDefinitions().Find(static_cast<uint>(eBuilding));
            if (buildingInfo) {
                const auto& info = buildingInfo->GetGreatWorkCollection();
                int iDefinitionModifier = 0;
                for (auto it = info.begin(); it != info.end(); ++it)
                    iDefinitionModifier += (*it)->GetThemingYieldMultiplier();
                const int iPlayerReplacement = Context::Globals::GetPlayer(GetCity().GetOwner()).GetCulture().GetAllGreatWorksYieldReplacement();
                if (iDefinitionModifier >= iPlayerReplacement) iThemingModifier += iDefinitionModifier;
                else iThemingModifier += iPlayerReplacement;
            }
        }
        if (iThemingModifier != 100) iReturnValue = iThemingModifier * iReturnValue / 100;
    }
    return iReturnValue;
}

// Linux XP2 RVA 0x2867210
int Buildings::GetBuildingTourismFromGreatWorks(bool bReligious,
                                                 GameCore::BuildingTypes eBuilding) const {
    int iReturnValue = 0;
    const auto& greatWorks = Definitions::GetGreatWorkDefinitions();
    for (const auto& kBuilding : m_aGreatWorkBuildings) {
        if (kBuilding.m_eBuilding != eBuilding) continue;
        eastl::vector<uint, eastl::allocator> aCreatorNameHashes;
        for (const auto& kSlot : kBuilding.m_kSlots) {
            if (kSlot.m_eGreatWorkIndex == GreatWorkListIndex::NO_GREAT_WORK_LIST_ITEM) continue;
            const auto& kCulture = Game::Culture::Get();
            const auto& kPlayerCulture = Context::Globals::GetPlayer(GetCity().GetOwner()).GetCulture();
            const auto eGWType = kCulture.GetGreatWorks()[static_cast<uint>(kSlot.m_eGreatWorkIndex)].m_eType;
            if (eGWType == GreatWorkTypes::NO_GREATWORK) continue;
            const auto* pGWRef = greatWorks.At(static_cast<uint>(eGWType));
            const auto eObjectType = static_cast<GreatWorkObjectTypes>(
                pGWRef->GetGreatWorkObjectReference()->GetCollectionIndex());
            int iTourism = 0;
            if (kPlayerCulture.GetGreatWorkObjectNoTourism(eObjectType)) continue;
            if (eObjectType == GREATWORKOBJECT_RELIC ||
                eObjectType == GREATWORKOBJECT_ARTIFACT || eObjectType == GREATWORKOBJECT_WRITING ||
                eObjectType == GREATWORKOBJECT_MUSIC || eObjectType == GREATWORKOBJECT_HERO ||
                eObjectType == GREATWORKOBJECT_PRODUCT || IsBuildingThemedCorrectly(eBuilding)) {
                iTourism = pGWRef->GetTourism();
            } else if (const char* pszName = pGWRef->GetGreatPersonIndividualType()) {
                uint uiCreatorHash = Utilities::MakeHash(pszName);
                if (eastl::find(aCreatorNameHashes.begin(), aCreatorNameHashes.end(), uiCreatorHash)
                    != aCreatorNameHashes.end()) {
                    const auto* const buildingInfo = Definitions::GetBuildingDefinitions().At(static_cast<uint>(eBuilding));
                    if (buildingInfo && buildingInfo->GetGreatWorkCollection().GetCount()) {
                        const auto& info = buildingInfo->GetGreatWorkCollection();
                        iTourism = info.At(0)->GetNonUniquePersonTourism();
                    }
                } else {
                    aCreatorNameHashes.push_back(uiCreatorHash);
                    iTourism = pGWRef->GetTourism();
                }
            }
            const bool bReligiousObject = Rules::Cities::Get().IsGreatWorkReligious(eGWType);
            if (bReligious != bReligiousObject) continue;
            int iModifier = GetCity().GetCulture().GetGreatWorkTourismModifier(eObjectType);
            const int iPlayerModifier = kPlayerCulture.GetGreatWorkObjectTourismModifier(eObjectType);
            if (iPlayerModifier != 0) iModifier += iPlayerModifier;
            if (IsBuildingThemedCorrectly(eBuilding)) {
                const auto* const buildingInfo = Definitions::GetBuildingDefinitions().Find(static_cast<uint>(eBuilding));
                if (buildingInfo) {
                    const auto& info = buildingInfo->GetGreatWorkCollection();
                    int iDefinitionModifier = 0;
                    for (auto it = info.begin(); it != info.end(); ++it)
                        iDefinitionModifier += (*it)->GetThemingTourismMultiplier();
                    const int iPlayerReplacement = kPlayerCulture.GetAllGreatWorksTourismReplacement();
                    if (iDefinitionModifier >= iPlayerReplacement) iModifier += iDefinitionModifier;
                    else iModifier += iPlayerReplacement;
                }
            }
            if (bReligious) iModifier += GetCity().GetCulture().GetReligiousTourismModifier() - 100;
            if (iModifier != 100) iTourism = iModifier * iTourism / 100;
            iReturnValue += iTourism;
        }
    }
    return iReturnValue;
}

// Linux XP2 RVA 0x2868220
bool Buildings::HasGovernmentTierBuilding(uint32_t iTier) const {
    const auto& kBuildings = Definitions::GetBuildingDefinitions();
    for (int iI = 0; iI < static_cast<int>(kBuildings.GetCount()); ++iI) {
        if (!HasBuilding(static_cast<BuildingTypes>(iI))) continue;
        const auto buildingInfo = Definitions::GetBuildingDefinitions().Find(iI);
        if (!buildingInfo) continue;
        if (buildingInfo->GetGovernmentTierRequirement() &&
            iTier == Utilities::MakeHash(buildingInfo->GetGovernmentTierRequirement())) return true;
    }
    return false;
}

// Linux XP2 RVA 0x28682c0
AutoVariableString Buildings::toString() const {
    AutoVariableString text;
    text += "m_aiBuildingLoc=";
    text << m_aiBuildingLoc;
    text += ", m_abPillaged=";
    text << m_abPillaged;
    text += ", m_aeEraCreated=";
    text << m_aeEraCreated;
    text += ", m_aYieldModifiers=";
    text << m_aYieldModifiers;
    text += ", m_aYieldChanges=";
    text << m_aYieldChanges;
    text += ", m_aYieldChangesCityStates=";
    text << m_aYieldChangesCityStates;
    return text;
}

// Linux XP2 RVA 0x2865970
::Types::Vector<GameCore::City::BuildingYieldModifier, ::Types::LinearAlloc::Default<1, 0> >::const_iterator Buildings::FindYieldChange(GameCore::BuildingTypes eBuilding, GameCore::YieldTypes eYield) const {
    m_aYieldChanges.end();
    auto it = m_aYieldChanges.begin();
    for (; it != m_aYieldChanges.end(); ++it) {
        if (it->m_eBuilding == eBuilding && it->m_eYield == eYield) return it;
        const auto& cities = Context::Globals::GetPlayer(GetCity().GetOwner()).GetCities();
        if (cities.GetBuildBuilding(it->m_eBuilding) == eBuilding && it->m_eYield == eYield) return it;
    }
    return it;
}

// Linux XP2 RVA 0x2865680
::Types::Vector<GameCore::City::BuildingYieldModifier, ::Types::LinearAlloc::Default<1, 0> >::iterator Buildings::FindUpdateChange(GameCore::BuildingTypes eBuilding, GameCore::YieldTypes eYield) {
    m_aYieldChanges.end();
    auto it = m_aYieldChanges.begin();
    for (; it != m_aYieldChanges.end(); ++it) {
        if (it->m_eBuilding == eBuilding && it->m_eYield == eYield) return it;
        const auto& cities = Context::Globals::GetPlayer(GetCity().GetOwner()).GetCities();
        if (cities.GetBuildBuilding(it->m_eBuilding) == eBuilding && it->m_eYield == eYield) return it;
    }
    return it;
}

// Linux XP2 RVA 0x2865710
void Buildings::RemoveYieldChange(GameCore::BuildingTypes eBuilding, GameCore::YieldTypes eYield) {
    const auto it = FindUpdateChange(eBuilding, eYield);
    if (it == m_aYieldChanges.end()) return;
    if (m_aYieldChanges.size() == 1) m_aYieldChanges.clear();
    else {
        const auto last = m_aYieldChanges.back();
        const auto building = last.m_eBuilding;
        const auto yield = last.m_eYield;
        const int modifier = last.m_iModifier;
        it->m_eBuilding = building;
        it->m_eYield = yield;
        it->m_iModifier = modifier;
        m_aYieldChanges.pop_back();
    }
}

// Linux XP2 RVA 0x2865d50
::Types::Vector<GameCore::City::BuildingYieldModifier, ::Types::LinearAlloc::Default<1, 0> >::const_iterator Buildings::FindYieldChangeCityStates(GameCore::BuildingTypes eBuilding, GameCore::YieldTypes eYield) const {
    m_aYieldChangesCityStates.end();
    auto it = m_aYieldChangesCityStates.begin();
    for (; it != m_aYieldChangesCityStates.end(); ++it) {
        if (it->m_eBuilding == eBuilding && it->m_eYield == eYield) return it;
        const auto& cities = Context::Globals::GetPlayer(GetCity().GetOwner()).GetCities();
        if (cities.GetBuildBuilding(it->m_eBuilding) == eBuilding && it->m_eYield == eYield) return it;
    }
    return it;
}

// Linux XP2 RVA 0x2865c10
::Types::Vector<GameCore::City::BuildingYieldModifier, ::Types::LinearAlloc::Default<1, 0> >::iterator Buildings::FindUpdateChangeCityStates(GameCore::BuildingTypes eBuilding, GameCore::YieldTypes eYield) {
    m_aYieldChangesCityStates.end();
    auto it = m_aYieldChangesCityStates.begin();
    for (; it != m_aYieldChangesCityStates.end(); ++it) {
        if (it->m_eBuilding == eBuilding && it->m_eYield == eYield) return it;
        const auto& cities = Context::Globals::GetPlayer(GetCity().GetOwner()).GetCities();
        if (cities.GetBuildBuilding(it->m_eBuilding) == eBuilding && it->m_eYield == eYield) return it;
    }
    return it;
}

// Linux XP2 RVA 0x2865ca0
void Buildings::RemoveYieldChangeCityStates(GameCore::BuildingTypes eBuilding, GameCore::YieldTypes eYield) {
    const auto it = FindUpdateChangeCityStates(eBuilding, eYield);
    if (it == m_aYieldChangesCityStates.end()) return;
    if (m_aYieldChangesCityStates.size() == 1) m_aYieldChangesCityStates.clear();
    else {
        const auto last = m_aYieldChangesCityStates.back();
        const auto building = last.m_eBuilding;
        const auto yield = last.m_eYield;
        const int modifier = last.m_iModifier;
        it->m_eBuilding = building;
        it->m_eYield = yield;
        it->m_iModifier = modifier;
        m_aYieldChangesCityStates.pop_back();
    }
}

// Linux XP2 RVA 0x28640c0
void Buildings::AddGreatWorkSlots(GameCore::BuildingTypes eBuilding) {
    const auto buildingInfo = Definitions::GetBuildingDefinitions().At(static_cast<uint>(eBuilding));
    if (!buildingInfo) return;
    const auto& kGreatWorks = buildingInfo->GetGreatWorkCollection();
    if (kGreatWorks.GetCount() == 0 && GetExtraGreatWorkSlotsAnyType(eBuilding) <= 0) return;

    GreatWorkBuilding kBuilding;
    kBuilding.m_eBuilding = eBuilding;
    for (uint jJ = 0; jJ < kGreatWorks.GetCount(); ++jJ) {
        GreatWorkSlot kSlot;
        const auto* pWork = kGreatWorks.At(jJ);
        const auto eSlot = Definition::Utility::NameToGreatWorkSlotType(
            static_cast<int>(pWork->GetGreatWorkSlotTypeHash()));
        if (eSlot != GreatWorkSlotTypes::NO_GREATWORKSLOT) {
            for (int iI = 0; iI < pWork->GetNumSlots(); ++iI) {
                kSlot.m_eSlotType = eSlot;
                kSlot.m_eGreatWorkIndex = GreatWorkListIndex::NO_GREAT_WORK_LIST_ITEM;
                kBuilding.m_kSlots.push_back(kSlot);
            }
        }
    }
    for (const auto& kExtraGreatWorkSlots : m_aExtraGreatWorks) {
        if (kExtraGreatWorkSlots.m_eBuilding != eBuilding) continue;
        GreatWorkSlot kSlot;
        for (int iI = 0; iI < kExtraGreatWorkSlots.m_iAmount; ++iI) {
            kSlot.m_eSlotType = kExtraGreatWorkSlots.m_eSlot;
            kSlot.m_eGreatWorkIndex = GreatWorkListIndex::NO_GREAT_WORK_LIST_ITEM;
            kBuilding.m_kSlots.push_back(kSlot);
        }
    }
    m_aGreatWorkBuildings.push_back(kBuilding);
}

// Linux XP2 RVA 0x2864470
void Buildings::RemoveGreatWorkSlots(GameCore::BuildingTypes eBuilding) {
    auto previous = m_aGreatWorkBuildings;
    m_aGreatWorkBuildings.clear();
    for (auto row : previous)
        if (row.m_eBuilding != eBuilding) m_aGreatWorkBuildings.push_back(row);
}

// Linux XP2 RVA 0x28683a0
bool Buildings::HasGreatWorkInTile(GameCore::GreatPersonIndividualTypes eGreatPerson,
                                   GameCore::PlotCoord kCoord) const {
    const auto& greatWorks = Definitions::GetGreatWorkDefinitions();
    const auto& individuals = Definitions::GetGreatPersonIndividualDefinitions();
    const auto& kCulture = Game::Culture::Get();
    const int iPlotIndex = Context::Globals::GetMap()->GetPlotIndex(kCoord);
    for (const auto& kBuilding : m_aGreatWorkBuildings) {
        if (GetBuildingLocation(kBuilding.m_eBuilding) != iPlotIndex) continue;
        for (const auto& kSlot : kBuilding.m_kSlots) {
            if (kSlot.m_eGreatWorkIndex == GreatWorkListIndex::NO_GREAT_WORK_LIST_ITEM) continue;
            const auto eGWType = kCulture.GetGreatWorks()[static_cast<uint>(kSlot.m_eGreatWorkIndex)].m_eType;
            const auto* pGWRef = greatWorks.At(static_cast<uint>(eGWType));
            if (!pGWRef) continue;
            if (!pGWRef->GetGreatPersonIndividualType()) continue;
            const auto* pIndividual = individuals.Find(
                Utilities::MakeHash(pGWRef->GetGreatPersonIndividualType()));
            if (pIndividual && pIndividual->GetCollectionIndex() == static_cast<uint>(eGreatPerson)) return true;
        }
    }
    return false;
}

// Linux XP2 RVA 0x2868500
int Buildings::GetBuildingMaintenance(GameCore::BuildingTypes eBuilding) const {
    int iReturnValue = 0;
    const auto& kBuildings = Definitions::GetBuildingDefinitions();
    const auto buildingInfo = kBuildings.Find(static_cast<uint>(eBuilding));
    if (buildingInfo) {
        if (HasBuilding(static_cast<BuildingTypes>(buildingInfo->GetCollectionIndex())) &&
            !IsPillaged(static_cast<BuildingTypes>(buildingInfo->GetCollectionIndex()))) {
            const Definition::Building_XP2* const buildingDefXp2 =
                Definitions::GetBuilding_XP2Definitions().Find(buildingInfo->GetBuildingTypeHash());
            if (buildingDefXp2 && buildingDefXp2->GetCostMultiplierPerTile() > 0 &&
                buildingDefXp2->GetCostMultiplierPerSeaLevel() > 0) {
                iReturnValue = Game::Climate::Manager::Get().GetFloodBarrierCostMultiplier(
                    &GetCity(), buildingDefXp2->GetCostMultiplierPerTile(), buildingDefXp2->GetCostMultiplierPerSeaLevel());
            } else {
                iReturnValue = buildingInfo->GetMaintenance();
            }
        }
    }
    return iReturnValue;
}

// Linux XP2 RVA 0x28686b0
void Buildings::SetBuildingNameOverride(GameCore::BuildingTypes eBuilding, Localization::String NameLocString) {
    if (eBuilding == BuildingTypes::NO_BUILDING) return;
    for (auto it = m_aBuildingNameOverrides.rbegin(); it != m_aBuildingNameOverrides.rend(); it++) {
        if ((*it).m_eBuilding != eBuilding) continue;
        if (NameLocString.IsEmpty()) m_aBuildingNameOverrides.erase(it);
        else (*it).m_sNameLocString = NameLocString;
        return;
    }
    BuildingName row;
    row.m_eBuilding = eBuilding;
    row.m_sNameLocString = NameLocString;
    m_aBuildingNameOverrides.push_back(row);
}

} // namespace GameCore::City

// Linux XP2 RVA 0x2868800
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::City::BuildingYieldModifier & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}

// Linux XP2 RVA 0x2868850
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::City::Buildings & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}

namespace GameCore::City {

GreatWorkBuilding::GreatWorkBuilding() {
    m_eBuilding = BuildingTypes::NO_BUILDING;
}

GameCore::City::GreatWorkBuilding& GreatWorkBuilding::operator=(const GameCore::City::GreatWorkBuilding& rhs) {
    m_eBuilding = rhs.m_eBuilding;
    m_kSlots = rhs.m_kSlots;
    return *this;
}

} // namespace GameCore::City
