#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Rules/Combat/Shared/Instance.hpp"
#include "GameCore/Rules/IInstance.hpp"

namespace GameCore::Rules::Combat {

class Instance : public GameCore::Rules::Combat::Shared::Instance, public GameCore::Rules::IInstance {
public:
    bool IsKindOf(unsigned int uiType) const override;
    bool IsFinalKindOf(unsigned int uiType) const override;
    Instance();
    // XP2 declaration 0x2bd8910
    virtual void Read(Serialization::IStream & stream);
    // XP2 declaration 0x2bd8920
    virtual void Write(Serialization::OStream & stream);
    // XP2 declaration 0x2be0030
    bool IsBetterAntiAirThan(const GameCore::Unit::Instance * pNewUnit, const GameCore::Unit::Instance * pExistingUnit, const GameCore::District::Instance * pkAttacker);
    bool CanDeployWMD(const GameCore::District::Instance * pkAttacker, int iInitialDamage, GameCore::Combat::Results * pkResults);
protected:
    bool CanAttackPlayer(PlayerTypes attacker, PlayerTypes defender, CombatTypes type);
    bool CanWMDStrikePlayer(GameCore::PlayerTypes eAttackingPlayer, GameCore::PlayerTypes eDefendingPlayer);
public:
    bool CanWMDStrikePlot(const GameCore::PlayerTypes eAttacker, const GameCore::WMDTypes eWMD, const GameCore::Map::Plot::Instance * pkPlot);
    ~Instance() override;
    unsigned int state; // m_uiLastReadVersion
};

} // namespace GameCore::Rules::Combat
