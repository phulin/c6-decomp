#pragma once

#if 0 // XP2 scaffold
// GameCore::Cache::Map::Feature::Manager
namespace GameCore::Cache::Map::Feature {
class Manager : public GameCore::Cache::Map::Component::IInstance, public GameCore::Map::Feature::IManager {
public:
    // XP2 declaration 0x28150c0
    virtual ~Manager();  // virtual slot 0
    // XP2 declaration 0x2814990
    static const GameCore::Cache::Map::Feature::Manager & Get();
    // XP2 declaration 0x28149b0
    static const GameCore::Cache::Map::Feature::Manager & Get(const GameCore::Map::IInstance * pkParent);
    // XP2 declaration 0x28149d0
    static const GameCore::Cache::Map::Feature::Manager & Get(const GameCore::Map::IInstance & kParent);
    // XP2 declaration 0x28149f0
    static GameCore::Cache::Map::Feature::Manager & Edit();
    // XP2 declaration 0x2814a10
    static GameCore::Cache::Map::Feature::Manager & Edit(GameCore::Map::IInstance * pkParent);
    // XP2 declaration 0x2814a30
    static GameCore::Cache::Map::Feature::Manager & Edit(GameCore::Map::IInstance & kParent);
protected:
    static uint ms_uiComponentIndex;
public:
    // XP2 declaration 0x2814a50
    static void RegisterComponent(const char * pszComponentID, GameCore::Map::CreateComponentFunc kFunc);
    // XP2 declaration 0x2814ac0
    static GameCore::Cache::Map::Feature::Manager * CreateComponent(GameCore::Map::IInstance * pkParent);
    // No separate body
    const GameCore::Cache::Map::Instance & GetParent() const;
    // No separate body
    GameCore::Cache::Map::Instance & EditParent();
private:
    using ParentType = GameCore::Map::IInstance;
public:
    // XP2 declaration 0x2814b40
    Manager(GameCore::Cache::Map::Feature::Manager::ParentType * pkParent);
    // XP2 declaration 0x2814b70
    virtual void Initialize(GameCore::Map::IInstance * pkParent);  // virtual slot 2
    // XP2 declaration 0x2814b90
    virtual void Uninitialize();  // virtual slot 3
    // XP2 declaration 0x2814ba0
    virtual void Reset();  // virtual slot 4
    // XP2 declaration 0x2814bb0
    virtual void InitializeCache(bool bInitailizeChildObjects);  // virtual slot 11
    // XP2 declaration 0x2814bc0
    virtual void UpdateCache(bool bUpdateChildObjects, bool bSyncCheck);  // virtual slot 12
    // XP2 declaration 0x2814bd0
    virtual bool IsVolcano(int iPlotIndex) const;  // virtual slot 13
    // XP2 declaration 0x2814c00
    virtual uint GetNumVolcanoes() const;  // virtual slot 14
    // XP2 declaration 0x2814c20
    virtual uint GetNumNaturalWonderVolcanoes() const;  // virtual slot 15
    // XP2 declaration 0x2814c50
    virtual GameCore::NamedVolcanoTypes GetVolcanoTypeAtIndex(uint uiIndex) const;  // virtual slot 16
    // XP2 declaration 0x2814c80
    virtual GameCore::NamedVolcanoTypes GetVolcanoType(int iPlotIndex) const;  // virtual slot 17
    // XP2 declaration 0x2814cb0
    virtual GameCore::Cache::Map::Feature::NamedVolcanoTypesVector GetVolcanosEffecting(int iPlotIndex) const;  // virtual slot 18
    // XP2 declaration 0x2814cf0
    virtual Localization::String GetVolcanoName(int iPlotIndex) const;  // virtual slot 19
    // XP2 declaration 0x2814d30
    virtual Localization::String GetVolcanoName(GameCore::NamedVolcanoTypes eVolcano) const;  // virtual slot 20
    // XP2 declaration 0x2814d70
    virtual GameCore::PlotCoord GetVolcanoLocation(GameCore::NamedVolcanoTypes eVolcano) const;  // virtual slot 21
    // XP2 declaration 0x2814db0
    virtual const GameCore::Cache::Map::Feature::IVolcano * GetVolcanoAt(int iPlotIndex) const;  // virtual slot 22
    // XP2 declaration 0x2814de0
    virtual int GetPercentVolcanoesActive() const;  // virtual slot 23
    // XP2 declaration 0x2814e10
    virtual int GetNumActiveVolcanoes() const;  // virtual slot 24
    // XP2 declaration 0x2814e40
    virtual int GetTotalVolcanoes() const;  // virtual slot 25
    // XP2 declaration 0x2814e70
    virtual int GetNumNormalVolcanoes(bool bMustBeNamed) const;  // virtual slot 26
    // XP2 declaration 0x2814ea0
    virtual int GetNumEruptions() const;  // virtual slot 27
    // XP2 declaration 0x2814ed0
    virtual bool CanSufferEruption(int iPlotIndex) const;  // virtual slot 28
    // XP2 declaration 0x2814f00
    virtual bool IsActive(int iPlotIndex) const;  // virtual slot 29
    // XP2 declaration 0x2814f30
    virtual bool IsErupting(int iPlotIndex, GameCore::RandomEventSeverityTypes * pSeverityOut, int * piRemainingTurns) const;  // virtual slot 30
    // XP2 declaration 0x2814f70
    virtual bool IsAffectedByEruption(int iPlotIndex, GameCore::RandomEventSeverityTypes * pSeverityOut, int * piRemainingTurns) const;  // virtual slot 31
    // XP2 declaration 0x2814fb0
    virtual GameCore::FixedPoint GetVolcanicPeriod(int plotIndex, int minSeverity) const;  // virtual slot 32
};
}
#endif // XP2 scaffold
