#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Unit {

class Espionage {
public:
    // XP2 declaration 0x2c15fe0
    ~Espionage();
    // XP2 declaration 0x2c16490
    // DWARF: Localization::String GetLootName() const;
    xp2::Type<"Localization::String"> GetLootName() const;
    // XP2 declaration 0x2c16600
    // DWARF: Localization::String GetPursuingSpyName() const;
    xp2::Type<"Localization::String"> GetPursuingSpyName() const;
    // XP2 declaration 0x2c16680
    // DWARF: AutoVariableString toString() const;
    xp2::Type<"AutoVariableString"> toString() const;
    // XP2 declaration 0x2c2d440
    GameCore::Unit::Espionage & operator=(const GameCore::Unit::Espionage &);
private:
    xp2::Type<"GameCore::ParentPtr<GameCore::Unit::Instance>"> m_pUnit;  // 0x0
    GameCore::Unit::EspionageBonusList m_aEspionageBonuses;  // 0x8
    GameCore::Unit::EspionageTimeReductionList m_aEspionageTimeReductions;  // 0x28
    GameCore::UnitOperationTypes m_eOperation;  // 0x48
    int m_iOperationEndTurn;  // 0x4c
    GameCore::PlotCoord m_kOperationEndDestination;  // 0x50
    int m_iEstablishInCityTimeReduction;  // 0x58
    int m_iEscapeBoost;  // 0x5c
    int m_iBoostAllSpies;  // 0x60
    int m_iNerfAllEnemySpies;  // 0x64
    int m_iVisibilityReductionAllCities;  // 0x68
    int m_iCounterSpyAdjacentLevelBoost;  // 0x6c
    GameCore::DistrictTypes m_eEscapeRoute;  // 0x70
    GameCore::TechTypes m_eStolenBoost;  // 0x74
    int m_iSiphonedGold;  // 0x78
    GameCore::GreatWorkListIndex m_iStolenGreatWorkIndex;  // 0x7c
    bool m_bCounterSpyEntireCity;  // 0x80
    bool m_bEscaping;  // 0x81
};

} // namespace xp2::GameCore::Unit
