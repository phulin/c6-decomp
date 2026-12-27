#pragma once

#include "Libraries.hpp"

namespace GameCore::Cache::Game { class Instance; }
namespace GameCore::Game { class IInstance; }

#include "GameCore/Cache/Game/Climate/AtmosphereModel.hpp"
#include "GameCore/Cache/Game/Climate/ClimateData.hpp"
#include "GameCore/Cache/Game/Climate/ClimateDataHandler.hpp"
#include "GameCore/Cache/Game/Climate/ClimateDataModel.hpp"
#include "GameCore/Cache/Game/Climate/DroughtModel.hpp"
#include "GameCore/Cache/Game/Climate/ResourceModel.hpp"
#include "GameCore/Cache/Game/Climate/SeaLevelModel.hpp"
#include "GameCore/Cache/Game/Climate/StormModel.hpp"
#include "GameCore/Cache/Game/Component/IInstance.hpp"
#include "GameCore/Game/CreateComponentFunc.hpp"
#include "uint.hpp"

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
    Manager() = default;
    // XP2 declaration 0x2730080
    // XP2 declaration 0x27300b0
    virtual ~Manager() = default;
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

} // namespace GameCore::Cache::Game::Climate
