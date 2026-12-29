#include "Reconstruction/inc/Libraries.hpp"

#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.h"

namespace GameCore::Cache {

using NameAllocator = ::String::PaletteAllocator<1024, ::Platform::StaticHeapAllocator<5, 0> >;

} // namespace GameCore::Cache

namespace GameCore::Cache {

using NameMap = eastl::map<unsigned int, const char *, eastl::less<unsigned int>, eastl::allocator>;

} // namespace GameCore::Cache

namespace GameCore::Cache::System::EventStream { class IComponentManager; }

namespace GameCore::Cache {

using ComponentManagerList = std::list<std::unique_ptr<GameCore::Cache::System::EventStream::IComponentManager, std::default_delete<GameCore::Cache::System::EventStream::IComponentManager> >, std::allocator<std::unique_ptr<GameCore::Cache::System::EventStream::IComponentManager, std::default_delete<GameCore::Cache::System::EventStream::IComponentManager> > > >;

} // namespace GameCore::Cache

namespace GameCore::Cache::System::EventStream { class IComponentManager; }

namespace GameCore::Cache {

using ComponentManagerPtr = std::unique_ptr<GameCore::Cache::System::EventStream::IComponentManager, std::default_delete<GameCore::Cache::System::EventStream::IComponentManager> >;

} // namespace GameCore::Cache

namespace GameCore::Cache { struct Entry; }

namespace GameCore::Cache {

using HandlerMap = eastl::hash_map<unsigned int, eastl::vector<GameCore::Cache::Entry, eastl::allocator>, eastl::hash<unsigned int>, eastl::equal_to<unsigned int>, eastl::allocator, false>;

} // namespace GameCore::Cache

namespace GameCore::Cache { struct Entry; }

namespace GameCore::Cache {

using EntryArray = eastl::vector<GameCore::Cache::Entry, eastl::allocator>;

} // namespace GameCore::Cache

#include "Reconstruction/src/String/Buffer.inl"
#include "Civ6/Src/GameCore/Core/Cache/Cache_Game_EconomicManager_EventStream.h"
#include "Civ6/Src/GameCore/Core/Cache/Cache_Game_HeroesManager_EventStream.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Ability_EventStream.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_Climate_EventStream.h"
#include "Civ6/Src/GameCore/Shared/XP2/Cache/XP2_Cache_Map_Terrain_EventStream.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Emergency_EventStream.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Governors_EventStream.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Improvements_EventStream.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_WMDs_EventStream.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Archaeology_EventStream.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Trade_EventStream.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Experience_EventStream.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_RockBand_EventStream.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_GreatPerson_EventStream.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_EventStream.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Ai_EventStream.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Diplomacy_EventStream.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Treasury_EventStream.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Trade_EventStream.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Stats_EventStream.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Resources_EventStream.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Techs_EventStream.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Religion_EventStream.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_InfluenceMap_EventStream.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Influence_EventStream.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_GreatPeoplePoints_EventStream.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_EventStream.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Culture_EventStream.h"
#include "Civ6/Src/GameCore/Core/Cache/Cache_Map_EventStream.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_ObjectPairingManager_EventStream.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_Eras_EventStream.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_History_Manager_EventStream.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_VictoryManager_EventStream.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_Religion_EventStream.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_Fallout_Manager_EventStream.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_NationalParks_EventStream.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_GreatPeople_EventStream.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_EventStream.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_District_EventStream.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_EventStream.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Citizens_EventStream.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_BuildQueue_EventStream.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Buildings_EventStream.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Ai_GrandStrategic_EventStream.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Reconstruction/inc/GameCore/Interfaces/ILoggingManager1.hpp"
#include "Reconstruction/inc/GameCore/Cache/Game/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_Instance.h"
#include "Reconstruction/inc/GameCore/Interfaces/ILogFile1.hpp"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/FastDelegate1.inl"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/FastDelegate3.inl"
#include <EASTL/hash_map.h>
#include <EASTL/map.h>
#include <EASTL/vector.h>
#include <cstring>
#include <list>
#include <utility>

#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Dispatcher.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Dispatcher.parts/Entry.hpp"
#include "Civ6/Src/GameCore/Core/Cache/Cache_System_EventStream_IComponentManager.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Events.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.parts/StaticHeapAllocator.inl"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/SiteEvaluator.h"
#include "Civ6/Src/GameCore/XP2/Common/Emergency_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Continent.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Types.h"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Node.h"
#include "Civ6/Src/GameCore/Shared/Reflection_BaseInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Route.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Graph.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.parts/CoreComponentContainer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantValue.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantMap.inl"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Manager.parts/Manager.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Parameters.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Configuration.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/EngineUtilityAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Logging.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/EditGame.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/ScriptSystem.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAssignment.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAccess.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDEquality.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDFromPointer.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDNotEqual.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "Reconstruction/src/GameCore/PlotCoordDefault.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordXY.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordOperations.inl"
#include "CivTech/Libs/Types/Types_BaseMath.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Reconstruction/src/String/TempT.inl"
#include "CivTech/Libs/Types/Types_Array.parts/ArrayWrapper.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/BufferVector.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Default.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/FixedBuffer.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorLifetime.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorAt.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorCapacity.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/ArrayVariant.auto.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.auto.inl"
#include "Civ6/Src/GameCore/Core/Cache/Cache_BarbarianTribe_Manager.inl"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.h"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Reconstruction/inc/GameCore/Map/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Manager.h"
#include "Reconstruction/inc/GameCore/Cache/Context/Functions.hpp"
#include "Reconstruction/src/GameCore/Interfaces/IEngineUtility1.hpp"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Cache_EventStreamNodePolicy.h"
#include "Civ6/Src/GameCore/Core/Cache/Cache_Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Cache/Cache_Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Cities.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_CityOperation.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_TeleportTo.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Dispatcher.parts/Entry.auto.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Culture.parts/Culture.auto.inl"
#include "Civ6/Src/GameCore/Core/Cache/Cache_Game_EconomicManager.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_Gossip_Manager.h"
#include "EASTL/list.h"
#include "Civ6/Src/GameCore/Core/Cache/Cache_Game_HeroesManager.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_Instance.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_Techs.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Techs.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Globals.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Events.parts/CacheEventStreamID.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Events.parts/EventData.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Events.parts/EventData1.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_EconomicManager.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_EconomicManager.parts/PlayerIndustry.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_EconomicManager.parts/ResourceMonopolySummary.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_FalloutManager.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_FalloutManager.parts/NuclearReactors.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_GameEras_Reflection.parts/PlayerChoices1.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_GameEras_Reflection.parts/PlayerScores1.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_GameEras_Reflection.parts/PlayerThresholds1.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Interfaces.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_GameComponentID.parts/NationalParkID.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/CityID.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/DistrictID.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/UnitID.auto.inl"
#include "Reconstruction/auto/GameCore/Utilities/Functions.inl"
#include "Reconstruction/auto/Data/TypedVariantMap.inl"

namespace Platform {
char * strcpy(char * destination, const char * source);
int strcmp(const char * left, const char * right);
}

namespace String {
static char * Copy(char * destination, const char * source);
static int Compare(const char * left, const char * right);

static char * Copy(char * destination, const char * source) {
    return Platform::strcpy(destination, source);
}

static int Compare(const char * left, const char * right) {
    return Platform::strcmp(left, right);
}
}

namespace GameCore::Cache {

using ComponentManagerPtr = std::unique_ptr<System::EventStream::IComponentManager>;
static std::list<ComponentManagerPtr> ms_kComponentManagers;
eastl::map<unsigned int, const char *> ms_mKeyToName;
String::PaletteAllocator<1024u, Platform::StaticHeapAllocator<5, 0>> ms_kNameBufferAllocator;
static bool ms_bEventStreamCacheUpdatesEnabled = true;
static eastl::hash_map<unsigned int, eastl::vector<Entry>> ms_mHandlers;

// Linux XP2 RVA 0x2723650
static void GetEventData(const Data::TypedVariantMap & parameters, Events::EventData1 & data) {
    for (auto iterator = parameters.Begin(); iterator != parameters.End(); ++iterator) {
        const unsigned int key = (*iterator).first;
        switch (key) {
        case 0xa1e5a149:
            data.hSubType = static_cast<unsigned int>((*iterator).second.GetValue());
            break;
        case 0xd6fcf3e4:
            if ((*iterator).second.GetType() == Data::VariantValueType::dvt_Float)
                data.fData1 = static_cast<float>((*iterator).second.GetValue());
            else
                data.iData1 = static_cast<int>((*iterator).second.GetValue());
            break;
        case 0xa1fbc372:
            if ((*iterator).second.GetType() == Data::VariantValueType::dvt_Float)
                data.fData2 = static_cast<float>((*iterator).second.GetValue());
            else
                data.iData2 = static_cast<int>((*iterator).second.GetValue());
            break;
        case 0xc4d568d1:
            if ((*iterator).second.GetType() == Data::VariantValueType::dvt_char8 && (*iterator).second.GetElementCount())
                data.pszMessage = static_cast<const char *>((*iterator).second.GetValue());
            break;
        case 0x8c468e3c:
            data.kLocation = *(*iterator).second.GetValue().GetAs<GameCore::PlotCoord>();
            break;
        case 0x53777b05:
            data.kLocation.x = static_cast<int>((*iterator).second.GetValue());
            break;
        case 0x4a6c4a44:
            data.kLocation.y = static_cast<int>((*iterator).second.GetValue());
            break;
        case 0xf0548bb7: {
            const auto * source = (*iterator).second.GetValue().GetAs<GameCore::Player::UnitID>();
            data.kUnit1.ComponentID::Set(source->GetOwner(), source->GetID());
            break;
        }
        case 0x8753bb21: {
            const auto * source = (*iterator).second.GetValue().GetAs<GameCore::Player::UnitID>();
            data.kUnit2.ComponentID::Set(source->GetOwner(), source->GetID());
            break;
        }
        case 0x23739f42: {
            const auto * source = (*iterator).second.GetValue().GetAs<GameCore::Player::CityID>();
            data.kCity1.ComponentID::Set(source->GetOwner(), source->GetID());
            break;
        }
        case 0x5474afd4: {
            const auto * source = (*iterator).second.GetValue().GetAs<GameCore::Player::CityID>();
            data.kCity2.ComponentID::Set(source->GetOwner(), source->GetID());
            break;
        }
        case 0xf343dc5a: {
            const auto * source = (*iterator).second.GetValue().GetAs<GameCore::Player::DistrictID>();
            data.kDistrict1.ComponentID::Set(source->GetOwner(), source->GetID());
            break;
        }
        case 0x8444eccc: {
            const auto * source = (*iterator).second.GetValue().GetAs<GameCore::Player::DistrictID>();
            data.kDistrict2.ComponentID::Set(source->GetOwner(), source->GetID());
            break;
        }
        case 0xd6ee6f87:
            data.kUnit1.SetOwner(static_cast<GameCore::PlayerTypes>(static_cast<int>((*iterator).second.GetValue())));
            break;
        case 0x1a446f19:
            data.kUnit2.SetOwner(static_cast<GameCore::PlayerTypes>(static_cast<int>((*iterator).second.GetValue())));
            break;
        case 0x438a2440:
            data.kUnit1.SetID(static_cast<unsigned int>((*iterator).second.GetValue()));
            break;
        case 0xfb364325:
            data.kUnit2.SetID(static_cast<unsigned int>((*iterator).second.GetValue()));
            break;
        case 0x3fefdf17:
            data.kCity1.SetOwner(static_cast<GameCore::PlayerTypes>(static_cast<int>((*iterator).second.GetValue())));
            break;
        case 0xf345df89:
            data.kCity2.SetOwner(static_cast<GameCore::PlayerTypes>(static_cast<int>((*iterator).second.GetValue())));
            break;
        case 0x7b21f796:
            data.kCity1.SetID(static_cast<unsigned int>((*iterator).second.GetValue()));
            break;
        case 0xc39d90f3:
            data.kCity2.SetID(static_cast<unsigned int>((*iterator).second.GetValue()));
            break;
        case 0x65677463:
            data.kDistrict1.SetOwner(static_cast<GameCore::PlayerTypes>(static_cast<int>((*iterator).second.GetValue())));
            break;
        case 0xa9cd74fd:
            data.kDistrict2.SetOwner(static_cast<GameCore::PlayerTypes>(static_cast<int>((*iterator).second.GetValue())));
            break;
        case 0x949929e4:
            data.kDistrict1.SetID(static_cast<unsigned int>((*iterator).second.GetValue()));
            break;
        case 0x2c254e81:
            data.kDistrict2.SetID(static_cast<unsigned int>((*iterator).second.GetValue()));
            break;
        case 0x064207e2: {
            const auto * source = (*iterator).second.GetValue().GetAs<GameCore::Player::ComponentID>();
            data.kComponentID1.Set(source->GetOwner(), source->GetID());
            data.kComponentID1.SetType(GameCore::Player::ComponentID::IMPROVEMENT);
            break;
        }
        case 0x82dc566d:
            data.kComponentID1.SetOwner(static_cast<GameCore::PlayerTypes>(static_cast<int>((*iterator).second.GetValue())));
            data.kComponentID1.SetType(GameCore::Player::ComponentID::IMPROVEMENT);
            break;
        case 0x4a1faafb:
            data.kComponentID1.SetID(static_cast<unsigned int>((*iterator).second.GetValue()));
            data.kComponentID1.SetType(GameCore::Player::ComponentID::IMPROVEMENT);
            break;
        }
    }
}

// Linux XP2 RVA 0x27231f0
void Dispatcher::RegisterEntryType(unsigned int hType, const char * pszName) {
    if (!pszName || !*pszName) return;

    const auto found = ms_mKeyToName.find(hType);
    if (found == ms_mKeyToName.end()) {
        const unsigned int length = String::Length(pszName);
        char * name = static_cast<char *>(ms_kNameBufferAllocator.Alloc(length + 1, 1));
        if (!name) return;

        String::Copy(name, pszName);
        ms_mKeyToName[hType] = name;
    } else {
        String::Compare(pszName, (*found).second);
    }
}

// Linux XP2 RVA 0x27232f0
void Dispatcher::RegisterEntryType(const char * pszName) {
    if (pszName && *pszName) RegisterEntryType(GameCore::Utilities::MakeHash(pszName), pszName);
}

// Linux XP2 RVA 0x2723320
const char * Dispatcher::GetEntryTypeName(unsigned int uiType) {
    eastl::map<unsigned int, const char *>::const_iterator found = ms_mKeyToName.find(uiType);
    if (found != ms_mKeyToName.end()) return (*found).second;
    return "";
}

// Linux XP2 RVA 0x27233a0
void Dispatcher::Register(GameCore::Cache::System::EventStream::IComponentManager * pkComponentManager) {
    ms_kComponentManagers.push_back(ComponentManagerPtr(pkComponentManager));
}

// Linux XP2 RVA 0x2723400
void Dispatcher::Register(unsigned int hEvent, Dispatcher::SendEventHandler kSendEventHandler, Dispatcher::CacheEventHandler kCacheEventHandler) {
    const auto found = ms_mHandlers.find(hEvent);
    if (found != ms_mHandlers.end()) {
        (*found).second.push_back(Entry(kSendEventHandler, kCacheEventHandler));
    } else {
        using Entries = eastl::vector<Entry>;
        using HandlerPair = eastl::pair<const unsigned int, Entries>;
        const auto inserted = ms_mHandlers.insert(static_cast<const HandlerPair&>(
            HandlerPair(static_cast<const unsigned int&>(hEvent), static_cast<const Entries&>(Entries()))));
        inserted.first->second.push_back(Entry(kSendEventHandler, kCacheEventHandler));
    }
}

// Linux XP2 RVA 0x2723550
void Dispatcher::Send(unsigned int hEvent, const ::Data::TypedVariantMap * pkEventVariantMap) {
    if (!AreUpdatesEnabled()) return;

    const auto found = ms_mHandlers.find(hEvent);
    if (found != ms_mHandlers.end()) {
        Events::EventData1 data;
        if (pkEventVariantMap) GetEventData(*pkEventVariantMap, data);

        auto & entries = (*found).second;
        for (auto entry = entries.begin(); entry != entries.end(); ++entry) {
            if (!entry->m_kSendHandler.empty())
                entry->m_kSendHandler(hEvent, &data, pkEventVariantMap);
        }
    }
}

// Linux XP2 RVA 0x2723640
bool Dispatcher::AreUpdatesEnabled() {
    return ms_bEventStreamCacheUpdatesEnabled;
}

// Linux XP2 RVA 0x2723e40
void Dispatcher::Receive(const GameCore::Events::CacheEventData & kEvent) {
    const auto found = ms_mHandlers.find(kEvent.hType);
    if (found != ms_mHandlers.end()) {
        auto & entries = (*found).second;
        for (auto entry = entries.begin(); entry != entries.end(); ++entry) {
            if (!entry->m_kCacheHandler.empty()) entry->m_kCacheHandler(kEvent);
        }
    }
}

// Linux XP2 RVA 0x2723ef0
bool Dispatcher::EnableUpdates(bool bState) {
    return std::exchange(ms_bEventStreamCacheUpdatesEnabled, bState);
}

static unsigned ms_uiMaxIdleReserveBytes = 32768;

// Linux XP2 RVA 0x2723f00
unsigned int Dispatcher::GetMaxIdleReserveBytes() {
    return ms_uiMaxIdleReserveBytes;
}

// Linux XP2 RVA 0x2723f10
void Dispatcher::SetMaxIdleReserveBytes(unsigned int bytes) {
    ms_uiMaxIdleReserveBytes = bytes;
}

// Linux XP2 RVA 0x2723f20
unsigned int Dispatcher::GetMaxIdleReserveEntries(unsigned int entrySize) {
    const unsigned bytes = GetMaxIdleReserveBytes();
    return entrySize && bytes ? bytes / entrySize : 0;
}

} // namespace GameCore::Cache

// Linux XP2 RVA 0x2723fe0
void GameCore::Cache::Dispatcher::DoProfile() { LogStatus(); }

namespace GameCore::Cache {

// Linux XP2 RVA 0x2723f40
void Dispatcher::LogStatus() {
    auto* log = GetLogFile();
    if (!log || !log->IsEnabled()) return;
    log->Message("Turn: %d", Game::GetInstance().GetCurrentGameTurn());
    for (auto& manager : ms_kComponentManagers) manager->LogStatus();
}

} // namespace GameCore::Cache

namespace GameCore::Cache {

// Linux XP2 RVA 0x2723fc0
Interfaces::ILogFile1* Dispatcher::GetLogFile() {
    return GameCore::Context::Globals::GetLogging()->GetLogFile(0x81646182u);
}

// Linux XP2 RVA 0x27230d0
void Dispatcher::Uninitialize() {
    ms_bEventStreamCacheUpdatesEnabled = false;
    AiGrandStrategic::EventStream::Manager::Uninitialize();
    CityBuildings::EventStream::Manager::Uninitialize();
    CityBuildQueue::EventStream::Manager::Uninitialize();
    CityCitizens::EventStream::Manager::Uninitialize();
    City::EventStream::Manager::Uninitialize();
    District::EventStream::Manager::Uninitialize();
    Game::EventStream::Manager::Uninitialize();
    GameGreatPeople::EventStream::Manager::Uninitialize();
    GameNationalParks::EventStream::Manager::Uninitialize();
    Game::Fallout::EventStream::Manager::Uninitialize();
    GameReligion::EventStream::Manager::Uninitialize();
    GameVictory::EventStream::Manager::Uninitialize();
    GameHistoryManager::EventStream::Manager::Uninitialize();
    GameEras::EventStream::Manager::Uninitialize();
    ObjectPairing::EventStream::Manager::Uninitialize();
    Map::EventStream::Manager::Uninitialize();
    PlayerCulture::EventStream::Manager::Uninitialize();
    Player::EventStream::Manager::Uninitialize();
    PlayerGreatPeoplePoints::EventStream::Manager::Uninitialize();
    PlayerInfluence::EventStream::Manager::Uninitialize();
    PlayerInfluenceMap::EventStream::Manager::Uninitialize();
    PlayerReligion::EventStream::Manager::Uninitialize();
    PlayerTechs::EventStream::Manager::Uninitialize();
    PlayerResources::EventStream::Manager::Uninitialize();
    PlayerStats::EventStream::Manager::Uninitialize();
    PlayerTrade::EventStream::Manager::Uninitialize();
    PlayerTreasury::EventStream::Manager::Uninitialize();
    PlayerDiplomacy::EventStream::Manager::Uninitialize();
    PlayerAi::EventStream::Manager::Uninitialize();
    Unit::EventStream::Manager::Uninitialize();
    UnitGreatPerson::EventStream::Manager::Uninitialize();
    UnitRockBand::EventStream::Manager::Uninitialize();
    UnitExperience::EventStream::Manager::Uninitialize();
    UnitTrade::EventStream::Manager::Uninitialize();
    UnitArchaeology::EventStream::Manager::Uninitialize();
    PlayerWMDs::EventStream::Manager::Uninitialize();
    PlayerImprovements::EventStream::Manager::Uninitialize();
    PlayerGovernors::EventStream::Manager::Uninitialize();
    Emergency::EventStream::Manager::Uninitialize();
    Map::Terrain::EventStream::Manager::Uninitialize();
    Game::Climate::EventStream::Manager::Uninitialize();
    UnitAbility::EventStream::Manager::Uninitialize();
    GameHeroesManager::EventStream::Manager::Uninitialize();
    Game::Economic::EventStream::Manager::Uninitialize();
    ms_mHandlers.clear();
    ms_kComponentManagers.clear();
    ms_mKeyToName.clear();
    ms_kNameBufferAllocator.Release();
}

} // namespace GameCore::Cache

#ifdef _MSC_VER
void GameCore::Cache::Dispatcher::CachingEventPlaybackComplete() {
    for (auto& manager : ms_kComponentManagers) manager->CachingEventPlaybackComplete();
}
#endif

#ifdef _MSC_VER

#include "Civ6/Src/GameCore/Core/Cache/Cache_Game_EconomicManager_EventStream.h"
#include "Civ6/Src/GameCore/Core/Cache/Cache_Game_HeroesManager_EventStream.h"
namespace GameCore::Cache {
void Dispatcher::Initialize() {
    auto* logging = GameCore::Context::Globals::GetLogging();
    logging->SetLogFileName(0x81646182u, L"CacheDispatcher.csv", 0, nullptr);
    logging->SetTypeEnabled(0x81646182u, logging->IsEnabled(0x949cdc80u));
    Uninitialize();
    AiGrandStrategic::EventStream::Manager::Initialize();
    CityBuildings::EventStream::Manager::Initialize();
    CityBuildQueue::EventStream::Manager::Initialize();
    CityCitizens::EventStream::Manager::Initialize();
    City::EventStream::Manager::Initialize();
    District::EventStream::Manager::Initialize();
    Game::EventStream::Manager::Initialize();
    GameGreatPeople::EventStream::Manager::Initialize();
    GameNationalParks::EventStream::Manager::Initialize();
    Game::Fallout::EventStream::Manager::Initialize();
    GameReligion::EventStream::Manager::Initialize();
    GameVictory::EventStream::Manager::Initialize();
    GameHistoryManager::EventStream::Manager::Initialize();
    GameEras::EventStream::Manager::Initialize();
    ObjectPairing::EventStream::Manager::Initialize();
    Map::EventStream::Manager::Initialize();
    PlayerCulture::EventStream::Manager::Initialize();
    Player::EventStream::Manager::Initialize();
    PlayerGreatPeoplePoints::EventStream::Manager::Initialize();
    PlayerInfluence::EventStream::Manager::Initialize();
    PlayerInfluenceMap::EventStream::Manager::Initialize();
    PlayerReligion::EventStream::Manager::Initialize();
    PlayerTechs::EventStream::Manager::Initialize();
    PlayerResources::EventStream::Manager::Initialize();
    PlayerStats::EventStream::Manager::Initialize();
    PlayerTrade::EventStream::Manager::Initialize();
    PlayerTreasury::EventStream::Manager::Initialize();
    PlayerDiplomacy::EventStream::Manager::Initialize();
    PlayerAi::EventStream::Manager::Initialize();
    Unit::EventStream::Manager::Initialize();
    UnitGreatPerson::EventStream::Manager::Initialize();
    UnitRockBand::EventStream::Manager::Initialize();
    UnitExperience::EventStream::Manager::Initialize();
    UnitTrade::EventStream::Manager::Initialize();
    UnitArchaeology::EventStream::Manager::Initialize();
    PlayerWMDs::EventStream::Manager::Initialize();
    PlayerImprovements::EventStream::Manager::Initialize();
    PlayerGovernors::EventStream::Manager::Initialize();
    Emergency::EventStream::Manager::Initialize();
    Map::Terrain::EventStream::Manager::Initialize();
    Game::Climate::EventStream::Manager::Initialize();
    UnitAbility::EventStream::Manager::Initialize();
    GameHeroesManager::EventStream::Manager::Initialize();
    Game::Economic::EventStream::Manager::Initialize();
    ms_bEventStreamCacheUpdatesEnabled = true;
}

} // namespace GameCore::Cache
#endif
