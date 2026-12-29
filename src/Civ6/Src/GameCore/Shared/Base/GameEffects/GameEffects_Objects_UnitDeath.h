#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Combat { class Results; }
namespace GameCore::Game { class Instance; }
namespace GameEffects { class IModifierObject; }
namespace GameEffects { class IModifierObjectInterface; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Objects_ModifierObject.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"

namespace GameEffects::Objects { class UnitDeath; }
namespace Serialization {
Serialization::OStream & operator<<(Serialization::OStream &, const std::shared_ptr<GameEffects::Objects::UnitDeath> &);
Serialization::IStream & operator>>(Serialization::IStream &, std::shared_ptr<GameEffects::Objects::UnitDeath> &);
}

namespace GameEffects::Objects {

class UnitDeath final : public GameEffects::Objects::ModifierObject, public GameEffects::IGameInterface, public GameEffects::IPlotInterface, public GameEffects::IUnitDeathInterface, public GameEffects::IRandomInterface {
    friend ::Serialization::OStream & ::Serialization::operator<<(::Serialization::OStream &, const std::shared_ptr<GameEffects::Objects::UnitDeath> &);
    friend ::Serialization::IStream & ::Serialization::operator>>(::Serialization::IStream &, std::shared_ptr<GameEffects::Objects::UnitDeath> &);
    enum RandNumber { size = 3, };
    int m_UniqueID;
    GameCore::UnitTypes m_VictimUnit;
    GameCore::PlayerTypes m_VictimPlayer;
    GameCore::PlayerTypes m_KillingPlayer;
    GameCore::UnitTypes m_KillingUnit;
    GameCore::DistrictTypes m_KillingDistrict;
    GameCore::PlotCoord m_PlotID;
    int m_Turn;
    int m_RandNumbers[3];
public:
    // XP2 declaration 0x2373150
    UnitDeath(const GameCore::Combat::Results * combatResults, int UniqueID);
    // XP2 declaration 0x2373470
    virtual ~UnitDeath();
    // XP2 declaration 0x2373490
    virtual GameEffects::ModifierObjectTypeId GetTypeId() const;
    // XP2 declaration 0x2373530
    virtual GameEffects::IModifierObjectInterface * QueryInterface(const GameEffects::ModifierObjectTypeId & type, bool bAssert);
    // XP2 declaration 0x2373650
    virtual std::string ToString() const;
    // XP2 declaration 0x2373880
    virtual bool IsTemporary() const;
    // XP2 declaration 0x23734b0
    virtual std::string GetTypeName() const;
    // XP2 declaration 0x23734f0
    virtual std::string GetName() const;
    // XP2 declaration 0x2373790
    virtual bool operator<(const GameEffects::IModifierObject & rhs) const;
    // XP2 declaration 0x2373820
    virtual bool operator==(const GameEffects::IModifierObject & rhs) const;
    // XP2 declaration 0x2373890
    virtual GameCore::Game::Instance * EditGame();
    // XP2 declaration 0x2373460
    virtual const GameCore::Game::Instance * GetGame() const;
    // XP2 declaration 0x23738c0
    virtual const GameEffects::PlotReference GetPlot() const;
    // XP2 declaration 0x23738f0
    virtual const GameEffects::PlotIndex GetPlotIndex() const;
    // XP2 declaration 0x2373920
    virtual const GameCore::PlotCoord GetPlotLocation() const;
    // XP2 declaration 0x2373960
    virtual bool IsFixedLocation() const;
    // XP2 declaration 0x2434ed0
    virtual const GameCore::UnitTypes GetVictimUnitType() const;
    // XP2 declaration 0x2434ee0
    virtual const GameCore::PlayerTypes GetVictimPlayerType() const;
    // XP2 declaration 0x2434ef0
    virtual const GameCore::UnitTypes GetKillerUnitType() const;
    // XP2 declaration 0x2434f00
    virtual const GameCore::DistrictTypes GetKillerDistrictType() const;
    // XP2 declaration 0x2434f10
    virtual const GameCore::PlayerTypes GetKillerPlayerType() const;
    // XP2 declaration 0x2434f20
    virtual const int GetTurnOfDeath() const;
    // XP2 declaration 0x2373980
    virtual int GetRandomValue(int iIndex) const;
};

} // namespace GameEffects::Objects

// Linux XP2 RVA 0x2434ed0
inline const GameCore::UnitTypes GameEffects::Objects::UnitDeath::GetVictimUnitType() const {
    return m_VictimUnit;
}

// Linux XP2 RVA 0x2434ee0
inline const GameCore::PlayerTypes GameEffects::Objects::UnitDeath::GetVictimPlayerType() const {
    return m_VictimPlayer;
}

// Linux XP2 RVA 0x2434ef0
inline const GameCore::UnitTypes GameEffects::Objects::UnitDeath::GetKillerUnitType() const {
    return m_KillingUnit;
}

// Linux XP2 RVA 0x2434f00
inline const GameCore::DistrictTypes GameEffects::Objects::UnitDeath::GetKillerDistrictType() const {
    return m_KillingDistrict;
}

// Linux XP2 RVA 0x2434f10
inline const GameCore::PlayerTypes GameEffects::Objects::UnitDeath::GetKillerPlayerType() const {
    return m_KillingPlayer;
}

// Linux XP2 RVA 0x2434f20
inline const int GameEffects::Objects::UnitDeath::GetTurnOfDeath() const {
    return m_Turn;
}
