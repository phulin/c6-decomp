#pragma once

#if 0 // XP2 scaffold
// GameCore::Cache::City::EventStream::Entry
namespace GameCore::Cache::City::EventStream {
class Entry {
public:
    // XP2 declaration 0x2717e00
    Entry();
    // XP2 declaration 0x2719130
    ~Entry();
private:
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
public:
    GameCore::Cache::City::EventStream::Entry::Common m_kCommon;  // offset 0x0
    GameCore::Cache::City::EventStream::Entry::Growth m_kGrowth;  // offset 0xa0
    GameCore::Cache::City::EventStream::Entry::Culture m_kCulture;  // offset 0x140
    GameCore::Cache::City::EventStream::Entry::Gold m_kGold;  // offset 0x15c
    GameCore::Cache::City::EventStream::Entry::Religion m_kReligion;  // offset 0x168
    GameCore::Cache::City::EventStream::Entry::Districts m_kDistricts;  // offset 0x1c8
    GameCore::Cache::City::EventStream::Entry::Trade m_kTrade;  // offset 0x1d8
    GameCore::Cache::City::EventStream::Entry::CulturalIdentity m_kCulturalIdentity;  // offset 0x2a0
    GameCore::Cache::City::EventStream::Entry::Power m_kPower;  // offset 0x388
    GameCore::Cache::City::EventStream::Entry::CityAi m_kCityAi;  // offset 0x420
    Data::TypedVariantMap m_kProperties;  // offset 0x4d8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::City::EventStream::Entry::CityAi
namespace GameCore::Cache::City::EventStream {
class Entry::CityAi {
public:
    // XP2 declaration 0x2717fb0
    ~CityAi();
    // XP2 declaration 0x2717fa0
    CityAi();
    GameCore::Cache::City::EventStream::Command m_eCommand;  // offset 0x0
    GameCore::Cache::AI::CityBuild::Values m_kValues;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::City::EventStream::Entry::Common
namespace GameCore::Cache::City::EventStream {
class Entry::Common {
public:
    // XP2 declaration 0x2718000
    ~Common();
    // XP2 declaration 0x2717f10
    Common();
    GameCore::Cache::City::EventStream::Command m_eCommand;  // offset 0x0
    GameCore::Cache::City::Instance::Values m_kValues;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::City::EventStream::Entry::CulturalIdentity
namespace GameCore::Cache::City::EventStream {
class Entry::CulturalIdentity {
public:
    // XP2 declaration 0x2717fd0
    ~CulturalIdentity();
    // XP2 declaration 0x2717f80
    CulturalIdentity();
    GameCore::Cache::City::EventStream::Command m_eCommand;  // offset 0x0
    GameCore::Cache::City::CulturalIdentity::Values m_kValues;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::City::EventStream::Entry::Culture
namespace GameCore::Cache::City::EventStream {
class Entry::Culture {
public:
    // XP2 declaration 0x2717f30
    Culture();
    GameCore::Cache::City::EventStream::Command m_eCommand;  // offset 0x0
    GameCore::Cache::City::Culture::Values m_kValues;  // offset 0x4
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::City::EventStream::Entry::Districts
namespace GameCore::Cache::City::EventStream {
class Entry::Districts {
public:
    // XP2 declaration 0x2717f60
    Districts();
    GameCore::Cache::City::EventStream::Command m_eCommand;  // offset 0x0
    GameCore::Cache::City::Districts::Values m_kValues;  // offset 0x4
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::City::EventStream::Entry::Gold
namespace GameCore::Cache::City::EventStream {
class Entry::Gold {
public:
    // XP2 declaration 0x2717f40
    Gold();
    GameCore::Cache::City::EventStream::Command m_eCommand;  // offset 0x0
    GameCore::Cache::City::Gold::Values m_kValues;  // offset 0x4
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::City::EventStream::Entry::Growth
namespace GameCore::Cache::City::EventStream {
class Entry::Growth {
public:
    // XP2 declaration 0x2717f20
    Growth();
    GameCore::Cache::City::EventStream::Command m_eCommand;  // offset 0x0
    GameCore::Cache::City::Growth::Values m_kValues;  // offset 0x4
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::City::EventStream::Entry::Power
namespace GameCore::Cache::City::EventStream {
class Entry::Power {
public:
    // XP2 declaration 0x2717fc0
    ~Power();
    // XP2 declaration 0x2717f90
    Power();
    GameCore::Cache::City::EventStream::Command m_eCommand;  // offset 0x0
    GameCore::Cache::City::Power::Values m_kValues;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::City::EventStream::Entry::Religion
namespace GameCore::Cache::City::EventStream {
class Entry::Religion {
public:
    // XP2 declaration 0x2717ff0
    ~Religion();
    // XP2 declaration 0x2717f50
    Religion();
    GameCore::Cache::City::EventStream::Command m_eCommand;  // offset 0x0
    GameCore::Cache::City::Religion::Values m_kValues;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::City::EventStream::Entry::Trade
namespace GameCore::Cache::City::EventStream {
class Entry::Trade {
public:
    // XP2 declaration 0x2717fe0
    ~Trade();
    // XP2 declaration 0x2717f70
    Trade();
    GameCore::Cache::City::EventStream::Command m_eCommand;  // offset 0x0
    GameCore::Cache::City::Trade::Values m_kValues;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::City::EventStream::Manager
namespace GameCore::Cache::City::EventStream {
class Manager : public GameCore::Cache::System::EventStream::IComponentManager {
public:
    // XP2 declaration 0x2717850
    Manager();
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
    virtual const char * GetName() const;  // virtual slot 0
    // XP2 declaration 0x27169c0
    virtual void GetStatus(GameCore::Cache::System::EventStream::EntryStatusList & kList) const;  // virtual slot 3
protected:
    // XP2 declaration 0x2717590
    static void PublishDestroy(uint hEvent, const GameCore::Player::ComponentID & kID);
    // XP2 declaration 0x2715d80
    static void RegisterEvents();
    // XP2 declaration 0x27169a0
    static void UnregisterEvents();
    // XP2 declaration 0x2716d90
    static void OnCityAddedToMap(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x2716df0
    static void OnCityRemovedFromMap(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x2716dc0
    static void OnCityFocusChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x2716e30
    static void OnCityNameChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x2716e60
    static void OnCityPropertyChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x2716e00
    static void OnCityWorkerChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x2716e90
    static void OnCityPopulationChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x2716f20
    static void OnCityMadePurchase(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x2716f50
    static void OnCityYieldModifiersChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x2716c90
    static void OnBuildingChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x2716d00
    static void OnBuildingAddedToMap(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x2716ec0
    static void OnReligionChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x2716ef0
    static void OnReligionFollowersChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x2716f80
    static void OnImprovementChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x2717020
    static void OnDistrictChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x2717580
    static void OnPlayerTurnEnd(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x2717090
    static void OnCapitalCityChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x27170c0
    static void OnCityCommandStarted(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x27170f0
    static void OnTradeRouteActivityChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x2717140
    static void OnWarDeclared(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x2717160
    static void OnPeaceMade(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x2717180
    static void OnResearchCompleted(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x2717190
    static void OnPolicyChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x27171d0
    static void OnGreatPersonActivated(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x27171f0
    static void OnAiAdvisorUpdated(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x2717200
    static void OnGoodyHutReward(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x2717240
    static void OnCityOccupationChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x2717280
    static void OnPlayerResourceChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x27172c0
    static void OnCityTransfered(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x2717320
    static void OnGovernorAssigned(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x27173a0
    static void OnGovernorChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x27173b0
    static void OnGovernorPromoted(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x2717360
    static void OnGovernorEstablished(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x27173c0
    static void OnCityLoyaltyChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x2717400
    static void OnCulturalIdentityConversionOutcomeChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x2717440
    static void OnCulturalIdentityPerturnFromModifiersChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x2717480
    static void OnPlayerAgeChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x2717490
    static void OnPlayerDarkAgeChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x27174a0
    static void OnEmergencyUpdate(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x27174b0
    static void OnRandomEvent(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x27174d0
    static void OnCityPowerChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x2717500
    static void OnGreatWorkChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x2716ce0
    static void OnCityCacheUpdate(const GameCore::Events::CacheEventData & kEvent);
};
}
#endif // XP2 scaffold
