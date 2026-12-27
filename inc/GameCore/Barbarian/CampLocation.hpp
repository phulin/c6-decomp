#pragma once

#include "Libraries.hpp"

class AutoVariableString;

namespace GameCore::Barbarian {

class CampLocation {
    int m_iPlotIndex;
public:
    // XP2 declaration 0x2833270
    AutoVariableString toString() const;
    // XP2 declaration 0x2832ce0
    CampLocation();
    CampLocation(const GameCore::Barbarian::CampLocation &);
    CampLocation(GameCore::Barbarian::CampLocation &&);
    // XP2 declaration 0x28337f0
    GameCore::Barbarian::CampLocation & operator=(const GameCore::Barbarian::CampLocation & rhs);
    // XP2 declaration 0x2839610
    GameCore::Barbarian::CampLocation & operator=(GameCore::Barbarian::CampLocation && rhs);
    // XP2 declaration 0x2831cf0
    void SetPlotIndex(int iIndex);
    // XP2 declaration 0x2831ce0
    int GetPlotIndex() const;
};

} // namespace GameCore::Barbarian
