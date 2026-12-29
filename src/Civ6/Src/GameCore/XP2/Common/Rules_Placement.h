#pragma once

#include "Reconstruction/inc/Libraries.hpp"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"

namespace GameCore::Rules::Placement {

enum class MapLayers : uint { MAP_LAYER_TRADE_UNIT = 1, MAP_LAYER_SPY_UNIT = 2, MAP_LAYER_RELIGIOUS_UNIT = 3, };

enum InstanceKind { PLACEMENT = -202992610, };

} // namespace GameCore::Rules::Placement

namespace GameCore::Definition { class Unit; }
namespace GameCore::Map::Plot { class Instance; }
namespace GameCore { struct PlotCoord; }
namespace GameCore::Unit { class Instance; }

#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"

namespace GameCore::Rules::Placement {

struct ExpelOptions {
    enum FailureAction { KEEP_ON_FAILURE = 0, KILL_ON_FAILURE = 1, };
    using ExpelFailedHandlerFunc = std::function<GameCore::Rules::Placement::ExpelOptions::FailureAction (GameCore::Unit::Instance *, GameCore::PlotCoord, GameCore::Rules::Placement::ExpelOptions *)>;
    using ExpelTerrioryCheckFunction = std::function<bool (GameCore::Rules::Placement::ExpelOptions *, const GameCore::Map::Plot::Instance *, const GameCore::Unit::Instance *, const GameCore::Definition::Unit *)>;
    using ExpelReason = GameCore::Player::Diplomacy::ExpelReason;
    GameCore::Rules::Placement::ExpelOptions::ExpelFailedHandlerFunc ExpelFailedHandler;
    GameCore::Rules::Placement::ExpelOptions::ExpelTerrioryCheckFunction ExpelTerrioryCheckHandler;
    GameCore::Rules::Placement::ExpelOptions::FailureAction eOnFailureAction;
    GameCore::Map::UnitLayers eMapLayer;
    GameCore::Rules::Placement::ExpelOptions::ExpelReason eReason;
    GameCore::Player::ComponentID kExpeller;
    GameCore::Player::ComponentID kExpellee;
    // XP2 declaration 0x2882f20
    ExpelOptions();
    ExpelOptions(GameCore::Rules::Placement::ExpelOptions::FailureAction);
    // XP2 declaration 0x2bef010
    void Clear();
    // XP2 declaration 0x2bf1080
    void SetExpeller(GameCore::Player::ComponentID kSetTo);
    void SetExpellee(GameCore::Player::ComponentID);
    void SetReason(GameCore::Rules::Placement::ExpelOptions::ExpelReason);
    // XP2 declaration 0x2bf1090
    void SetFailureAction(GameCore::Rules::Placement::ExpelOptions::FailureAction eSetTo);
};

} // namespace GameCore::Rules::Placement

namespace GameCore::Player { class CityID; }
namespace GameCore::Player { class ComponentID; }
namespace GameCore::Player { class Instance; }
namespace GameCore { struct PlotCoord; }
namespace GameCore::Unit { class Instance; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "Civ6/Src/GameCore/Shared/Base/ObjectPairingManager.h"

#include "Civ6/Src/GameCore/Core/Common/Rules_IInstance.h"

#include "Civ6/Src/GameCore/Shared/Base/Rules_Placement_Shared.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::Rules::Placement {

class Instance : public GameCore::Rules::Placement::Shared::Instance, public GameCore::Rules::IInstance {
protected:
    uint m_uiLastReadVersion;
public:
    // XP2 declaration 0x2bef120
    Instance();
    // XP2 declaration 0x2bef0f0
    virtual bool IsKindOf(uint uiType) const;
    // XP2 declaration 0x2bef110
    virtual bool IsFinalKindOf(uint uiType) const;
    // XP2 declaration 0x2bf10c0
    virtual uint GetID() const;
    // XP2 declaration 0x2bef1a0
    virtual void Initialize();
    // XP2 declaration 0x2bef1b0
    virtual void InitializePostLoad();
    // XP2 declaration 0x2bef330
    virtual void Uninitialize();
    // XP2 declaration 0x2bef360
    virtual uint GetDefaultMapLayer(const GameCore::Unit::Instance * pkUnit);
    // XP2 declaration 0x2bef3a0
    virtual uint GetDefaultMapLayer(GameCore::UnitTypes eType);
    // XP2 declaration 0x2bef410
    virtual void AwardPostMoveBonuses(GameCore::Unit::Instance * pkInstance, const GameCore::PlotCoord & kWhere);
    // XP2 declaration 0x2bef4b0
    virtual void NotifyBarbarianApproach(GameCore::Unit::Instance * pkInstance, const GameCore::PlotCoord & kWhere);
    // XP2 declaration 0x2bef6d0
    virtual void EmbarkedStateChange(GameCore::Unit::Instance * pkInstance, bool bNewState, bool bWasMove);
    // XP2 declaration 0x2bef9a0
    virtual void ExecuteForcedUnitRebase(GameCore::Player::Instance * pkPlayer);
    // XP2 declaration 0x2bef760
    virtual void ExecuteForcedUnitRebase(const GameCore::ObjectPairing::IDArray & kChildArray, const GameCore::PlotCoord kParentLocation);
    // XP2 declaration 0x2bef910
    virtual void ExecuteForcedUnitRebase(const GameCore::Player::ComponentID kID, const GameCore::PlotCoord kParentLocation);
    // XP2 declaration 0x2befea0
    virtual void ExpelFromPlot(const GameCore::PlotCoord kLocation, GameCore::Rules::Placement::ExpelOptions * pkOptions);
    // XP2 declaration 0x2bf0620
    virtual void ExpelFromCity(GameCore::Rules::Placement::ExpelOptions * pkOptions);
    // XP2 declaration 0x2bf0750
    virtual void ExpelFromCity(const GameCore::Player::CityID kCityID, GameCore::Player::Diplomacy::ExpelReason eReason);
    // XP2 declaration 0x2befd40
    virtual void InitializeToDefault(GameCore::Rules::Placement::ExpelOptions * pkOptions, GameCore::Player::Diplomacy::ExpelReason eReason);
    // XP2 declaration 0x2befcd0
    virtual GameCore::Rules::Placement::ExpelOptions::ExpelFailedHandlerFunc GetExpelFailedFunction(GameCore::Player::Diplomacy::ExpelReason eReason);
    // XP2 declaration 0x2befcf0
    virtual void GetExpelFailedFunction(GameCore::Rules::Placement::ExpelOptions * pkOptions);
    // XP2 declaration 0x2befd80
    virtual GameCore::Rules::Placement::ExpelOptions::ExpelTerrioryCheckFunction GetExpelPlayerTerritoryCheckFunction(GameCore::Player::Diplomacy::ExpelReason eReason);
    // XP2 declaration 0x2befdc0
    virtual void GetExpelPlayerTerritoryCheckFunction(GameCore::Rules::Placement::ExpelOptions * pkOptions);
    // XP2 declaration 0x2befe10
    virtual GameCore::Rules::Placement::ExpelOptions::ExpelTerrioryCheckFunction GetExpelCityTerritoryCheckFunction(GameCore::Player::Diplomacy::ExpelReason eReason);
    // XP2 declaration 0x2befe50
    virtual void GetExpelCityTerritoryCheckFunction(GameCore::Rules::Placement::ExpelOptions * pkOptions);
    // XP2 declaration 0x2bef150
    virtual void Read(::Serialization::IStream & stream);
    // XP2 declaration 0x2bef160
    virtual void Write(::Serialization::OStream & stream);
};

inline void ExpelOptions::SetExpeller(Player::ComponentID id) { kExpeller = id; }
}
namespace GameCore::Rules::Placement {
inline void ExpelOptions::SetFailureAction(FailureAction action) { eOnFailureAction = action; }
}

namespace GameCore::Rules::Placement {

// Linux XP2 RVA 0x2882f20
inline ExpelOptions::ExpelOptions() { Clear(); }

inline uint Instance::GetID() const { return 0xf3e6941e; }
}

namespace GameCore::Rules { class IInstance; }
namespace GameCore::Rules::Placement { class Instance; }

namespace GameCore::Rules::Placement {

// XP2 declaration 0x2bef060
GameCore::Rules::IInstance * Create();
// XP2 declaration 0x2bef0e0
GameCore::Rules::Placement::Instance & Get();
// XP2 declaration 0x2889810
GameCore::Rules::Placement::Instance & GetInstance();

// Linux XP2 RVA 0x2889810
inline Instance& GetInstance() { return Get(); }

} // namespace GameCore::Rules::Placement
