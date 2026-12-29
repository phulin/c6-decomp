#pragma once

#include "Reconstruction/inc/Libraries.hpp"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameCore::Cache::City::EventStream {

enum class Type : uint { STREAM_TYPE = static_cast<uint>(-466546561), };

} // namespace GameCore::Cache::City::EventStream

namespace GameCore::Cache::City::EventStream {

enum class Command : int { INVALID = 0, CREATE = 1, DESTROY = 2, UPDATE = 3, };

} // namespace GameCore::Cache::City::EventStream

#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Ai_CityBuild.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_CulturalIdentity.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Culture.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Districts.h"

#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Gold.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Growth.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Power.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Religion.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Trade.h"

namespace GameCore::Cache::City::EventStream {

class Entry {
    class Common;
    class Growth;
    class CityAi;
    class Culture;
    class Gold;
    class Religion;
    class Districts;
    class Trade;
    class CulturalIdentity;
    class Power;
    class Common {
    public:
        GameCore::Cache::City::EventStream::Command m_eCommand;
        GameCore::Cache::City::Instance::Values m_kValues;
        // XP2 declaration 0x2717f10
        Common();
    };
    class Growth {
    public:
        GameCore::Cache::City::EventStream::Command m_eCommand;
        GameCore::Cache::City::Growth::Values m_kValues;
        // XP2 declaration 0x2717f20
        Growth();
    };
    class CityAi {
    public:
        GameCore::Cache::City::EventStream::Command m_eCommand;
        GameCore::Cache::AI::CityBuild::Values m_kValues;
        // XP2 declaration 0x2717fa0
        CityAi();
    };
    class Culture {
    public:
        GameCore::Cache::City::EventStream::Command m_eCommand;
        GameCore::Cache::City::Culture::Values m_kValues;
        // XP2 declaration 0x2717f30
        Culture();
    };
    class Gold {
    public:
        GameCore::Cache::City::EventStream::Command m_eCommand;
        GameCore::Cache::City::Gold::Values m_kValues;
        // XP2 declaration 0x2717f40
        Gold();
    };
    class Religion {
    public:
        GameCore::Cache::City::EventStream::Command m_eCommand;
        GameCore::Cache::City::Religion::Values m_kValues;
        // XP2 declaration 0x2717f50
        Religion();
    };
    class Districts {
    public:
        GameCore::Cache::City::EventStream::Command m_eCommand;
        GameCore::Cache::City::Districts::Values m_kValues;
        // XP2 declaration 0x2717f60
        Districts();
    };
    class Trade {
    public:
        GameCore::Cache::City::EventStream::Command m_eCommand;
        GameCore::Cache::City::Trade::Values m_kValues;
        // XP2 declaration 0x2717f70
        Trade();
    };
    class CulturalIdentity {
    public:
        GameCore::Cache::City::EventStream::Command m_eCommand;
        GameCore::Cache::City::CulturalIdentity::Values m_kValues;
        // XP2 declaration 0x2717f80
        CulturalIdentity();
    };
    class Power {
    public:
        GameCore::Cache::City::EventStream::Command m_eCommand;
        GameCore::Cache::City::Power::Values m_kValues;
        // XP2 declaration 0x2717f90
        Power();
    };
public:
    GameCore::Cache::City::EventStream::Entry::Common m_kCommon;
    GameCore::Cache::City::EventStream::Entry::Growth m_kGrowth;
    GameCore::Cache::City::EventStream::Entry::Culture m_kCulture;
    GameCore::Cache::City::EventStream::Entry::Gold m_kGold;
    GameCore::Cache::City::EventStream::Entry::Religion m_kReligion;
    GameCore::Cache::City::EventStream::Entry::Districts m_kDistricts;
    GameCore::Cache::City::EventStream::Entry::Trade m_kTrade;
    GameCore::Cache::City::EventStream::Entry::CulturalIdentity m_kCulturalIdentity;
    GameCore::Cache::City::EventStream::Entry::Power m_kPower;
    GameCore::Cache::City::EventStream::Entry::CityAi m_kCityAi;
    ::Data::TypedVariantMap m_kProperties;
};

} // namespace GameCore::Cache::City::EventStream

namespace Data { class TypedVariantMap; }
namespace GameCore::City { class Instance; }
namespace GameCore::Events { struct CacheEventData; }
namespace GameCore::Events { struct EventData1; }
namespace GameCore::Player { class ComponentID; }

#include "Civ6/Src/GameCore/Core/Cache/Cache_System_EventStream_IComponentManager.h"

namespace GameCore::Cache::City::EventStream {

class Manager : public GameCore::Cache::System::EventStream::IComponentManager {
public:
    // XP2 declaration 0x2716a60
    static uint Add(GameCore::Cache::City::EventStream::Command eCommand, const GameCore::City::Instance * pkCity, bool bChildObjects);
    // XP2 declaration 0x2716c10
    static void Process(uint uiID);
    // XP2 declaration 0x2716c70
    static void Destroy(uint uiID);
    // XP2 declaration 0x2716c80
    static void Clear();
    // XP2 declaration 0x2715d30
    static void Initialize();
    // XP2 declaration 0x2716990
    static void Uninitialize();
    // XP2 declaration 0x27169b0
    virtual const char * GetName() const;
    // XP2 declaration 0x27169c0
    virtual void GetStatus(GameCore::Cache::System::EventStream::EntryStatusList & kList) const;
protected:
    // XP2 declaration 0x2717590
    static void PublishDestroy(uint hEvent, const GameCore::Player::ComponentID & kID);
    // XP2 declaration 0x2715d80
    static void RegisterEvents();
    // XP2 declaration 0x27169a0
    static void UnregisterEvents();
    // XP2 declaration 0x2716d90
    static void OnCityAddedToMap(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x2716df0
    static void OnCityRemovedFromMap(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x2716dc0
    static void OnCityFocusChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x2716e30
    static void OnCityNameChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x2716e60
    static void OnCityPropertyChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x2716e00
    static void OnCityWorkerChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x2716e90
    static void OnCityPopulationChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x2716f20
    static void OnCityMadePurchase(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x2716f50
    static void OnCityYieldModifiersChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x2716c90
    static void OnBuildingChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x2716d00
    static void OnBuildingAddedToMap(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x2716ec0
    static void OnReligionChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x2716ef0
    static void OnReligionFollowersChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x2716f80
    static void OnImprovementChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x2717020
    static void OnDistrictChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x2717580
    static void OnPlayerTurnEnd(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x2717090
    static void OnCapitalCityChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x27170c0
    static void OnCityCommandStarted(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x27170f0
    static void OnTradeRouteActivityChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x2717140
    static void OnWarDeclared(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x2717160
    static void OnPeaceMade(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x2717180
    static void OnResearchCompleted(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x2717190
    static void OnPolicyChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x27171d0
    static void OnGreatPersonActivated(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x27171f0
    static void OnAiAdvisorUpdated(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x2717200
    static void OnGoodyHutReward(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x2717240
    static void OnCityOccupationChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x2717280
    static void OnPlayerResourceChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x27172c0
    static void OnCityTransfered(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x2717320
    static void OnGovernorAssigned(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x27173a0
    static void OnGovernorChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x27173b0
    static void OnGovernorPromoted(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x2717360
    static void OnGovernorEstablished(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x27173c0
    static void OnCityLoyaltyChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x2717400
    static void OnCulturalIdentityConversionOutcomeChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x2717440
    static void OnCulturalIdentityPerturnFromModifiersChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x2717480
    static void OnPlayerAgeChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x2717490
    static void OnPlayerDarkAgeChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x27174a0
    static void OnEmergencyUpdate(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x27174b0
    static void OnRandomEvent(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x27174d0
    static void OnCityPowerChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x2717500
    static void OnGreatWorkChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x2716ce0
    static void OnCityCacheUpdate(const GameCore::Events::CacheEventData & kEvent);
};

} // namespace GameCore::Cache::City::EventStream

namespace GameCore::Cache::City::EventStream {

// Linux XP2 RVA 0x2717f10
inline Entry::Common::Common() : m_eCommand{} {}

// Linux XP2 RVA 0x2717f20
inline Entry::Growth::Growth() : m_eCommand{} {}

// Linux XP2 RVA 0x2717f30
inline Entry::Culture::Culture() : m_eCommand{} {}

// Linux XP2 RVA 0x2717f40
inline Entry::Gold::Gold() : m_eCommand{} {}

// Linux XP2 RVA 0x2717f50
inline Entry::Religion::Religion() : m_eCommand{} {}

// Linux XP2 RVA 0x2717f60
inline Entry::Districts::Districts() : m_eCommand{} {}

// Linux XP2 RVA 0x2717f70
inline Entry::Trade::Trade() : m_eCommand{} {}

// Linux XP2 RVA 0x2717f80
inline Entry::CulturalIdentity::CulturalIdentity() : m_eCommand{} {}

// Linux XP2 RVA 0x2717f90
inline Entry::Power::Power() : m_eCommand{} {}

// Linux XP2 RVA 0x2717fa0
inline Entry::CityAi::CityAi() : m_eCommand{} {}

} // namespace GameCore::Cache::City::EventStream
