#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Rules::Improvements {

enum InstanceKind { IMPROVEMENT = -767798966, };

} // namespace GameCore::Rules::Improvements

namespace GameCore::Map::Plot { class Instance; }
namespace GameCore::Player { class Instance; }
namespace GameCore { struct PlotCoord; }
namespace GameCore::Unit { class Instance; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Core/Common/Rules_IInstance.h"
#include "Civ6/Src/GameCore/Shared/Base/Rules_Improvement_Shared.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"

namespace GameCore::Rules::Improvements {

class Instance : public GameCore::Rules::Improvements::Shared::Instance, public GameCore::Rules::IInstance {
protected:
    uint m_uiLastReadVersion;
public:
    // XP2 declaration 0x2bea8f0
    Instance();
    // XP2 declaration 0x2bea8c0
    virtual bool IsKindOf(uint uiType) const;
    // XP2 declaration 0x2bea8e0
    virtual bool IsFinalKindOf(uint uiType) const;
    // XP2 declaration 0x2bec1b0
    virtual uint GetID() const;
    // XP2 declaration 0x2bea940
    virtual void Initialize();
    // XP2 declaration 0x2bea950
    virtual void InitializePostLoad();
    // XP2 declaration 0x2bea960
    virtual void Uninitialize();
    // XP2 declaration 0x2bea920
    virtual void Read(::Serialization::IStream & stream);
    // XP2 declaration 0x2bea930
    virtual void Write(::Serialization::OStream & stream);
    // XP2 declaration 0x2bea990
    void UnitMoved(GameCore::Unit::Instance * pkUnit, GameCore::PlotCoord kPreviousLocation);
    // XP2 declaration 0x2bea9e0
    bool UnitActivateImprovement(GameCore::Unit::Instance * pkUnit, const GameCore::Map::Plot::Instance * pkPlot);
    // XP2 declaration 0x2beb550
    int UnitTakeMovementDamage(GameCore::Unit::Instance * pkUnit, GameCore::PlotCoord kPreviousLocation);
    // XP2 declaration 0x2beb930
    void ExecuteImprovementCaptures(GameCore::Player::Instance * pkOwningPlayer);
    // XP2 declaration 0x2bebd00
    void HandleImprovementVisUpdates(const GameCore::Map::Plot::Instance * pkPlot, int iIncrementValue);
    // XP2 declaration 0x2bebea0
    void HandleImprovementVisResets(GameCore::PlayerTypes ePlayer);
};

inline uint Instance::GetID() const { return 0xd23c514a; }
}

namespace GameCore::Rules { class IInstance; }
namespace GameCore::Rules::Improvements { class Instance; }

namespace GameCore::Rules::Improvements {

// XP2 declaration 0x2bea830
GameCore::Rules::IInstance * Create();
// XP2 declaration 0x2bea8b0
GameCore::Rules::Improvements::Instance & Get();

} // namespace GameCore::Rules::Improvements
