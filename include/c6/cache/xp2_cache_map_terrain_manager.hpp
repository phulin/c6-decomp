#pragma once

#if 0 // XP2 scaffold
// GameCore::Cache::Map::Terrain::CoastalLowlandDataHandler
namespace GameCore::Cache::Map::Terrain {
class CoastalLowlandDataHandler : public GameCore::Cache::Map::Terrain::CoastalLowlandDataModel {
private:
    using ParentType = GameCore::Map::IInstance;
public:
    // XP2 declaration 0x2817210
    CoastalLowlandDataHandler(GameCore::Cache::Map::Terrain::CoastalLowlandDataHandler::ParentType * pkParent);
    // XP2 declaration 0x2817220
    void Update(const GameCore::Map::Terrain::CoastalLowlandDataModel & kSource);
    // XP2 declaration 0x2817230
    void Update(const GameCore::Cache::Map::Terrain::CoastalLowland & kSource);
    // XP2 declaration 0x2817290
    void Add(const GameCore::Cache::Map::Terrain::CoastalLowland & kSource);
    // XP2 declaration 0x28172b0
    void Remove(int iPlotIndex);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::Map::Terrain::Manager
namespace GameCore::Cache::Map::Terrain {
class Manager : public GameCore::Cache::Map::Component::IInstance {
public:
    // XP2 declaration 0x28178b0
    // XP2 declaration 0x28178e0
    virtual ~Manager();  // virtual slot 0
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
protected:
    static uint ms_uiComponentIndex;
public:
    // XP2 declaration 0x28173c0
    static void RegisterComponent(const char * pszComponentID, GameCore::Map::CreateComponentFunc kFunc);
    // XP2 declaration 0x2817430
    static GameCore::Cache::Map::Terrain::Manager * CreateComponent(GameCore::Map::IInstance * pkParent);
    // No separate body
    const GameCore::Cache::Map::Instance & GetParent() const;
    // No separate body
    GameCore::Cache::Map::Instance & EditParent();
private:
    using ParentType = GameCore::Map::IInstance;
public:
    // XP2 declaration 0x28174b0
    Manager(GameCore::Cache::Map::Terrain::Manager::ParentType * pkParent);
    // XP2 declaration 0x2817500
    virtual void Initialize(GameCore::Map::IInstance * pkParent);  // virtual slot 2
    // XP2 declaration 0x2817520
    virtual void Uninitialize();  // virtual slot 3
    // XP2 declaration 0x2817530
    virtual void Reset();  // virtual slot 4
    // XP2 declaration 0x2817540
    virtual void InitializeCache(bool bInitailizeChildObjects);  // virtual slot 11
    // XP2 declaration 0x2817550
    virtual void UpdateCache(bool bUpdateChildObjects, bool bSyncCheck);  // virtual slot 12
    // XP2 declaration 0x2817880
    const GameCore::Cache::Map::Terrain::CoastalLowlandDataModel & GetCoastalLowlands() const;
    // XP2 declaration 0x2815d50
    GameCore::Cache::Map::Terrain::CoastalLowlandDataHandler & EditCoastalLowlands();
    // XP2 declaration 0x2c8bff0
    bool IsFlooded(int iPlotIndex) const;
    // XP2 declaration 0x2c8c010
    bool IsSubmerged(int iPlotIndex) const;
    // XP2 declaration 0x2817590
    bool FillCache(int iPlotIndex, GameCore::Map::Reflection::CoastalLowLand1 * pOut) const;
    // XP2 declaration 0x28175d0
    bool FillCache(int iPlotIndex, GameCore::Map::Reflection::CoastalLowLandProtection1 * pOut) const;
    // XP2 declaration 0x2817560
    void FillCacheFromSource(GameCore::Cache::Map::Terrain::CoastalLowlandDataHandler * pkBuffer) const;
    // XP2 declaration 0x2817770
    bool FillCacheFromSource(int iPlotIndex, GameCore::Map::Reflection::CoastalLowLand1 * pOut) const;
protected:
    GameCore::Cache::Map::Terrain::CoastalLowlandDataHandler m_kCoastalLowlandData;  // offset 0x18
};
}
#endif // XP2 scaffold
