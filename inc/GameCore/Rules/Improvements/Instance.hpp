#pragma once

#include "Libraries.hpp"

namespace GameCore::Map::Plot { class Instance; }
namespace GameCore::Player { class Instance; }
namespace GameCore { struct PlotCoord; }
namespace GameCore::Unit { class Instance; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "GameCore/PlayerTypes.hpp"
#include "GameCore/Rules/IInstance.hpp"
#include "GameCore/Rules/Improvements/Shared/Instance.hpp"
#include "uint.hpp"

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

} // namespace GameCore::Rules::Improvements
