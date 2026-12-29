#pragma once

#include "Reconstruction/inc/Libraries.hpp"

class AutoVariableString;

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::City {

struct TourismModifier {
    GameCore::ImprovementTypes m_eImprovement;
    GameCore::GreatWorkObjectTypes m_eGreatWorkObject;
    bool m_bAffectsWonder;
    bool m_bAffectsReligiousTourism;
    int m_iScalingFactor;
    int m_iTourismModifierID;
    AutoVariableString toString() const;
};

} // namespace GameCore::City

namespace GameCore::City { struct TourismModifier; }

namespace GameCore::City {

using TourismModifierList = eastl::vector<GameCore::City::TourismModifier, eastl::allocator>;

} // namespace GameCore::City

class AutoVariableString;

namespace GameCore::City {

struct GreatWorkYieldModifier {
    GameCore::GreatWorkObjectTypes m_eGreatWorkObject;
    GameCore::YieldTypes m_eYield;
    int m_iYieldChange;
    int m_iScalingFactor;
    AutoVariableString toString() const;
};

} // namespace GameCore::City

namespace GameCore::City { struct GreatWorkYieldModifier; }

namespace GameCore::City {

using GreatWorkYieldModifierList = eastl::vector<GameCore::City::GreatWorkYieldModifier, eastl::allocator>;

} // namespace GameCore::City

class AutoVariableString;
namespace GameCore::City { class Instance; }
namespace GameCore::Map::Plot { class Instance; }
namespace GameCore::Player { class Instance; }
namespace GameCore { struct PlotCoord; }
namespace GameCore::Unit { class Instance; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_FixedPoint.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.h"

#include "CivTech/Libs/Types/Types_Vector.h"

namespace GameCore::City { class Culture; }
namespace Serialization {
Serialization::OStream & operator<<(Serialization::OStream &, const GameCore::City::Culture &);
Serialization::IStream & operator>>(Serialization::IStream &, GameCore::City::Culture &);
}

namespace GameCore::City {

class Culture {
    friend ::Serialization::OStream & ::Serialization::operator<<(::Serialization::OStream &, const GameCore::City::Culture &);
    friend ::Serialization::IStream & ::Serialization::operator>>(::Serialization::IStream &, GameCore::City::Culture &);
    GameCore::ParentPtr<GameCore::City::Instance> m_pCity;
    GameCore::FixedPoint m_xCulture;
    int m_iPlotsAcquired;
    int m_iPlotsAcquiredFromCulture;
    int m_iBorderExpansionModifier;
    int m_iExpendedGreatPersonTiles;
    int m_iNextBuyablePlot;
    int m_iTourismPerFeature;
    int m_iLoyaltyFromGreatWorksCitizenModifier;
    bool m_bNoCultureBorderExpansion;
    GameCore::City::TourismModifierList m_aTourismModifiers;
    GameCore::EraTypes m_eMinEraEnhancedTourism;
    int m_iEnhancedTourismModifier;
    int m_iImprovementTourismModifier;
    int m_iNationalParkTourismModifier;
    int m_iTourismFromGreenEnergyModifier;
    GameCore::City::GreatWorkYieldModifierList m_aGreatWorkYieldModifiers;
public:
    // XP2 declaration 0x287fd90
    Culture();
    // XP2 declaration 0x287fe50
    ~Culture();
    // XP2 declaration 0x287fe70
    void Initialize(GameCore::City::Instance * pCity);
    // XP2 declaration 0x2882fa0
    GameCore::City::Instance & EditCity();
    // XP2 declaration 0x2882cf0
    const GameCore::City::Instance & GetCity() const;
    // XP2 declaration 0x287fea0
    const GameCore::Player::Instance & GetPlayer() const;
    // XP2 declaration 0x287fee0
    GameCore::Player::Instance & EditPlayer();
    // XP2 declaration 0x287ff20
    void DoFoundCity();
    // XP2 declaration 0x287fff0
    int GetNumStartingPlots() const;
    // XP2 declaration 0x2880290
    void DoBorderExpansion();
    // XP2 declaration 0x2880950
    int GetTurnsLeft() const;
    // XP2 declaration 0x27155b0
    int GetNextPlot() const;
    // XP2 declaration 0x2880490
    GameCore::FixedPoint GetCultureYield() const;
    // XP2 declaration 0x28809c0
    int GetTourism() const;
    // XP2 declaration 0x28809e0
    int GetReligiousTourism() const;
    // XP2 declaration 0x2880ac0
    int GetNonreligiousTourism() const;
    // XP2 declaration 0x2880c30
    int GetTourismFromImprovements() const;
    // XP2 declaration 0x28810d0
    void RecordTourism();
    // XP2 declaration 0x2881610
    void ChangeTourism(GameCore::ImprovementTypes eImprovement, GameCore::GreatWorkObjectTypes eObjectType, bool bAffectsWonders, bool bAffectsReligiousTourism, int iScalingFactor, int iModifierID);
    // XP2 declaration 0x2881730
    int GetImprovementTourismModifier(GameCore::ImprovementTypes eImprovement) const;
    // XP2 declaration 0x2881780
    int GetGreatWorkTourismModifier(GameCore::GreatWorkObjectTypes eObject) const;
    // XP2 declaration 0x28817d0
    int GetWonderTourismModifier() const;
    // XP2 declaration 0x2880bd0
    int GetReligiousTourismModifier() const;
    // XP2 declaration 0x2a81450
    GameCore::EraTypes GetMinEraEnhancedTourism() const;
    // XP2 declaration 0x2a81460
    int GetEnhancedTourismModifier() const;
    // XP2 declaration 0x24204f0
    void SetMinEraEnhancedTourismModifier(GameCore::EraTypes eMinEra, int iModifier);
    // XP2 declaration 0x28831f0
    int GetImprovementTourismModifier() const;
    // XP2 declaration 0x242b370
    void ChangeImprovementTourismModifier(int iDelta);
    // XP2 declaration 0x2882d70
    int GetNationalParkTourismModifier() const;
    // XP2 declaration 0x242b390
    void ChangeNationalParkTourismModifier(int iDelta);
    // XP2 declaration 0x2883200
    int GetTourismPerFeature() const;
    // XP2 declaration 0x242b4f0
    void ChangeTourismPerFeature(int iDelta);
    // XP2 declaration 0x2881830
    void ChangeGreatWorkYieldModifier(GameCore::GreatWorkObjectTypes eObjectType, GameCore::YieldTypes eYield, int iYieldChange, int iScalingFactor);
    // XP2 declaration 0x2881940
    int GetGreatWorkYieldModifier(GameCore::GreatWorkObjectTypes eObject, GameCore::YieldTypes eYield) const;
    // XP2 declaration 0x28819c0
    int GetGreatWorkYieldChange(GameCore::GreatWorkObjectTypes eObject, GameCore::YieldTypes eYield) const;
    // XP2 declaration 0x28800d0
    void AcquirePlots(int iNumPlots, bool bAdjacentRingFirst);
    // XP2 declaration 0x2881a50
    bool CanSwapPlotFromCity(GameCore::PlotCoord kLocation) const;
    // XP2 declaration 0x2881d60
    void SwapPlotFromCity(GameCore::PlotCoord kLocation);
    // XP2 declaration 0x2881db0
    void AnnexPlot(int plotID);
    // XP2 declaration 0x28805e0
    void AnnexPlot(GameCore::PlotCoord kLocation);
    // XP2 declaration 0x2715590
    GameCore::FixedPoint GetCurrentCityCulture() const;
    void SetBorderExpansionModifier(int);
    // XP2 declaration 0x241faf0
    void ChangeBorderExpansionModifier(int iDelta);
    // XP2 declaration 0x2882d50
    int GetBorderExpansionModifier();
    // XP2 declaration 0x242d6c0
    void SetNoCultureBorderExpansion(bool bValue);
    // XP2 declaration 0x2882d30
    bool GetNoCultureBorderExpansion() const;
    // XP2 declaration 0x2883150
    int GetExpendedGreatPersonTiles() const;
    // XP2 declaration 0x241f8c0
    void ChangeExpendedGreatPersonTiles(int iDelta);
    // XP2 declaration 0x28801d0
    void OnPlayerGaveInfluenceToken(GameCore::PlayerTypes eFromPlayer, int iTokensReceived);
    // XP2 declaration 0x28823a0
    void OnGreatPersonExpended(GameCore::Unit::Instance * pkUnit, GameCore::GreatPersonIndividualTypes eGPType);
    // XP2 declaration 0x28824a0
    static int GetTourismFromImprovementOnPlot(GameCore::TourismSourceTypes eTourism, const GameCore::Map::Plot::Instance * pPlot, int tourismBoost);
    // XP2 declaration 0x28825a0
    int GetTourismFromFeatureOnPlot(const GameCore::Map::Plot::Instance * pPlot) const;
    // XP2 declaration 0x28804c0
    int GetCultureCostNextPlot() const;
    // XP2 declaration 0x2879190
    int GetLoyaltyFromGreatWorksCitizen() const;
    // XP2 declaration 0x242bf30
    void ChangeLoyaltyFromGreatWorksCitizen(int iValue);
    // XP2 declaration 0x2881060
    int GetTourismFromGreenEnergy() const;
    // XP2 declaration 0x28830b0
    int GetTourismFromGreenEnergyModifier() const;
    // XP2 declaration 0x242b350
    void ChangeTourismFromGreenEnergyModifier(int iValue);
    // XP2 declaration 0x2882430
    AutoVariableString toString() const;
private:
    // XP2 declaration 0x2880530
    const GameCore::Map::Plot::Instance * GetNextBuyablePlot() const;
    // XP2 declaration 0x2881e20
    void GetBuyablePlotList(::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> > & aiPlotList) const;
    // XP2 declaration 0x2880e50
    int GetTourismFromFeatures() const;
    // XP2 declaration 0x2880f80
    int GetTourismFromDistricts() const;
    // XP2 declaration 0x2881120
    void RecordTourismFromDistricts();
    // XP2 declaration 0x28812b0
    void RecordTourismFromImprovements();
    // XP2 declaration 0x28814d0
    void RecordTourismFromFeatures();
};

// Linux XP2 RVA 0x2a81450
inline GameCore::EraTypes Culture::GetMinEraEnhancedTourism() const {
    return m_eMinEraEnhancedTourism;
}

// Linux XP2 RVA 0x28830b0
inline int Culture::GetTourismFromGreenEnergyModifier() const {
    return m_iTourismFromGreenEnergyModifier;
}

// Linux XP2 RVA 0x2883200
inline int Culture::GetTourismPerFeature() const { return m_iTourismPerFeature; }

} // namespace GameCore::City

inline void GameCore::City::Culture::SetNoCultureBorderExpansion(bool bValue) {
    this->m_bNoCultureBorderExpansion = bValue;
}

inline int GameCore::City::Culture::GetNextPlot() const {
    return m_iNextBuyablePlot;
}

namespace GameCore::City {

inline int Culture::GetEnhancedTourismModifier() const {
    return m_iEnhancedTourismModifier;
}

inline void Culture::SetMinEraEnhancedTourismModifier(GameCore::EraTypes eMinEra, int iModifier) {
    m_eMinEraEnhancedTourism = eMinEra;
    m_iEnhancedTourismModifier = iModifier;
}

inline void Culture::ChangeImprovementTourismModifier(int iDelta) {
    m_iImprovementTourismModifier += iDelta;
}

inline void Culture::ChangeNationalParkTourismModifier(int iDelta) {
    m_iNationalParkTourismModifier += iDelta;
}

inline void Culture::ChangeTourismPerFeature(int iDelta) {
    m_iTourismPerFeature += iDelta;
}

inline GameCore::FixedPoint Culture::GetCurrentCityCulture() const {
    return m_xCulture;
}

inline void Culture::ChangeBorderExpansionModifier(int iDelta) {
    m_iBorderExpansionModifier += iDelta;
}

inline int Culture::GetLoyaltyFromGreatWorksCitizen() const {
    return m_iLoyaltyFromGreatWorksCitizenModifier;
}

inline void Culture::ChangeLoyaltyFromGreatWorksCitizen(int iValue) {
    m_iLoyaltyFromGreatWorksCitizenModifier += iValue;
}

inline void Culture::ChangeTourismFromGreenEnergyModifier(int iValue) {
    m_iTourismFromGreenEnergyModifier += iValue;
}

inline void GameCore::City::Culture::ChangeExpendedGreatPersonTiles(int value) { this->m_iExpendedGreatPersonTiles += value; }

inline GameCore::City::Instance & Culture::EditCity() {
    return *m_pCity;
}

inline const GameCore::City::Instance & Culture::GetCity() const {
    return *m_pCity;
}

inline bool GameCore::City::Culture::GetNoCultureBorderExpansion() const {
    return m_bNoCultureBorderExpansion;
}

inline int Culture::GetBorderExpansionModifier() {
    return m_iBorderExpansionModifier;
}

inline int GameCore::City::Culture::GetImprovementTourismModifier() const { return m_iImprovementTourismModifier; }

} // namespace GameCore::City

// Linux XP2 RVA 0x2882d70
inline __declspec(noinline)
int GameCore::City::Culture::GetNationalParkTourismModifier() const {
    // XP2 emits repeated getter calls from its callers.
    ;
    return m_iNationalParkTourismModifier;
}

// Linux XP2 RVA 0x2883150
inline __declspec(noinline)
int GameCore::City::Culture::GetExpendedGreatPersonTiles() const {
    // XP2 emits repeated getter calls from its callers.
    ;
    return m_iExpendedGreatPersonTiles;
}
