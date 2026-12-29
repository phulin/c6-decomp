#pragma once

#include "Reconstruction/inc/Libraries.hpp"

class AutoVariableString;

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::Unit {

struct InitiationYieldPopulation {
    GameCore::YieldTypes m_eYieldType;
    int m_iPopulationAmount;
    AutoVariableString toString() const;
};

} // namespace GameCore::Unit

namespace GameCore::Unit { struct InitiationYieldPopulation; }

namespace GameCore::Unit {

using InitiationYieldPopulationList = eastl::vector<GameCore::Unit::InitiationYieldPopulation, eastl::allocator>;

} // namespace GameCore::Unit

class AutoVariableString;
namespace GameCore::Unit { class Instance; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.h"

namespace GameCore::Unit { class Religion; }
namespace Serialization {
Serialization::OStream & operator<<(Serialization::OStream &, const GameCore::Unit::Religion &);
Serialization::IStream & operator>>(Serialization::IStream &, GameCore::Unit::Religion &);
}

namespace GameCore::Unit {

class Religion {
    friend ::Serialization::OStream & ::Serialization::operator<<(::Serialization::OStream &, const GameCore::Unit::Religion &);
    friend ::Serialization::IStream & ::Serialization::operator>>(::Serialization::IStream &, GameCore::Unit::Religion &);
    GameCore::ParentPtr<GameCore::Unit::Instance> m_pUnit;
    int m_iReligiousStrength;
    GameCore::ReligionTypes m_eReligionType;
    int m_iSpreadCharges;
    int m_iReligiousHealCharges;
    int m_iNWDeferredCharges;
    GameCore::YieldTypes m_eInitiationYield;
    int m_iInitiationAmount;
    int m_iEvictPercent;
    int m_iForeignSpreadModifier;
    bool m_bConvertsBarbarians;
    bool m_bNoForeignSpread;
    bool m_bRelicUponDeath;
    bool m_bLandVictorySpread;
    int m_iLandVictorySpread;
    int m_iPlunderImprovementFaithYield;
    int m_iPlunderDistrictFaithYield;
    GameCore::RelicSource m_eRelicSource;
    GameCore::Unit::InitiationYieldPopulationList m_aInitiationYieldPopulation;
public:
    // XP2 declaration 0x2c43e30
    Religion();
    // XP2 declaration 0x2c43e60
    ~Religion();
    // XP2 declaration 0x2c43e80
    void Initialize(GameCore::Unit::Instance * pUnit);
    // XP2 declaration 0x2c43ec0
    void Reset();
    // XP2 declaration 0x213ce90
    int GetReligiousStrength() const;
    // XP2 declaration 0x2ce6290
    void ChangeReligiousStrength(int iChange);
    // XP2 declaration 0x213ce80
    GameCore::ReligionTypes GetReligionType() const;
    // XP2 declaration 0x2c43fa0
    void SetReligionType(GameCore::ReligionTypes eNewValue);
    // XP2 declaration 0x213ccc0
    int GetSpreadCharges() const;
    // XP2 declaration 0x2c44090
    void ChangeSpreadCharges(int iChange);
    // XP2 declaration 0x213cfd0
    int GetReligiousHealCharges() const;
    // XP2 declaration 0x2c44100
    void ChangeReligiousHealCharges(int iChange);
    // XP2 declaration 0x2bf0eb0
    int GetNWDeferredCharges() const;
    // XP2 declaration 0x2422ce0
    void ChangeNWDeferredCharges(int iChange);
    // XP2 declaration 0x2ce6350
    GameCore::YieldTypes GetInitiationYield() const;
    // XP2 declaration 0x2422bb0
    void SetInitiationYield(GameCore::YieldTypes eYield);
    // XP2 declaration 0x2ce63d0
    int GetInitiationAmount() const;
    // XP2 declaration 0x2422bc0
    void SetInitiationAmount(int iNewValue);
    // XP2 declaration 0x2c44170
    void ChangeInitiationYieldPopulation(GameCore::YieldTypes eYield, int iPopulationAmount);
    // XP2 declaration 0x2c44230
    int GetInitiationYieldPopulation(GameCore::YieldTypes eYield) const;
    // XP2 declaration 0x213ccf0
    int GetEvictPercent() const;
    // XP2 declaration 0x2ce63e0
    void SetEvictPercent(int iNewValue);
    // XP2 declaration 0x2422840
    void ChangeEvictPercent(int iDelta);
    // XP2 declaration 0x2ce63f0
    int GetForeignSpreadModifier() const;
    // XP2 declaration 0x2ce6400
    void SetForeignSpreadModifier(int iNewValue);
    // XP2 declaration 0x2422920
    void ChangeForeignSpreadModifier(int iDelta);
    // XP2 declaration 0x2ce6460
    bool IsConvertsBarbarians() const;
    // XP2 declaration 0x2422700
    void SetConvertsBarbarians(bool bNewValue);
    // XP2 declaration 0x20e0910
    bool IsNoForeignSpread() const;
    // XP2 declaration 0x2422d20
    void SetNoForeignSpread(bool bNewValue);
    // XP2 declaration 0x28e0430
    GameCore::RelicSource IsRelicUponDeath() const;
    // XP2 declaration 0x2423080
    void SetRelicUponDeath(GameCore::RelicSource eSource);
    // XP2 declaration 0x28e1200
    bool IsLandVictorySpread() const;
    // XP2 declaration 0x2422be0
    void AddLandVictorySpread();
    // XP2 declaration 0x2422bf0
    void RemoveLandVictorySpread();
    // XP2 declaration 0x28e0b20
    int GetDistrictFaithOnPlunder() const;
    void SetDistrictFaithOnPlunder(int);
    // XP2 declaration 0x2428fc0
    void ChangeDistrictFaithOnPlunder(int bNewValue);
    // XP2 declaration 0x28e0b30
    int GetImprovementFaithOnPlunder() const;
    void SetImprovementFaithOnPlunder(int);
    // XP2 declaration 0x2428fe0
    void ChangeImprovementFaithOnPlunder(int bNewValue);
    // XP2 declaration 0x2c43fb0
    AutoVariableString toString() const;
};

} // namespace GameCore::Unit
