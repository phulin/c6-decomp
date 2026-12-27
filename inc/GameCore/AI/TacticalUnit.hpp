#pragma once

#include "Libraries.hpp"

namespace GameCore::Map::Plot { class Instance; }

#include "GameCore/PlotCoord.hpp"
#include "GameCore/UnitTypes.hpp"

namespace GameCore::AI {

class TacticalUnit {
    int m_iID;
    int m_iAuxData;
    int m_iMovesToTarget;
    GameCore::PlotCoord m_intermediateLocation;
    const GameCore::Map::Plot::Instance * m_pTarget;
    GameCore::UnitTypes m_unitType;
    int m_expectedTargetDamage;
    int m_expectedSelfDamage;
public:
    // XP2 declaration 0x21a3520
    TacticalUnit();
    // XP2 declaration 0x21a6d10
    bool operator<(const GameCore::AI::TacticalUnit & unit) const;
    // XP2 declaration 0x21a3560
    void SetID(int iID);
    // XP2 declaration 0x21a36a0
    int GetID() const;
    // XP2 declaration 0x21a3bb0
    void SetMovesToTarget(int iMoves);
    // XP2 declaration 0x21a6d40
    int GetMovesToTarget() const;
    // XP2 declaration 0x21a3600
    void SetTarget(const GameCore::Map::Plot::Instance * pPlot);
    // XP2 declaration 0x21a3a20
    const GameCore::Map::Plot::Instance * GetTarget() const;
    // XP2 declaration 0x21a3a60
    int GetAuxIntData() const;
    // XP2 declaration 0x21a3580
    void SetAuxIntData(int iAuxData);
    // XP2 declaration 0x21a36d0
    void SetIntermediateLocation(const GameCore::PlotCoord & loc);
    // XP2 declaration 0x21a3a10
    const GameCore::PlotCoord & GetIntermediateLocation() const;
    // XP2 declaration 0x21a3570
    void SetUnitType(GameCore::UnitTypes type);
    // XP2 declaration 0x21a3690
    GameCore::UnitTypes GetUnitType() const;
    // XP2 declaration 0x21a3c10
    void SetExpectedTargetDamage(int damage);
    // XP2 declaration 0x21a3940
    int GetExpectedTargetDamage() const;
    // XP2 declaration 0x21a3c20
    void SetExpectedSelfDamage(int damage);
    // XP2 declaration 0x21a3930
    int GetExpectedSelfDamage() const;
};

} // namespace GameCore::AI
