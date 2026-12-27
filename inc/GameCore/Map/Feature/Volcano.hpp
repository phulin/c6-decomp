#pragma once

#include "Libraries.hpp"

class AutoVariableString;
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "FixedPointT.hpp"
#include "GameCore/Map/Feature/Eruption.hpp"
#include "GameCore/Map/Feature/EruptionList.hpp"
#include "GameCore/Map/Feature/IVolcano.hpp"
#include "GameCore/Map/Feature/PlotIndexVector.hpp"
#include "GameCore/NamedVolcanoTypes.hpp"
#include "GameCore/RandomEventSeverityTypes.hpp"
#include "String/Basic.hpp"
#include "String/BasicT.hpp"
#include "uint.hpp"

namespace GameCore::Map::Feature { class Volcano; }
namespace Serialization {
Serialization::OStream & operator<<(Serialization::OStream &, const GameCore::Map::Feature::Volcano &);
Serialization::IStream & operator>>(Serialization::IStream &, GameCore::Map::Feature::Volcano &);
}

namespace GameCore::Map::Feature {

class Volcano : public GameCore::Map::Feature::IVolcano {
    friend ::Serialization::OStream & ::Serialization::operator<<(::Serialization::OStream &, const GameCore::Map::Feature::Volcano &);
    friend ::Serialization::IStream & ::Serialization::operator>>(::Serialization::IStream &, GameCore::Map::Feature::Volcano &);
public:
    GameCore::NamedVolcanoTypes m_eVolcano;
    int m_iPlotIndex;
    uint m_uiDiscoveringCivHash;
    int m_iTurnActive;
    ::String::Basic m_szCustomName;
    GameCore::Map::Feature::EruptionList m_aEruptions;
private:
    GameCore::Map::Feature::PlotIndexVector m_affectedPlots;
    eastl::vector<FixedPointT<8>, eastl::allocator> m_eruptionPeriodsBySeverity;
    eastl::vector<FixedPointT<8>, eastl::allocator> m_eruptionChanceBySeverity;
public:
    // XP2 declaration 0x2dd9a40
    virtual bool IsNaturalWonder() const;
    // XP2 declaration 0x2dd9a50
    virtual bool IsActive() const;
    // XP2 declaration 0x2dd2670
    virtual bool IsErupting(GameCore::RandomEventSeverityTypes * pSeverityOut, int * piRemainingTurns) const;
    // XP2 declaration 0x2dd2150
    virtual int GetEruptions(GameCore::RandomEventSeverityTypes eSeverity) const;
    // XP2 declaration 0x2dd1e90
    void StoreVolcanoData();
    // XP2 declaration 0x2a13670
    const GameCore::Map::Feature::PlotIndexVector & GetAffectedPlots() const;
    // XP2 declaration 0x2dd9610
    const eastl::vector<FixedPointT<8>, eastl::allocator> & GetEruptionPeriods() const;
    // XP2 declaration 0x2dd21a0
    void SetErupting(const GameCore::Map::Feature::Eruption & kEruption);
    // XP2 declaration 0x2dd2410
    void DoTurn(int iCurrentTurn);
    // XP2 declaration 0x2dd9940
    AutoVariableString toString() const;
};

} // namespace GameCore::Map::Feature
