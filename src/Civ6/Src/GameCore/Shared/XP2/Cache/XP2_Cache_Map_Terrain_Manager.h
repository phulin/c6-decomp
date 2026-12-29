#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Map::Terrain { class CoastalLowland; }

namespace GameCore::Cache::Map::Terrain {

using CoastalLowland = GameCore::Map::Terrain::CoastalLowland;

} // namespace GameCore::Cache::Map::Terrain

namespace GameCore::Map::Terrain { class CoastalLowlandDataModel; }

namespace GameCore::Cache::Map::Terrain {

using CoastalLowlandDataModel = GameCore::Map::Terrain::CoastalLowlandDataModel;

} // namespace GameCore::Cache::Map::Terrain

namespace GameCore::Map { class IInstance; }

#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Terrain_Manager.h"

namespace GameCore::Cache::Map::Terrain {

class CoastalLowlandDataHandler : public GameCore::Cache::Map::Terrain::CoastalLowlandDataModel {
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

} // namespace GameCore::Cache::Map::Terrain

namespace GameCore::Cache::Map { class Instance; }
namespace GameCore::Map { class IInstance; }
namespace GameCore::Map::Reflection { struct CoastalLowLand1; }
namespace GameCore::Map::Reflection { struct CoastalLowLandProtection1; }

#include "Civ6/Src/GameCore/Core/Cache/Cache_Map_Component.h"

#include "Civ6/Src/GameCore/Core/Common/Map_ComponentAccessor.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameCore::Cache::Map::Terrain {

class Manager : public GameCore::Cache::Map::Component::IInstance {
    using ParentType = GameCore::Map::IInstance;
protected:
    static uint ms_uiComponentIndex;
    GameCore::Cache::Map::Terrain::CoastalLowlandDataHandler m_kCoastalLowlandData;
public:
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
    const GameCore::Cache::Map::Instance & GetParent() const;
    GameCore::Cache::Map::Instance & EditParent();
    // XP2 declaration 0x28174b0
    Manager(GameCore::Cache::Map::Terrain::Manager::ParentType * pkParent);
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
};

// Linux XP2 RVA 0x2815d50
inline CoastalLowlandDataHandler& Manager::EditCoastalLowlands() { return m_kCoastalLowlandData; }

// Linux XP2 RVA 0x2817880
inline const CoastalLowlandDataModel& Manager::GetCoastalLowlands() const { return m_kCoastalLowlandData; }

// Linux XP2 RVA 0x2c8bff0
inline bool Manager::IsFlooded(int iPlotIndex) const { return GetCoastalLowlands().IsFlooded(iPlotIndex); }

// Linux XP2 RVA 0x2c8c010
inline bool Manager::IsSubmerged(int iPlotIndex) const { return GetCoastalLowlands().IsSubmerged(iPlotIndex); }

inline void CoastalLowlandDataHandler::Update(const GameCore::Map::Terrain::CoastalLowlandDataModel& kSource) {
    m_aCoastalLowlands = kSource.*(&CoastalLowlandDataHandler::m_aCoastalLowlands);
}
}

#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Manager.h"
namespace GameCore::Cache::Map::Terrain {
inline const Manager& Manager::Get(const GameCore::Map::IInstance* pkParent) {
    return *static_cast<const Manager*>(pkParent->GetComponentByIndex(ms_uiComponentIndex));
}
}
namespace GameCore::Cache::Map::Terrain {
inline const Manager& Manager::Get(const GameCore::Map::IInstance& kParent) {
    return *static_cast<const Manager*>(kParent.GetComponentByIndex(ms_uiComponentIndex));
}
}
namespace GameCore::Cache::Map::Terrain {
inline Manager& Manager::Edit(GameCore::Map::IInstance* pkParent) {
    return *static_cast<Manager*>(pkParent->EditComponentByIndex(ms_uiComponentIndex));
}
}
namespace GameCore::Cache::Map::Terrain {
inline Manager& Manager::Edit(GameCore::Map::IInstance& kParent) {
    return *static_cast<Manager*>(kParent.EditComponentByIndex(ms_uiComponentIndex));
}
}

namespace GameCore::Cache::Map::Terrain {
inline void Manager::FillCacheFromSource(CoastalLowlandDataHandler* pkBuffer) const {
    if (pkBuffer) pkBuffer->Update(GameCore::Map::Terrain::Manager::Get().GetCoastalLowlands());
}
}
