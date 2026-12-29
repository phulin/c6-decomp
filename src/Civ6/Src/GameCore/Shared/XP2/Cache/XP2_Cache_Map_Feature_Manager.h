#pragma once

#include "Reconstruction/inc/Libraries.hpp"

#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Feature_Manager.h"

namespace GameCore::Cache::Map::Feature {

using NamedVolcanoTypesVector = GameCore::Map::Feature::NamedVolcanoTypesVector;

} // namespace GameCore::Cache::Map::Feature

namespace GameCore::Map::Feature { class IVolcano; }

namespace GameCore::Cache::Map::Feature {

using IVolcano = GameCore::Map::Feature::IVolcano;

} // namespace GameCore::Cache::Map::Feature

namespace GameCore::Cache::Map { class Instance; }
namespace GameCore::Map { class IInstance; }
namespace GameCore { struct PlotCoord; }
namespace Localization { class String; }

#include "Civ6/Src/GameCore/Core/Cache/Cache_Map_Component.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_FixedPoint.h"
#include "Civ6/Src/GameCore/Core/Common/Map_ComponentAccessor.h"

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameCore::Cache::Map::Feature {

class Manager : public GameCore::Cache::Map::Component::IInstance, public GameCore::Map::Feature::IManager {
    using ParentType = GameCore::Map::IInstance;
protected:
    static uint ms_uiComponentIndex;
public:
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
    // XP2 declaration 0x2814a50
    static void RegisterComponent(const char * pszComponentID, GameCore::Map::CreateComponentFunc kFunc);
    // XP2 declaration 0x2814ac0
    static GameCore::Cache::Map::Feature::Manager * CreateComponent(GameCore::Map::IInstance * pkParent);
    const GameCore::Cache::Map::Instance & GetParent() const;
    GameCore::Cache::Map::Instance & EditParent();
    // XP2 declaration 0x2814b40
    Manager(GameCore::Cache::Map::Feature::Manager::ParentType * pkParent);
    // XP2 declaration 0x2814b70
    virtual void Initialize(GameCore::Map::IInstance * pkParent);
    // XP2 declaration 0x2814b90
    virtual void Uninitialize();
    // XP2 declaration 0x2814ba0
    virtual void Reset();
    // XP2 declaration 0x2814bb0
    virtual void InitializeCache(bool bInitailizeChildObjects);
    // XP2 declaration 0x2814bc0
    virtual void UpdateCache(bool bUpdateChildObjects, bool bSyncCheck);
    // XP2 declaration 0x2814bd0
    virtual bool IsVolcano(int iPlotIndex) const;
    // XP2 declaration 0x2814c00
    virtual uint GetNumVolcanoes() const;
    // XP2 declaration 0x2814c20
    virtual uint GetNumNaturalWonderVolcanoes() const;
    // XP2 declaration 0x2814c50
    virtual GameCore::NamedVolcanoTypes GetVolcanoTypeAtIndex(uint uiIndex) const;
    // XP2 declaration 0x2814c80
    virtual GameCore::NamedVolcanoTypes GetVolcanoType(int iPlotIndex) const;
    // XP2 declaration 0x2814cb0
    virtual GameCore::Cache::Map::Feature::NamedVolcanoTypesVector GetVolcanosEffecting(int iPlotIndex) const;
    // XP2 declaration 0x2814cf0
    virtual Localization::String GetVolcanoName(int iPlotIndex) const;
    // XP2 declaration 0x2814d30
    virtual Localization::String GetVolcanoName(GameCore::NamedVolcanoTypes eVolcano) const;
    // XP2 declaration 0x2814d70
    virtual GameCore::PlotCoord GetVolcanoLocation(GameCore::NamedVolcanoTypes eVolcano) const;
    // XP2 declaration 0x2814db0
    virtual const GameCore::Cache::Map::Feature::IVolcano * GetVolcanoAt(int iPlotIndex) const;
    // XP2 declaration 0x2814de0
    virtual int GetPercentVolcanoesActive() const;
    // XP2 declaration 0x2814e10
    virtual int GetNumActiveVolcanoes() const;
    // XP2 declaration 0x2814e40
    virtual int GetTotalVolcanoes() const;
    // XP2 declaration 0x2814e70
    virtual int GetNumNormalVolcanoes(bool bMustBeNamed) const;
    // XP2 declaration 0x2814ea0
    virtual int GetNumEruptions() const;
    // XP2 declaration 0x2814ed0
    virtual bool CanSufferEruption(int iPlotIndex) const;
    // XP2 declaration 0x2814f00
    virtual bool IsActive(int iPlotIndex) const;
    // XP2 declaration 0x2814f30
    virtual bool IsErupting(int iPlotIndex, GameCore::RandomEventSeverityTypes * pSeverityOut, int * piRemainingTurns) const;
    // XP2 declaration 0x2814f70
    virtual bool IsAffectedByEruption(int iPlotIndex, GameCore::RandomEventSeverityTypes * pSeverityOut, int * piRemainingTurns) const;
    // XP2 declaration 0x2814fb0
    virtual GameCore::FixedPoint GetVolcanicPeriod(int plotIndex, int minSeverity) const;
};

} // namespace GameCore::Cache::Map::Feature
