#pragma once

#include "Libraries.hpp"

namespace GameCore::Cache::Map { class Instance; }
namespace GameCore::Map { class IInstance; }

#include "GameCore/Cache/Map/Component/IInstance.hpp"
#include "GameCore/Cache/Map/River/RiverDataModel.hpp"
#include "GameCore/Map/CreateComponentFunc.hpp"
#include "uint.hpp"

namespace GameCore::Cache::Map::River {

class Manager : public GameCore::Cache::Map::Component::IInstance {
    using ParentType = GameCore::Map::IInstance;
protected:
    static uint ms_uiComponentIndex;
    GameCore::Cache::Map::River::RiverDataModel m_kValues;
public:
    // XP2 declaration 0x28150f0
    static const GameCore::Cache::Map::River::Manager & Get();
    // XP2 declaration 0x2815110
    static const GameCore::Cache::Map::River::Manager & Get(const GameCore::Map::IInstance * pkParent);
    // XP2 declaration 0x2815130
    static const GameCore::Cache::Map::River::Manager & Get(const GameCore::Map::IInstance & kParent);
    // XP2 declaration 0x2815150
    static GameCore::Cache::Map::River::Manager & Edit();
    // XP2 declaration 0x2815170
    static GameCore::Cache::Map::River::Manager & Edit(GameCore::Map::IInstance * pkParent);
    // XP2 declaration 0x2815190
    static GameCore::Cache::Map::River::Manager & Edit(GameCore::Map::IInstance & kParent);
    // XP2 declaration 0x28151b0
    static void RegisterComponent(const char * pszComponentID, GameCore::Map::CreateComponentFunc kFunc);
    // XP2 declaration 0x2815220
    static GameCore::Cache::Map::River::Manager * CreateComponent(GameCore::Map::IInstance * pkParent);
    const GameCore::Cache::Map::Instance & GetParent() const;
    GameCore::Cache::Map::Instance & EditParent();
    // XP2 declaration 0x28152a0
    Manager(GameCore::Cache::Map::River::Manager::ParentType * pkParent);
    // XP2 declaration 0x28152d0
    virtual void Initialize(GameCore::Map::IInstance * pkParent);
    // XP2 declaration 0x28152f0
    virtual void Uninitialize();
    // XP2 declaration 0x2815300
    virtual void Reset();
    // XP2 declaration 0x2815310
    virtual void InitializeCache(bool bInitailizeChildObjects);
    // XP2 declaration 0x2815320
    virtual void UpdateCache(bool bUpdateChildObjects, bool bSyncCheck);
    // XP2 declaration 0x2c8bce0
    const GameCore::Cache::Map::River::RiverDataModel & GetRiverModel() const;
};

} // namespace GameCore::Cache::Map::River
