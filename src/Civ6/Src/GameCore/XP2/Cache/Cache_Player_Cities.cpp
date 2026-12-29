#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Cities.h"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.inl"
#include "Reconstruction/inc/GameCore/Cache/Map/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/Core/Common/City_IInstance.h"
#include "Reconstruction/inc/GameCore/Player/Functions.hpp"
#include "Reconstruction/inc/GameCore/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_EventStream.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.h"
#include "Civ6/Src/GameCore/Shared/Utilities_Queue.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "Reconstruction/inc/GameCore/Cache/Context/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Cache/ReflectedIDContainer.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_BuildQueue_EventStream.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Buildings_EventStream.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Citizens_EventStream.h"
#include "Civ6/Src/GameCore/Core/Cache/Cache_Map_Instance.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.h"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Visibility_Manager.h"
#include "Civ6/Src/GameCore/Shared/Utilities.h"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/CityOperations/City_Operations_Build.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Power.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Resources.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/Shared/SharedParameters.h"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.h"
#include "CivTech/Libs/Types/Types_BlockAllocator.h"
#include "CivTech/Libs/Types/Types_Pair.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Ai_CityBuild.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Buildings.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWork.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWorkObjectType.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Reconstruction/inc/GameCore/Types/Functions.hpp"
#include "Reconstruction/inc/Localization/String.hpp"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_CulturalIdentity.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Districts.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Growth.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Power.h"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.parts/BuildQueue.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/City_CInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Citizens.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Combat.h"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.parts/CulturalIdentity.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Culture.parts/Culture.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Gold.h"
#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_BaseHandler.h"
#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_Request.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Placement.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_MapComponentIDVector.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Player_Reflection.h"
#include "Reconstruction/src/Platform/Memory.hpp"

namespace GameCore::Cache::Player {

// Linux XP2 RVA 0x27c8fe0
Cities::Cities(GameCore::Cache::Player::Instance * pkParent)
    : m_pkParent(pkParent) {}

// Linux XP2 RVA 0x27c90a0
void Cities::Uninitialize() {
    m_kCities.Clear();
}

// Linux XP2 RVA 0x27c9300
GameCore::Cache::City::Instance * Cities::Find(GameCore::IDType id) const {
    return m_kCities.Find(id);
}

Cities::~Cities() = default;
}

namespace GameCore::Cache::Player {

// Linux XP2 RVA 0x27c9420
GameCore::Cache::City::Instance * Cities::GetFirstRangedAttackCity() const {
    const auto firstRangedAttackCityID = GameCore::Context::Globals::GetPlayer(m_pkParent->GetID()).GetCities().GetFirstRangedAttackCityID();
    if (firstRangedAttackCityID != static_cast<GameCore::IDType>(-1)) return Find(firstRangedAttackCityID);
    return nullptr;
}

// Linux XP2 RVA 0x27c93a0
GameCore::Cache::City::Instance * Cities::GetNextCapturedCity() const {
    const auto nextCapturedCityID = GameCore::Context::Globals::GetPlayer(m_pkParent->GetID()).GetCities().GetNextCapturedCityID();
    if (nextCapturedCityID != static_cast<GameCore::IDType>(-1)) return Find(nextCapturedCityID);
    return nullptr;
}

// Linux XP2 RVA 0x27c93e0
GameCore::Cache::City::Instance * Cities::GetNextRebelledCity() const {
    const auto nextRebelledCityID = GameCore::Context::Globals::GetPlayer(m_pkParent->GetID()).GetCities().GetNextRebelledCityID();
    if (nextRebelledCityID != static_cast<GameCore::IDType>(-1)) return Find(nextRebelledCityID);
    return nullptr;
}

// Linux XP2 RVA 0x27c9310
GameCore::Cache::City::Instance * Cities::GetCapitalCity() const {
    auto end = End();
    auto begin = Begin();
    while (begin != end) {
        if ((begin.operator->())->IsCapital()) return &(*begin);
        ++begin;
    }
    return nullptr;
}

// Linux XP2 RVA 0x27c91c0
void Cities::Update(const GameCore::Cache::City::EventStream::Entry & kEventEntry, bool bUpdateChildObjects) {
    if (kEventEntry.m_kCommon.m_eCommand != static_cast<GameCore::Cache::City::EventStream::Command>(3)) {
        if (kEventEntry.m_kCommon.m_eCommand != static_cast<GameCore::Cache::City::EventStream::Command>(2)) {
            if (kEventEntry.m_kCommon.m_eCommand == static_cast<GameCore::Cache::City::EventStream::Command>(1)) {
                m_kCities.AddAt(kEventEntry.m_kCommon.m_kValues.m_kConstants.m_id)->Update(kEventEntry, bUpdateChildObjects);
                GameCore::Cache::Context::EditMap().Update(kEventEntry);
                return;
            }
            return;
        }
        m_kCities.Remove(kEventEntry.m_kCommon.m_kValues.m_kConstants.m_id);
        GameCore::Cache::Context::EditMap().Update(kEventEntry);
        return;
    }
    auto* value = m_kCities.Find(kEventEntry.m_kCommon.m_kValues.m_kConstants.m_id);
    if (value) value->Update(kEventEntry, bUpdateChildObjects);
    GameCore::Cache::Context::EditMap().Update(kEventEntry);
}

// Linux XP2 RVA 0x27c90b0
void Cities::Update(const GameCore::Player::Cities * pkPlayerCities, bool bUpdateChildObjects, bool bSyncCheck) {
    for (int i2 = 0; i2 < m_kCities.GetLastIndex(); ++i2) {
        auto* atIndex = m_kCities.GetAtIndex(i2);
        if (atIndex) {
            const auto iD = atIndex->GetID();
            if (!pkPlayerCities->Find(iD)) m_kCities.Remove(iD);
        }
    }
    for (auto& pkPlayerCitie : *pkPlayerCities) {
        auto* addAt = m_kCities.AddAt(pkPlayerCitie.GetID());
        addAt->Update(&pkPlayerCitie, bUpdateChildObjects, bSyncCheck);
    }
}

// Linux XP2 RVA 0x27c9240
void Cities::Update(const GameCore::Cache::CityBuildings::EventStream::Entry & kEventEntry, bool bUpdateChildObjects) {
    auto* value = m_kCities.Find(kEventEntry.m_id);
    if (value) value->Update(kEventEntry, bUpdateChildObjects);
}

// Linux XP2 RVA 0x27c9280
void Cities::Update(const GameCore::Cache::CityBuildQueue::EventStream::Entry & kEventEntry, bool bUpdateChildObjects) {
    auto* value = m_kCities.Find(kEventEntry.m_id);
    if (value) value->Update(kEventEntry, bUpdateChildObjects);
}

// Linux XP2 RVA 0x27c92c0
void Cities::Update(const GameCore::Cache::CityCitizens::EventStream::Entry & kEventEntry, bool bUpdateChildObjects) {
    auto* value = m_kCities.Find(kEventEntry.m_id);
    if (value) value->Update(kEventEntry, bUpdateChildObjects);
}

// Linux XP2 RVA 0x27c9460
const GameCore::Cache::City::Instance * Cities::FindClosest(const GameCore::PlotCoord kFromLocation, int * piDistance) const {
    const auto& map = GameCore::Cache::Map::GetInstance();
    if (map.IsPlot(kFromLocation)) {
        const GameCore::Cache::City::Instance* closest = nullptr;
        int closestDistance = 2147483647;
        for (auto it = Begin(); it != End(); ++it) {
            const auto& city = *it;
            const int distance = map.GetPlotDistance(kFromLocation, city.GetLocation());
            if (distance < closestDistance) {
                closestDistance = distance;
                closest = &city;
            }
        }
        if (piDistance) *piDistance = closestDistance;
        return closest;
    }
    if (piDistance) *piDistance = 2147483647;
    return nullptr;
}

// Linux XP2 RVA 0x27c9590
bool Cities::IsCityWithinRange(const GameCore::PlotCoord kFromLocation, int iRange) const {
    const auto& map = GameCore::Cache::Map::GetInstance();
    if (map.IsPlot(kFromLocation)) {
        for (auto it = Begin(); it != End(); ++it) {
            if (map.GetPlotDistance(kFromLocation, (*it).GetLocation()) <= iRange) return true;
        }
    }
    return false;
}

// Linux XP2 RVA 0x27c9000
void Cities::Initialize(const GameCore::Player::Cities* pkSource, bool bInitializeChildObjects) {
    const auto itEnd = pkSource->End();
    for (auto it = pkSource->Begin(); it != itEnd; ++it) {
        const auto& kCity = *it;
        m_kCities.AddAt(kCity.GetID())->Initialize(&kCity, bInitializeChildObjects);
    }
}

} // namespace GameCore::Cache::Player
