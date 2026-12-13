#pragma once

#if 0 // XP2 scaffold
// GameCore::Cache::Game::Climate::ClimateDataHandler
namespace GameCore::Cache::Game::Climate {
class ClimateDataHandler : public GameCore::Cache::Game::Climate::ClimateDataModel {
public:
    // XP2 declaration 0x2730c20
    // XP2 declaration 0x273a870
    ~ClimateDataHandler();
    // XP2 declaration 0x2730b30
    ClimateDataHandler();
    // No separate body
    GameCore::Game::Climate::ClimateData & EditValues();
    // XP2 declaration 0x272f130
    void Update(const GameCore::Game::Climate::ClimateData & kSource);
    // XP2 declaration 0x272f3b0
    void Update(const GameCore::Cache::Game::Climate::ClimateEventUpdateData & kSource);
    // XP2 declaration 0x272f540
    void Add(const GameCore::Cache::Game::Climate::ResourceConsumedUpdateData & kSource);
    // XP2 declaration 0x272f560
    void Add(const GameCore::Cache::Game::Climate::StormUpdateData & kSource);
    // XP2 declaration 0x272f5f0
    void Add(GameCore::Cache::Game::Climate::StormUpdateData & kSource);
    // XP2 declaration 0x272f680
    void Update(const GameCore::Cache::Game::Climate::StormUpdateData & kSource);
    // XP2 declaration 0x272f7c0
    void Update(GameCore::Cache::Game::Climate::StormUpdateData & kSource);
    // XP2 declaration 0x272f870
    void Add(const GameCore::Cache::Game::Climate::DroughtUpdateData & kSource);
    // XP2 declaration 0x272f900
    void Add(GameCore::Cache::Game::Climate::DroughtUpdateData & kSource);
    // XP2 declaration 0x272f990
    void Update(const GameCore::Cache::Game::Climate::DroughtUpdateData & kSource);
    // XP2 declaration 0x272fad0
    void Update(GameCore::Cache::Game::Climate::DroughtUpdateData & kSource);
    // XP2 declaration 0x272fb80
    void Add(const GameCore::Cache::Game::Climate::CarbonSequesteredUpdateData & kSource);
    // XP2 declaration 0x272fc10
    void Add(const GameCore::Cache::Game::Climate::OneOffUpdateData & kSource);
    // XP2 declaration 0x272fc40
    void Fill(GameCore::Cache::Game::Climate::ClimateEventUpdateData * pkBuffer) const;
    // XP2 declaration 0x272fcf0
    void Fill(GameCore::Cache::Game::Climate::ResourceConsumedUpdateData * pkBuffer) const;
    // XP2 declaration 0x272fd40
    void Fill(GameCore::Cache::Game::Climate::StormUpdateData * pkBuffer) const;
    // XP2 declaration 0x272fdd0
    void Fill(GameCore::Cache::Game::Climate::DroughtUpdateData * pkBuffer) const;
    // XP2 declaration 0x272fe60
    void Fill(GameCore::Cache::Game::Climate::CarbonSequesteredUpdateData * pkBuffer) const;
    // XP2 declaration 0x272feb0
    void Fill(GameCore::Cache::Game::Climate::OneOffUpdateData * pkBuffer) const;
protected:
    // XP2 declaration 0x272f730
    void RemoveActiveStorm(GameCore::StormID kID);
    // XP2 declaration 0x272fa40
    void RemoveActiveDrought(GameCore::DroughtID kID);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::Game::Climate::ClimateEventUpdateData
namespace GameCore::Cache::Game::Climate {
struct ClimateEventUpdateData {
public:
    int m_iClimateChangeForLastSeaLevelEvent;  // offset 0x0
    int m_iSeverityForLastSeaLevelEvent;  // offset 0x4
    int m_iTilesFlooded;  // offset 0x8
    int m_iTilesSubmerged;  // offset 0xc
    int m_iTotalForestedTiles;  // offset 0x10
    int m_iTurnFirstResourceConsumed;  // offset 0x14
    int m_iCumulativeDeforestationPoints;  // offset 0x18
    int m_iCO2FootprintModifier;  // offset 0x1c
    GameCore::DeforestationTypes m_eDeforestationType;  // offset 0x20
    int m_iNextIceLossTurns;  // offset 0x24
    int m_iNextSeaLevelRiseTurns;  // offset 0x28
    bool m_bHaltFloodFertility;  // offset 0x2c
    bool m_bHaltStormFertility;  // offset 0x2d
    int m_iFertilityRemovalChance;  // offset 0x30
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::Game::Climate::DroughtUpdateData
namespace GameCore::Cache::Game::Climate {
struct DroughtUpdateData {
public:
    // XP2 declaration 0x273ecb0
    ~DroughtUpdateData();
    // XP2 declaration 0x27431b0
    DroughtUpdateData(GameCore::Cache::Game::Climate::DroughtUpdateData &&);
    // XP2 declaration 0x27435c0
    DroughtUpdateData(const GameCore::Cache::Game::Climate::DroughtUpdateData &);
    uint m_uiID;  // offset 0x0
    GameCore::Game::Climate::Drought m_kDrought;  // offset 0x8
    // XP2 declaration 0x273eca0
    DroughtUpdateData();
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::Game::Climate::Manager
namespace GameCore::Cache::Game::Climate {
class Manager : public GameCore::Cache::Game::Component::IInstance {
public:
    // XP2 declaration 0x272ff10
    static const GameCore::Cache::Game::Climate::Manager & Get();
    // XP2 declaration 0x272ff30
    static GameCore::Cache::Game::Climate::Manager & Edit();
protected:
    static uint ms_uiComponentIndex;
    static uint ms_uiComponentID;
public:
    // XP2 declaration 0x272ff50
    static void RegisterComponent(const char * pszComponentID, GameCore::Game::CreateComponentFunc kFunc);
    // XP2 declaration 0x272ffd0
    static GameCore::Cache::Game::Climate::Manager * CreateComponent();
    // No separate body
    const GameCore::Cache::Game::Instance & GetParent() const;
    // No separate body
    GameCore::Cache::Game::Instance & EditParent();
    // XP2 declaration 0x2730040
    Manager();
    // XP2 declaration 0x2730080
    // XP2 declaration 0x27300b0
    virtual ~Manager();  // virtual slot 0
    // No separate body
    Manager(const GameCore::Cache::Game::Climate::Manager &);
    // No separate body
    GameCore::Cache::Game::Climate::Manager & operator=(const GameCore::Cache::Game::Climate::Manager &);
    // XP2 declaration 0x27300d0
    virtual void Initialize(GameCore::Game::IInstance * pkParent);  // virtual slot 2
    // XP2 declaration 0x27300e0
    virtual void Uninitialize();  // virtual slot 3
    // XP2 declaration 0x27300f0
    virtual void Reset();  // virtual slot 4
    // XP2 declaration 0x2730100
    virtual void InitializeCache(bool bInitailizeChildObjects);  // virtual slot 10
    // XP2 declaration 0x2730110
    virtual void UpdateCache(bool bUpdateChildObjects, bool bSyncCheck);  // virtual slot 11
    // No separate body
    const GameCore::Cache::Game::Climate::ClimateData & GetValues() const;
    // XP2 declaration 0x2c87e10
    const GameCore::Cache::Game::Climate::ClimateDataModel & GetClimateModel() const;
    // XP2 declaration 0x2c87b60
    const GameCore::Cache::Game::Climate::SeaLevelModel & GetSeaLevelModel() const;
    // XP2 declaration 0x2c87bb0
    const GameCore::Cache::Game::Climate::AtmosphereModel & GetAtmosphereModel() const;
    // XP2 declaration 0x2c87c40
    const GameCore::Cache::Game::Climate::ResourceModel & GetResourceModel() const;
    // XP2 declaration 0x2c87c80
    const GameCore::Cache::Game::Climate::StormModel & GetStormModel() const;
    // XP2 declaration 0x2c87d90
    const GameCore::Cache::Game::Climate::DroughtModel & GetDroughtModel() const;
    // XP2 declaration 0x273df50
    const GameCore::Cache::Game::Climate::ClimateDataHandler & GetClimateHandler() const;
    // XP2 declaration 0x273e2b0
    GameCore::Cache::Game::Climate::ClimateDataHandler & EditClimateHandler();
protected:
    GameCore::Cache::Game::Climate::ClimateDataHandler m_kValues;  // offset 0x18
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::Game::Climate::StormUpdateData
namespace GameCore::Cache::Game::Climate {
struct StormUpdateData {
public:
    // XP2 declaration 0x273ec90
    ~StormUpdateData();
    // XP2 declaration 0x2742b70
    StormUpdateData(GameCore::Cache::Game::Climate::StormUpdateData &&);
    // XP2 declaration 0x2742f80
    StormUpdateData(const GameCore::Cache::Game::Climate::StormUpdateData &);
    uint m_uiID;  // offset 0x0
    GameCore::Game::Climate::Storm m_kStorm;  // offset 0x8
    // XP2 declaration 0x273ec80
    StormUpdateData();
};
}
#endif // XP2 scaffold
