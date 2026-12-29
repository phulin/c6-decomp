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
inline void IHistoricMomentDispatcher::HandleMoment(GameCore::Game::History::Moment & moment) {
    if (Context::Globals::EditGame()) {
        auto& manager = Manager::Edit();
        manager.HandleMoment(moment);
    }
}
}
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

} // namespace GameCore::Game::History
