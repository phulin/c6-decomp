#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Game::History { class Moment; }
namespace GameCore::Message { class Handle; }
namespace GameCore { struct PlotCoord; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::Game::History {

class IHistoricMomentDispatcher {
    std::vector<GameCore::Message::Handle, std::allocator<GameCore::Message::Handle> > m_Handles;
public:
    // XP2 declaration 0x29ed790
    // XP2 declaration 0x29eda10
    virtual ~IHistoricMomentDispatcher();
    virtual bool Initialize() = 0;
    // XP2 declaration 0x29ed4f0
    virtual void Shutdown();
protected:
    // XP2 declaration 0x29e1730
    void HandleMoment(GameCore::Game::History::Moment & moment);
    // XP2 declaration 0x29e1760
    bool HasMoment(GameCore::MomentTypes eMoment, GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x29e17e0
    bool HasMomentWithData(GameCore::MomentTypes eMoment, GameCore::MomentDataTypes eMomentDataType, int iMomentDataValue, GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x29e1880
    bool HasMomentWithActionPlot(GameCore::MomentTypes eMoment, GameCore::PlotCoord kActionPlot, GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x29e3e20
    // XP2 declaration 0x29e5680
    // XP2 declaration 0x29e5ad0
    // XP2 declaration 0x29e6040
    // XP2 declaration 0x29e66a0
    // XP2 declaration 0x29e6ac0
    // XP2 declaration 0x29e6f50
    // XP2 declaration 0x29e76a0
    // XP2 declaration 0x29eb750
    // XP2 declaration 0x29eb890
    // XP2 declaration 0x29eb980
    // XP2 declaration 0x29ebac0
    // XP2 declaration 0x29ebbe0
    // XP2 declaration 0x29ebd00
    // XP2 declaration 0x29ebe40
    // XP2 declaration 0x29ebf30
    // XP2 declaration 0x29ec020
    // XP2 declaration 0x29ec110
    // XP2 declaration 0x29ec200
    // XP2 declaration 0x29ec300
    // XP2 declaration 0x29ec3f0
    // XP2 declaration 0x29ec4f0
    // XP2 declaration 0x29ec5e0
    // XP2 declaration 0x29ec6e0
    // XP2 declaration 0x29ec7d0
    // XP2 declaration 0x29ec8f0
    // XP2 declaration 0x29ec9e0
    // XP2 declaration 0x29ecb00
    // XP2 declaration 0x29ecc50
    // XP2 declaration 0x29ecd50
    // XP2 declaration 0x29ece40
    // XP2 declaration 0x29ecf40
    // XP2 declaration 0x29ed080
    // XP2 declaration 0x29ed1c0
    // XP2 declaration 0x29ed300
    // XP2 declaration 0x29ed3f0
    template<class MethodT0, class MethodT1>
    void Listen(MethodT0 & signal, MethodT1 slot);
};

} // namespace GameCore::Game::History

#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_History_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_History_Moment.h"

namespace GameCore::Game::History {
inline void IHistoricMomentDispatcher::Shutdown() {
    for (auto& handle : m_Handles) handle.Unsubscribe();
}
}

#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include <utility>

namespace GameCore::Game::History {

// Linux XP2 RVA 0x29e6040
// Linux XP2 RVA 0x29e5680
// Linux XP2 RVA 0x29e3e20
// Linux XP2 RVA 0x29e5ad0
// Linux XP2 RVA 0x29e66a0
// Linux XP2 RVA 0x29e6f50
// Linux XP2 RVA 0x29e76a0
// Linux XP2 RVA 0x29e6ac0
// Linux XP2 RVA 0x29eb750
// Linux XP2 RVA 0x29eb890
// Linux XP2 RVA 0x29eb980
// Linux XP2 RVA 0x29ebac0
// Linux XP2 RVA 0x29ebbe0
// Linux XP2 RVA 0x29ebd00
// Linux XP2 RVA 0x29ebe40
// Linux XP2 RVA 0x29ebf30
// Linux XP2 RVA 0x29ec020
// Linux XP2 RVA 0x29ec110
// Linux XP2 RVA 0x29ec200
// Linux XP2 RVA 0x29ec300
// Linux XP2 RVA 0x29ec3f0
// Linux XP2 RVA 0x29ec4f0
// Linux XP2 RVA 0x29ec5e0
// Linux XP2 RVA 0x29ec6e0
// Linux XP2 RVA 0x29ec7d0
// Linux XP2 RVA 0x29ec8f0
// Linux XP2 RVA 0x29ec9e0
// Linux XP2 RVA 0x29ecb00
// Linux XP2 RVA 0x29ecc50
// Linux XP2 RVA 0x29ecd50
// Linux XP2 RVA 0x29ece40
// Linux XP2 RVA 0x29ecf40
// Linux XP2 RVA 0x29ed080
// Linux XP2 RVA 0x29ed1c0
// Linux XP2 RVA 0x29ed300
// Linux XP2 RVA 0x29ed3f0
template<class Signal, class Slot>
void IHistoricMomentDispatcher::Listen(Signal& signal, Slot slot) {
    auto handle = signal.Subscribe(slot);
    m_Handles.emplace_back(std::move(handle));
}

inline IHistoricMomentDispatcher::~IHistoricMomentDispatcher() = default;

} // namespace GameCore::Game::History

namespace GameCore::Message { class Handle; }

namespace GameCore::Game::History::OnFindNewContinent {

// XP2 declaration 0x29e1c00
void HandleSignal(GameCore::PlayerTypes ePlayer, GameCore::ContinentTypes eContinent);
// XP2 declaration 0x29e1b90
GameCore::Message::Handle SubscribeToSignal();
// XP2 declaration 0x29e1d10
void UnsubscribeFromSignal(GameCore::Message::Handle handle);

} // namespace GameCore::Game::History::OnFindNewContinent

namespace GameCore::Message { class Handle; }
namespace GameCore { struct PlotCoord; }

namespace GameCore::Game::History::OnFindWonder {

// XP2 declaration 0x29e1dc0
void HandleSignal(GameCore::PlayerTypes ePlayer, GameCore::FeatureTypes eNaturalWonder, GameCore::PlotCoord kLocation);
// XP2 declaration 0x29e1d50
GameCore::Message::Handle SubscribeToSignal();
// XP2 declaration 0x29e1f10
void UnsubscribeFromSignal(GameCore::Message::Handle handle);

} // namespace GameCore::Game::History::OnFindWonder

namespace GameCore::Message { class Handle; }
namespace GameCore::Unit { class Instance; }

namespace GameCore::Game::History::OnGreatPersonCreated {

// XP2 declaration 0x29e19c0
void HandleSignal(const GameCore::Unit::Instance * pkUnit, GameCore::GreatPersonIndividualTypes eIndividualType, GameCore::YieldTypes ePatronageYield, int iPatronagePercent);
// XP2 declaration 0x29e1950
GameCore::Message::Handle SubscribeToSignal();
// XP2 declaration 0x29e1b50
void UnsubscribeFromSignal(GameCore::Message::Handle handle);

} // namespace GameCore::Game::History::OnGreatPersonCreated

namespace GameCore::Message { class Handle; }
namespace GameCore::Unit { class Instance; }

namespace GameCore::Game::History::OnImprovementDestroyedByUnit {

// XP2 declaration 0x29e1fc0
void HandleSignal(GameCore::ImprovementTypes eImprovementType, const GameCore::Unit::Instance * pkUnit);
// XP2 declaration 0x29e1f50
GameCore::Message::Handle SubscribeToSignal();
// XP2 declaration 0x29e2200
void UnsubscribeFromSignal(GameCore::Message::Handle handle);

} // namespace GameCore::Game::History::OnImprovementDestroyedByUnit

namespace GameCore::Message { class Handle; }

namespace GameCore::Game::History::OnPantheonFounded {

// XP2 declaration 0x29e22d0
void HandleSignal(GameCore::PlayerTypes ePlayer, GameCore::BeliefTypes eBelief);
// XP2 declaration 0x29e2260
GameCore::Message::Handle SubscribeToSignal();
// XP2 declaration 0x29e23f0
void UnsubscribeFromSignal(GameCore::Message::Handle handle);

} // namespace GameCore::Game::History::OnPantheonFounded

namespace GameCore::Message { class Handle; }
namespace GameCore::Player { class Instance; }

namespace GameCore::Game::History::OnPlayerGaveInfluenceToken {

// XP2 declaration 0x29e24a0
void HandleSignal(const GameCore::Player::Instance * pkGivingPlayer, const GameCore::Player::Instance * pkReceivingPlayer, int iNumTokens, GameCore::PlayerTypes eSuzerainBeforeChange, bool bLevyActiveBeforeChange);
// XP2 declaration 0x29e2430
GameCore::Message::Handle SubscribeToSignal();
// XP2 declaration 0x29e26f0
void UnsubscribeFromSignal(GameCore::Message::Handle handle);

} // namespace GameCore::Game::History::OnPlayerGaveInfluenceToken

namespace GameCore::Message { class Handle; }

namespace GameCore::Game::History::OnPlayerLevyMilitary {

// XP2 declaration 0x29e27a0
void HandleSignal(GameCore::PlayerTypes eLevyingPlayer, GameCore::PlayerTypes eProvidingPlayer);
// XP2 declaration 0x29e2730
GameCore::Message::Handle SubscribeToSignal();
// XP2 declaration 0x29e2930
void UnsubscribeFromSignal(GameCore::Message::Handle handle);

} // namespace GameCore::Game::History::OnPlayerLevyMilitary

namespace GameCore::Message { class Handle; }
namespace GameCore::Player { class Instance; }

namespace GameCore::Game::History::OnPlayersMet {

// XP2 declaration 0x29e2a00
void HandleSignal(const GameCore::Player::Instance * pkFirstPlayer, const GameCore::Player::Instance * pkSecondPlayer);
// XP2 declaration 0x29e2990
GameCore::Message::Handle SubscribeToSignal();
// XP2 declaration 0x29e2d20
void UnsubscribeFromSignal(GameCore::Message::Handle handle);

} // namespace GameCore::Game::History::OnPlayersMet

namespace GameCore::Map::Plot { class Instance; }
namespace GameCore::Message { class Handle; }

namespace GameCore::Game::History::OnPlotTriggerGoodyHut {

// XP2 declaration 0x29e2f90
void HandleSignal(const GameCore::Map::Plot::Instance * pkPlot, GameCore::GoodyHutTypes eGoodyHutType);
// XP2 declaration 0x29e2f20
GameCore::Message::Handle SubscribeToSignal();
// XP2 declaration 0x29e30a0
void UnsubscribeFromSignal(GameCore::Message::Handle handle);

} // namespace GameCore::Game::History::OnPlotTriggerGoodyHut

namespace GameCore::Message { class Handle; }
namespace GameCore::Unit { class Instance; }

namespace GameCore::Game::History::OnUnitTriggerGoodyHut {

// XP2 declaration 0x29e2dd0
void HandleSignal(const GameCore::Unit::Instance * pkUnit, GameCore::GoodyHutTypes eGoodyHutType);
// XP2 declaration 0x29e2d60
GameCore::Message::Handle SubscribeToSignal();
// XP2 declaration 0x29e2ee0
void UnsubscribeFromSignal(GameCore::Message::Handle handle);

} // namespace GameCore::Game::History::OnUnitTriggerGoodyHut

namespace GameCore::Message { class Handle; }
namespace GameCore::Player { class Instance; }

namespace GameCore::Game::History::OnWarDeclared {

// XP2 declaration 0x29e3150
void HandleSignal(const GameCore::Player::Instance * pkInitator, const GameCore::Player::Instance * pkRecipient, GameCore::WarTypes eWarType, bool bIsJointWar);
// XP2 declaration 0x29e30e0
GameCore::Message::Handle SubscribeToSignal();
// XP2 declaration 0x29e32b0
void UnsubscribeFromSignal(GameCore::Message::Handle handle);

} // namespace GameCore::Game::History::OnWarDeclared

namespace GameCore::Message { class Handle; }
namespace GameCore { struct PlotCoord; }

namespace GameCore::Game::History::OnWorldCircumnavigated {

// XP2 declaration 0x29e3360
void HandleSignal(GameCore::PlayerTypes ePlayer, const GameCore::PlotCoord & kLocation);
// XP2 declaration 0x29e32f0
GameCore::Message::Handle SubscribeToSignal();
// XP2 declaration 0x29e3460
void UnsubscribeFromSignal(GameCore::Message::Handle handle);

} // namespace GameCore::Game::History::OnWorldCircumnavigated
