#pragma once

#include "Reconstruction/inc/Libraries.hpp"

class AutoVariableString;

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::Unit {

struct EspionageBonus {
    GameCore::UnitOperationTypes m_eOperationType;
    bool m_bOffensive;
    int m_iAmount;
    AutoVariableString toString() const;
};

} // namespace GameCore::Unit

namespace GameCore::Unit { struct EspionageBonus; }

namespace GameCore::Unit {

using EspionageBonusList = eastl::vector<GameCore::Unit::EspionageBonus, eastl::allocator>;

} // namespace GameCore::Unit

class AutoVariableString;

namespace GameCore::Unit {

struct EspionageTimeReduction {
    GameCore::UnitOperationTypes m_eOperationType;
    int m_iReductionPercent;
    AutoVariableString toString() const;
};

} // namespace GameCore::Unit

namespace GameCore::Unit { struct EspionageTimeReduction; }

namespace GameCore::Unit {

using EspionageTimeReductionList = eastl::vector<GameCore::Unit::EspionageTimeReduction, eastl::allocator>;

} // namespace GameCore::Unit

class AutoVariableString;
namespace GameCore::Unit { class Instance; }
namespace Localization { class String; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.h"

namespace GameCore::Unit { class Espionage; }
namespace Serialization {
Serialization::OStream & operator<<(Serialization::OStream &, const GameCore::Unit::Espionage &);
Serialization::IStream & operator>>(Serialization::IStream &, GameCore::Unit::Espionage &);
}

namespace GameCore::Unit {

class Espionage {
    friend ::Serialization::OStream & ::Serialization::operator<<(::Serialization::OStream &, const GameCore::Unit::Espionage &);
    friend ::Serialization::IStream & ::Serialization::operator>>(::Serialization::IStream &, GameCore::Unit::Espionage &);
    GameCore::ParentPtr<GameCore::Unit::Instance> m_pUnit;
    GameCore::Unit::EspionageBonusList m_aEspionageBonuses;
    GameCore::Unit::EspionageTimeReductionList m_aEspionageTimeReductions;
    GameCore::UnitOperationTypes m_eOperation;
    int m_iOperationEndTurn;
    GameCore::PlotCoord m_kOperationEndDestination;
    int m_iEstablishInCityTimeReduction;
    int m_iEscapeBoost;
    int m_iBoostAllSpies;
    int m_iNerfAllEnemySpies;
    int m_iVisibilityReductionAllCities;
    int m_iCounterSpyAdjacentLevelBoost;
    GameCore::DistrictTypes m_eEscapeRoute;
    GameCore::TechTypes m_eStolenBoost;
    int m_iSiphonedGold;
    GameCore::GreatWorkListIndex m_iStolenGreatWorkIndex;
    bool m_bCounterSpyEntireCity;
    bool m_bEscaping;
public:
    // XP2 declaration 0x2c15f80
    Espionage();
    // XP2 declaration 0x2c15fe0
    ~Espionage();
    // XP2 declaration 0x2c16000
    void Initialize(GameCore::Unit::Instance * pUnit);
    // XP2 declaration 0x2c16040
    void Reset();
    // XP2 declaration 0x206dfe0
    GameCore::UnitOperationTypes GetOperation() const;
    // XP2 declaration 0x2c160b0
    void SetOperation(GameCore::UnitOperationTypes eOperation);
    // XP2 declaration 0x27048f0
    int GetOperationEndTurn() const;
    // XP2 declaration 0x2bea320
    void SetOperationEndTurn(int iNewValue);
    void ChangeOperationEndTurn(int);
    // XP2 declaration 0x27048d0
    GameCore::PlotCoord GetOperationEndDestination() const;
    // XP2 declaration 0x2bea330
    void SetOperationEndDestination(GameCore::PlotCoord kNewValue);
    // XP2 declaration 0x2c160c0
    void AddEspionageBonus(GameCore::UnitOperationTypes eOperation, bool bOffensive, int iAmount);
    // XP2 declaration 0x2c16140
    void RemoveEspionageBonus(GameCore::UnitOperationTypes eOperation, bool bOffensive, int iAmount);
    // XP2 declaration 0x2c16240
    int GetEspionageBonus(GameCore::UnitOperationTypes eOperation, bool bOffensive) const;
    // XP2 declaration 0x2c162c0
    void AddEspionageTimeReduction(GameCore::UnitOperationTypes eOperation, int iReductionPercent);
    // XP2 declaration 0x2c16340
    void RemoveEspionageTimeReduction(GameCore::UnitOperationTypes eOperation, int iReductionPercent);
    // XP2 declaration 0x2c16420
    int GetEspionageTimeReduction(GameCore::UnitOperationTypes eOperation) const;
    // XP2 declaration 0x2c16680
    AutoVariableString toString() const;
    // XP2 declaration 0x2bea440
    int GetEstablishInCityTimeReduction() const;
    // XP2 declaration 0x24223c0
    void ChangeEstablishInCityTimeReduction(int iDelta);
    // XP2 declaration 0x2bea410
    int GetEscapeBoost() const;
    // XP2 declaration 0x2421040
    void ChangeEscapeBoost(int iDelta);
    // XP2 declaration 0x2af4a30
    int GetBoostAllSpies() const;
    // XP2 declaration 0x242b1f0
    void ChangeBoostAllSpies(int iDelta);
    // XP2 declaration 0x2af4a40
    int GetNerfAllEnemySpies() const;
    // XP2 declaration 0x242b200
    void ChangeNerfAllEnemySpies(int iDelta);
    int GetVisibilityReductionAllCities() const;
    void ChangeVisibilityReductionAllCities(int);
    // XP2 declaration 0x2bea160
    bool IsCounterspyEntireCity() const;
    // XP2 declaration 0x242cca0
    void SetCounterSpyEntireCity(bool bNewValue);
    // XP2 declaration 0x2bea390
    int GetCounterSpyAdjacentLevelBoost() const;
    // XP2 declaration 0x242cc80
    void ChangeCounterSpyAdjacentLevelBoost(int iDelta);
    // XP2 declaration 0x2bea2b0
    GameCore::DistrictTypes GetEscapeRoute() const;
    // XP2 declaration 0x2b59760
    void SetEscapeRoute(GameCore::DistrictTypes eDistrict);
    // XP2 declaration 0x2704940
    bool IsEscapingSpy() const;
    // XP2 declaration 0x2bea2a0
    void SetIsEscaping(bool bNewValue);
    // XP2 declaration 0x2bea2d0
    int GetStolenBoost() const;
    // XP2 declaration 0x2bea300
    void SetStolenBoost(GameCore::TechTypes eTech);
    // XP2 declaration 0x2bea2c0
    int GetSiphonedGold() const;
    // XP2 declaration 0x2bea2f0
    void ChangeSiphonedGold(int iDelta);
    // XP2 declaration 0x2bea2e0
    GameCore::GreatWorkListIndex GetStolenGreatWork() const;
    // XP2 declaration 0x2bea310
    void SetStolenGreatWork(GameCore::GreatWorkListIndex iIndex);
    // XP2 declaration 0x2c16490
    Localization::String GetLootName() const;
    // XP2 declaration 0x2c16600
    Localization::String GetPursuingSpyName() const;
};

inline void Espionage::ChangeEscapeBoost(int iDelta) {
    m_iEscapeBoost += iDelta;
}
}
namespace GameCore::Unit {
inline void Espionage::ChangeEstablishInCityTimeReduction(int iDelta) {
    m_iEstablishInCityTimeReduction += iDelta;
}
}
namespace GameCore::Unit {
inline void Espionage::ChangeBoostAllSpies(int iDelta) {
    m_iBoostAllSpies += iDelta;
}
}
namespace GameCore::Unit {
inline void Espionage::ChangeNerfAllEnemySpies(int iDelta) {
    m_iNerfAllEnemySpies += iDelta;
}
}
namespace GameCore::Unit {
inline void Espionage::ChangeCounterSpyAdjacentLevelBoost(int iDelta) {
    m_iCounterSpyAdjacentLevelBoost += iDelta;
}
}
namespace GameCore::Unit {
inline void Espionage::SetCounterSpyEntireCity(bool bNewValue) {
    m_bCounterSpyEntireCity = bNewValue;
}
}
namespace GameCore::Unit {
inline PlotCoord Espionage::GetOperationEndDestination() const {
    return m_kOperationEndDestination;
}
}
namespace GameCore::Unit {
inline int Espionage::GetBoostAllSpies() const {
    return m_iBoostAllSpies;
}
}
namespace GameCore::Unit {
inline int Espionage::GetNerfAllEnemySpies() const {
    return m_iNerfAllEnemySpies;
}
}
namespace GameCore::Unit {
inline void Espionage::SetEscapeRoute(DistrictTypes eDistrict) {
    m_eEscapeRoute = eDistrict;
}
}
namespace GameCore::Unit {
inline bool Espionage::IsCounterspyEntireCity() const {
    return m_bCounterSpyEntireCity;
}
}
namespace GameCore::Unit {
inline DistrictTypes Espionage::GetEscapeRoute() const {
    return m_eEscapeRoute;
}
}
namespace GameCore::Unit {
inline int Espionage::GetSiphonedGold() const {
    return m_iSiphonedGold;
}
}
namespace GameCore::Unit {
inline int Espionage::GetStolenBoost() const {
    return static_cast<int>(m_eStolenBoost);
}
}
namespace GameCore::Unit {
inline GreatWorkListIndex Espionage::GetStolenGreatWork() const {
    return m_iStolenGreatWorkIndex;
}
}
namespace GameCore::Unit {
inline void Espionage::ChangeSiphonedGold(int iDelta) {
    m_iSiphonedGold += iDelta;
}
}
namespace GameCore::Unit {
inline void Espionage::SetStolenBoost(TechTypes eTech) {
    m_eStolenBoost = eTech;
}
}
namespace GameCore::Unit {
inline void Espionage::SetStolenGreatWork(GreatWorkListIndex iIndex) {
    m_iStolenGreatWorkIndex = iIndex;
}
}
namespace GameCore::Unit {
inline void Espionage::SetOperationEndDestination(PlotCoord kNewValue) {
    m_kOperationEndDestination = kNewValue;
}
}
namespace GameCore::Unit {
inline int Espionage::GetCounterSpyAdjacentLevelBoost() const {
    return m_iCounterSpyAdjacentLevelBoost;
}
}
namespace GameCore::Unit {
inline int Espionage::GetEscapeBoost() const {
    return m_iEscapeBoost;
}
}
namespace GameCore::Unit {
inline int Espionage::GetEstablishInCityTimeReduction() const {
    return m_iEstablishInCityTimeReduction;
}
}

namespace GameCore::Unit {

// Linux XP2 RVA 0x206dfe0
inline UnitOperationTypes Espionage::GetOperation() const {
    return m_eOperation;
}

// Linux XP2 RVA 0x27048f0
inline int Espionage::GetOperationEndTurn() const {
    return m_iOperationEndTurn;
}

// Linux XP2 RVA 0x2bea320
inline void Espionage::SetOperationEndTurn(int iNewValue) {
    m_iOperationEndTurn = iNewValue;
}

// Linux XP2 RVA 0x2704940
inline bool Espionage::IsEscapingSpy() const {
    return m_bEscaping;
}

// Linux XP2 RVA 0x2bea2a0
inline void Espionage::SetIsEscaping(bool bNewValue) {
    m_bEscaping = bNewValue;
}

} // namespace GameCore::Unit
