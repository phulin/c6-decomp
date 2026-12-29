#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Rules::Diplomacy {

enum InstanceKind { DIPLOMACY = -59564507, };

} // namespace GameCore::Rules::Diplomacy

namespace GameCore::Map::Plot { class Instance; }
namespace GameCore::Player { class ComponentID; }
namespace GameCore { struct PlotCoord; }
namespace GameCore::Unit { class Instance; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

#include "Civ6/Src/GameCore/Shared/Base/Rules_Diplomacy_Shared.h"
#include "Civ6/Src/GameCore/Core/Common/Rules_IInstance.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"

namespace GameCore::Rules::Diplomacy {

class Instance : public GameCore::Rules::Diplomacy::Shared::Instance, public GameCore::Rules::IInstance {
protected:
    uint m_uiLastReadVersion;
public:
    // XP2 declaration 0x2be26b0
    Instance();
    // XP2 declaration 0x2be2680
    virtual bool IsKindOf(uint uiType) const;
    // XP2 declaration 0x2be26a0
    virtual bool IsFinalKindOf(uint uiType) const;
    // XP2 declaration 0x2be2b80
    virtual uint GetID() const;
    // XP2 declaration 0x2be2700
    virtual void Initialize();
    // XP2 declaration 0x2be2710
    virtual void InitializePostLoad();
    // XP2 declaration 0x2be2720
    virtual void Uninitialize();
    // XP2 declaration 0x2be26e0
    virtual void Read(::Serialization::IStream & stream);
    // XP2 declaration 0x2be26f0
    virtual void Write(::Serialization::OStream & stream);
    // XP2 declaration 0x2be2750
    bool AlliesShareVisibility();
    // XP2 declaration 0x2be2780
    void ViewPlot(GameCore::PlayerTypes eViewer, const GameCore::Map::Plot::Instance * pkPlot, int iRevealedFromPlotIndex, bool bFirstRevealForViewer, GameCore::RevealedState eRevealedState, GameCore::Player::ComponentID kViewingObject);
    // XP2 declaration 0x2be2880
    void ViewUnit(GameCore::PlayerTypes eViewer, const GameCore::Unit::Instance * pkUnit, const GameCore::Map::Plot::Instance * pkPlot, int iRevealedFromPlotIndex, bool bFirstRevealForViewer, GameCore::Player::ComponentID kViewingObject);
    // XP2 declaration 0x2be2980
    void UnitMoved(const GameCore::Unit::Instance * pkUnit, const GameCore::PlotCoord kPrevLocation);
    // XP2 declaration 0x2be2ae0
    int GetWorldCongressTurnsBetweenSessions();
    // XP2 declaration 0x2be2b10
    int GetWorldCongressTurnsBetweenSpecialSessions();
};

inline uint Instance::GetID() const { return 0xfc731e25; }
}

namespace GameCore::Rules::Diplomacy { class Instance; }
namespace GameCore::Rules { class IInstance; }

namespace GameCore::Rules::Diplomacy {

// XP2 declaration 0x2be25f0
GameCore::Rules::IInstance * Create();
// XP2 declaration 0x2be2670
GameCore::Rules::Diplomacy::Instance & Get();

} // namespace GameCore::Rules::Diplomacy
