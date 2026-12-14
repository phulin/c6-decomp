#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Cache/Map/Terrain/CoastalLowlandDataHandler.hpp"
#include "GameCore/Cache/Map/Component/IInstance.hpp"

namespace GameCore::Cache::Map::Terrain {

class Manager : public GameCore::Cache::Map::Component::IInstance {
public:
    using ParentType = GameCore::Map::IInstance;

    // XP2 declaration 0x2815d50
    GameCore::Cache::Map::Terrain::CoastalLowlandDataHandler & EditCoastalLowlands();
    // XP2 declaration 0x2817300
    static const GameCore::Cache::Map::Terrain::Manager & Get();
    // XP2 declaration 0x2817320
    static const GameCore::Cache::Map::Terrain::Manager & Get(const GameCore::Map::IInstance * pkParent);
    // XP2 declaration 0x2817340
    static const GameCore::Cache::Map::Terrain::Manager & Get(const GameCore::Map::IInstance & kParent);
    // XP2 declaration 0x2817360
    static GameCore::Cache::Map::Terrain::Manager & Edit();
    // XP2 declaration 0x2817380
    static GameCore::Cache::Map::Terrain::Manager & Edit(GameCore::Map::IInstance * pkParent);
    // XP2 declaration 0x28173a0
    static GameCore::Cache::Map::Terrain::Manager & Edit(GameCore::Map::IInstance & kParent);
    // XP2 declaration 0x28173c0
    static void RegisterComponent(const char * pszComponentID, GameCore::Map::CreateComponentFunc kFunc);
    // XP2 declaration 0x2817430
    static GameCore::Cache::Map::Terrain::Manager * CreateComponent(GameCore::Map::IInstance * pkParent);
    // XP2 declaration 0x28174b0
    // DWARF: Manager(GameCore::Cache::Map::Terrain::Manager::ParentType * pkParent);
    Manager(ParentType * pkParent);
    // XP2 declaration 0x2817500
    virtual void Initialize(GameCore::Map::IInstance * pkParent);
    // XP2 declaration 0x2817520
    virtual void Uninitialize();
    // XP2 declaration 0x2817530
    virtual void Reset();
    // XP2 declaration 0x2817540
    virtual void InitializeCache(bool bInitailizeChildObjects);
    // XP2 declaration 0x2817550
    virtual void UpdateCache(bool bUpdateChildObjects, bool bSyncCheck);
    // XP2 declaration 0x2817560
    void FillCacheFromSource(GameCore::Cache::Map::Terrain::CoastalLowlandDataHandler * pkBuffer) const;
    // XP2 declaration 0x2817590
    bool FillCache(int iPlotIndex, GameCore::Map::Reflection::CoastalLowLand1 * pOut) const;
    // XP2 declaration 0x28175d0
    bool FillCache(int iPlotIndex, GameCore::Map::Reflection::CoastalLowLandProtection1 * pOut) const;
    // XP2 declaration 0x2817770
    bool FillCacheFromSource(int iPlotIndex, GameCore::Map::Reflection::CoastalLowLand1 * pOut) const;
    // XP2 declaration 0x2817880
    const GameCore::Cache::Map::Terrain::CoastalLowlandDataModel & GetCoastalLowlands() const;
    // XP2 declaration 0x28178b0
    // XP2 declaration 0x28178e0
    virtual ~Manager();
    // XP2 declaration 0x2c8bff0
    bool IsFlooded(int iPlotIndex) const;
    // XP2 declaration 0x2c8c010
    bool IsSubmerged(int iPlotIndex) const;
private:
    unsigned int ms_uiComponentIndex;
    GameCore::Cache::Map::Terrain::CoastalLowlandDataHandler m_kCoastalLowlandData;  // 0x18
};

} // namespace GameCore::Cache::Map::Terrain
