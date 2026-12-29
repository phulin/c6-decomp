#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Rules::Units {

enum InstanceKind { UNITS = -518305530, };

} // namespace GameCore::Rules::Units

namespace GameCore::Player { class Instance; }
namespace GameCore { struct PlotCoord; }
namespace GameCore::Unit { class Instance; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

#include "Civ6/Src/GameCore/Core/Common/Rules_IInstance.h"
#include "Civ6/Src/GameCore/Shared/Base/Rules_Units_Shared.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"

namespace GameCore::Rules::Units {

class Instance : public GameCore::Rules::Units::Shared::Instance, public GameCore::Rules::IInstance {
protected:
    uint m_uiLastReadVersion;
public:
    // XP2 declaration 0x2bf3fe0
    Instance();
    // XP2 declaration 0x2bf3fb0
    virtual bool IsKindOf(uint uiType) const;
    // XP2 declaration 0x2bf3fd0
    virtual bool IsFinalKindOf(uint uiType) const;
    // XP2 declaration 0x2bf56e0
    virtual uint GetID() const;
    // XP2 declaration 0x2bf4030
    virtual void Initialize();
    // XP2 declaration 0x2bf4040
    virtual void InitializePostLoad();
    // XP2 declaration 0x2bf4050
    virtual void Uninitialize();
    // XP2 declaration 0x2bf4010
    virtual void Read(::Serialization::IStream & stream);
    // XP2 declaration 0x2bf4020
    virtual void Write(::Serialization::OStream & stream);
    // XP2 declaration 0x2bf4080
    GameCore::UnitTypes GetAvailableUpgrade(const GameCore::Definition::UnitReference & pkUnit, const GameCore::Player::Instance * pkPlayer);
    // XP2 declaration 0x2bf4260
    int GetUpgradeCost(GameCore::UnitTypes eCurrentUnit, GameCore::UnitTypes eUpgradeUnit, const GameCore::Player::Instance * pkPlayer, int iDiscount, GameCore::MilitaryFormationTypes eMilitaryFormation, const GameCore::Unit::Instance * pkReferenceUnit);
    // XP2 declaration 0x2bf50f0
    GameCore::UnitTypes GetUpgradeUnitTypeForGoodyHut(const GameCore::Unit::Instance * pkUnit);
    // XP2 declaration 0x2bf52d0
    bool CanUpgradeUnitWithGoodyHut(const GameCore::Unit::Instance * pkUnit);
    // XP2 declaration 0x2bf4190
    bool HasPrerequisites(const GameCore::Definition::UnitReference & pkUnit, const GameCore::Player::Instance * pkPlayer);
    // XP2 declaration 0x2bf4560
    bool IsUnitObsolete(GameCore::UnitTypes eUnit, const GameCore::Player::Instance & kPlayer);
    // XP2 declaration 0x2bf4650
    GameCore::UnitTypes HasAvailableReplacementForUnit(GameCore::UnitTypes eUnit, const GameCore::Player::Instance & kPlayer);
    // XP2 declaration 0x2bf4770
    bool CanFormMilitaryFormation(GameCore::PlayerTypes ePlayer, GameCore::DomainTypes eDomain, GameCore::MilitaryFormationTypes eMilitaryFormation, const GameCore::Unit::Instance * pkUnit);
    // XP2 declaration 0x2bf4940
    void ViewUnit(GameCore::PlayerTypes eViewer, const GameCore::Unit::Instance * pkUnit);
    // XP2 declaration 0x2bf49d0
    void ViewUnit(GameCore::PlayerTypes eViewer, const GameCore::Unit::Instance * pkUnit, int iRevealedFromPlotIndex, bool bFirstRevealOfPlotForViewer);
    // XP2 declaration 0x2bf4a70
    void UnitMoved(const GameCore::Unit::Instance * pkUnit, const GameCore::PlotCoord kPrevLocation);
    // XP2 declaration 0x2bf4c10
    void HealUnit(GameCore::Unit::Instance * pkUnit);
};

inline uint Instance::GetID() const { return 0xe11b4906; }
}

namespace GameCore::Rules { class IInstance; }
namespace GameCore::Rules::Units { class Instance; }

namespace GameCore::Rules::Units {

// XP2 declaration 0x2bf3f20
GameCore::Rules::IInstance * Create();
// XP2 declaration 0x2bf3fa0
GameCore::Rules::Units::Instance & Get();

} // namespace GameCore::Rules::Units
