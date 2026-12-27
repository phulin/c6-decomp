#pragma once

#include "Libraries.hpp"

class AutoVariableString;

#include "GameCore/FeatureTypes.hpp"
#include "GameCore/Map/Feature/Eruption.hpp"
#include "GameCore/Map/Feature/EruptionList.hpp"
#include "GameCore/Map/Feature/IVolcano.hpp"
#include "GameCore/Map/Feature/PlotIndexVector.hpp"
#include "GameCore/RandomEventSeverityTypes.hpp"

namespace GameCore::Map::Feature {

class NaturalWonderVolcano : public GameCore::Map::Feature::IVolcano {
public:
    GameCore::FeatureTypes m_eNaturalWonderVolcano;
    GameCore::Map::Feature::PlotIndexVector m_aPlotIndices;
    GameCore::Map::Feature::EruptionList m_aEruptions;
    // XP2 declaration 0x2dd9a80
    virtual bool IsNaturalWonder() const;
    // XP2 declaration 0x2dd9a90
    virtual bool IsActive() const;
    // XP2 declaration 0x2dd29e0
    virtual bool IsErupting(GameCore::RandomEventSeverityTypes * pSeverityOut, int * piRemainingTurns) const;
    // XP2 declaration 0x2dd26e0
    virtual int GetEruptions(GameCore::RandomEventSeverityTypes eSeverity) const;
    // XP2 declaration 0x2dd2730
    void SetErupting(const GameCore::Map::Feature::Eruption & kEruption);
    // XP2 declaration 0x2dd2880
    void DoTurn(int iCurrentTurn);
    // XP2 declaration 0x2dd99d0
    AutoVariableString toString() const;
};

} // namespace GameCore::Map::Feature
