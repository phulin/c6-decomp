#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Game::Climate { class ClimateData; }

namespace GameCore::Cache::Game::Climate {

using ClimateData = GameCore::Game::Climate::ClimateData;

} // namespace GameCore::Cache::Game::Climate

namespace GameCore::Game::Climate { class SeaLevelModel; }

namespace GameCore::Cache::Game::Climate {

using SeaLevelModel = GameCore::Game::Climate::SeaLevelModel;

} // namespace GameCore::Cache::Game::Climate

namespace GameCore::Game::Climate { class AtmosphereModel; }

namespace GameCore::Cache::Game::Climate {

using AtmosphereModel = GameCore::Game::Climate::AtmosphereModel;

} // namespace GameCore::Cache::Game::Climate

namespace GameCore::Game::Climate { class ResourceModel; }

namespace GameCore::Cache::Game::Climate {

using ResourceModel = GameCore::Game::Climate::ResourceModel;

} // namespace GameCore::Cache::Game::Climate

namespace GameCore::Game::Climate { class StormModel; }

namespace GameCore::Cache::Game::Climate {

using StormModel = GameCore::Game::Climate::StormModel;

} // namespace GameCore::Cache::Game::Climate

namespace GameCore::Game::Climate { class DroughtModel; }

namespace GameCore::Cache::Game::Climate {

using DroughtModel = GameCore::Game::Climate::DroughtModel;

} // namespace GameCore::Cache::Game::Climate

namespace GameCore::Game::Climate { class ClimateDataModel; }

namespace GameCore::Cache::Game::Climate {

using ClimateDataModel = GameCore::Game::Climate::ClimateDataModel;

} // namespace GameCore::Cache::Game::Climate

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::Cache::Game::Climate {

struct ClimateEventUpdateData {
    int m_iClimateChangeForLastSeaLevelEvent;
    int m_iSeverityForLastSeaLevelEvent;
    int m_iTilesFlooded;
    int m_iTilesSubmerged;
    int m_iTotalForestedTiles;
    int m_iTurnFirstResourceConsumed;
    int m_iCumulativeDeforestationPoints;
    int m_iCO2FootprintModifier;
    GameCore::DeforestationTypes m_eDeforestationType;
    int m_iNextIceLossTurns;
    int m_iNextSeaLevelRiseTurns;
    bool m_bHaltFloodFertility;
    bool m_bHaltStormFertility;
    int m_iFertilityRemovalChance;
};

} // namespace GameCore::Cache::Game::Climate

namespace GameCore::Game::Climate { class ResourceConsumed; }

namespace GameCore::Cache::Game::Climate {

using ResourceConsumedUpdateData = GameCore::Game::Climate::ResourceConsumed;

} // namespace GameCore::Cache::Game::Climate

#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameCore::Cache::Game::Climate {

struct StormUpdateData {
    uint m_uiID;
    GameCore::Game::Climate::Storm m_kStorm;
    // XP2 declaration 0x273ec80
    StormUpdateData();
};

struct DroughtUpdateData {
    uint m_uiID;
    GameCore::Game::Climate::Drought m_kDrought;
    // XP2 declaration 0x273eca0
    DroughtUpdateData();
};

} // namespace GameCore::Cache::Game::Climate

namespace GameCore::Game::Climate { class CarbonSequestered; }

namespace GameCore::Cache::Game::Climate {

using CarbonSequesteredUpdateData = GameCore::Game::Climate::CarbonSequestered;

} // namespace GameCore::Cache::Game::Climate

namespace GameCore::Game::Climate { class OneOff; }

namespace GameCore::Cache::Game::Climate {

using OneOffUpdateData = GameCore::Game::Climate::OneOff;

} // namespace GameCore::Cache::Game::Climate

namespace GameCore::Cache::Game::Climate { struct ClimateEventUpdateData; }
namespace GameCore::Cache::Game::Climate { struct DroughtUpdateData; }
namespace GameCore::Cache::Game::Climate { struct StormUpdateData; }
namespace GameCore { class DroughtID; }
namespace GameCore::Game::Climate { class ClimateData; }
namespace GameCore { class StormID; }

namespace GameCore::Cache::Game::Climate {

class ClimateDataHandler : public GameCore::Cache::Game::Climate::ClimateDataModel {
public:
    // XP2 declaration 0x2730b30
    ClimateDataHandler();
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

} // namespace GameCore::Cache::Game::Climate

namespace GameCore::Cache::Game { class Instance; }
namespace GameCore::Game { class IInstance; }

#include "Civ6/Src/GameCore/Core/Common/Cache_Game_Component.h"
#include "Civ6/Src/GameCore/Core/Common/Game_ComponentAccessor.h"

namespace GameCore::Cache::Game::Climate {

class Manager : public GameCore::Cache::Game::Component::IInstance {
protected:
    static uint ms_uiComponentIndex;
    static uint ms_uiComponentID;
    GameCore::Cache::Game::Climate::ClimateDataHandler m_kValues;
public:
    // XP2 declaration 0x272ff10
    static const GameCore::Cache::Game::Climate::Manager & Get();
    // XP2 declaration 0x272ff30
    static GameCore::Cache::Game::Climate::Manager & Edit();
    // XP2 declaration 0x272ff50
    static void RegisterComponent(const char * pszComponentID, GameCore::Game::CreateComponentFunc kFunc);
    // XP2 declaration 0x272ffd0
    static GameCore::Cache::Game::Climate::Manager * CreateComponent();
    const GameCore::Cache::Game::Instance & GetParent() const;
    GameCore::Cache::Game::Instance & EditParent();
    // XP2 declaration 0x2730040
    Manager();
    // XP2 declaration 0x2730080
    // XP2 declaration 0x27300b0
    virtual ~Manager();
    Manager(const GameCore::Cache::Game::Climate::Manager &);
    GameCore::Cache::Game::Climate::Manager & operator=(const GameCore::Cache::Game::Climate::Manager &);
    // XP2 declaration 0x27300d0
    virtual void Initialize(GameCore::Game::IInstance * pkParent);
    // XP2 declaration 0x27300e0
    virtual void Uninitialize();
    // XP2 declaration 0x27300f0
    virtual void Reset();
    // XP2 declaration 0x2730100
    virtual void InitializeCache(bool bInitailizeChildObjects);
    // XP2 declaration 0x2730110
    virtual void UpdateCache(bool bUpdateChildObjects, bool bSyncCheck);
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
};

// Linux XP2 RVA 0x2730b30
inline ClimateDataHandler::ClimateDataHandler() {}

// Linux XP2 RVA 0x273df50
inline const ClimateDataHandler& Manager::GetClimateHandler() const { return m_kValues; }

// Linux XP2 RVA 0x273e2b0
inline ClimateDataHandler& Manager::EditClimateHandler() { return m_kValues; }

// Linux XP2 RVA 0x2c87b60
inline const SeaLevelModel& Manager::GetSeaLevelModel() const { return m_kValues; }

// Linux XP2 RVA 0x2c87bb0
inline const AtmosphereModel& Manager::GetAtmosphereModel() const { return m_kValues; }

// Linux XP2 RVA 0x2c87c40
inline const ResourceModel& Manager::GetResourceModel() const { return m_kValues; }

// Linux XP2 RVA 0x2c87c80
inline const StormModel& Manager::GetStormModel() const { return m_kValues; }

// Linux XP2 RVA 0x2c87d90
inline const DroughtModel& Manager::GetDroughtModel() const { return m_kValues; }

// Linux XP2 RVA 0x2c87e10
inline const ClimateDataModel& Manager::GetClimateModel() const { return m_kValues; }

}

#ifdef _MSC_VER
namespace GameCore::Cache::Game::Climate {

inline StormUpdateData::StormUpdateData() : m_uiID(~0u) {}

inline DroughtUpdateData::DroughtUpdateData() : m_uiID(~0u) {}

} // namespace GameCore::Cache::Game::Climate
#endif
