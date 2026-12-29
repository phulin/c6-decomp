#pragma once

#include "Reconstruction/inc/Libraries.hpp"

class AutoVariableString;

#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_FixedPoint.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::City {

struct PlayerIdentityPresence {
    GameCore::PlayerTypes ePlayer;
    GameCore::FixedPoint xIdentityTotal;
    bool bRejectedCity;
    // XP2 declaration 0x28793f0
    AutoVariableString toString() const;
};

} // namespace GameCore::City

namespace GameCore::City { struct PlayerIdentityPresence; }

namespace GameCore::City {

using PlayerIdentityPresenceList = eastl::vector<GameCore::City::PlayerIdentityPresence, eastl::allocator>;

} // namespace GameCore::City

#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"

namespace GameCore::City {

struct CityIdentityPressure {
    GameCore::Player::CityID kCityID;
    GameCore::FixedPoint xIdentityPressureFromOwnership;
    GameCore::FixedPoint xIdentityPressureFromPopulation;
    GameCore::FixedPoint xIdentityPressureFromAges;
    GameCore::FixedPoint xIdentityPressureFromModifiers;
    // XP2 declaration 0x27130a0
    GameCore::FixedPoint GetIdentityPressureTotal() const;
};

} // namespace GameCore::City

namespace GameCore::City { struct CityIdentityPressure; }

namespace GameCore::City {

using CityIdentityPressureList = eastl::vector<GameCore::City::CityIdentityPressure, eastl::allocator>;

struct GovernorIdentityPressure {
    GameCore::Player::CityID kCityID;
    GameCore::PlayerTypes eGovernorOwner;
    GameCore::FixedPoint xIdentityPressureFromGovernor;
};

} // namespace GameCore::City

namespace GameCore::City { struct GovernorIdentityPressure; }

namespace GameCore::City {

using GovernorIdentityPressureList = eastl::vector<GameCore::City::GovernorIdentityPressure, eastl::allocator>;

struct GreatWorkIdentityPressure {
    GameCore::Player::CityID kCityID;
    GameCore::PlayerTypes eGreatWorkOwner;
    GameCore::FixedPoint xIdentityPressureFromGreatWork;
};

} // namespace GameCore::City

namespace GameCore::City { struct GreatWorkIdentityPressure; }

namespace GameCore::City {

using GreatWorkIdentityPressureList = eastl::vector<GameCore::City::GreatWorkIdentityPressure, eastl::allocator>;

struct PlayerTotalIdentityPressure {
    GameCore::PlayerTypes ePlayer;
    GameCore::FixedPoint xIdentityPressure;
};

} // namespace GameCore::City

namespace GameCore::City { struct PlayerTotalIdentityPressure; }

namespace GameCore::City {

using PlayerTotalIdentityPressureList = eastl::vector<GameCore::City::PlayerTotalIdentityPressure, eastl::allocator>;

struct WonderIdentityPressure {
    GameCore::Player::CityID kCityID;
    GameCore::PlayerTypes eWonderOwner;
    GameCore::FixedPoint xIdentityPressureFromWonder;
};

} // namespace GameCore::City

namespace GameCore::City { struct WonderIdentityPressure; }

namespace GameCore::City {

using WonderIdentityPressureList = eastl::vector<GameCore::City::WonderIdentityPressure, eastl::allocator>;

} // namespace GameCore::City

class AutoVariableString;
namespace GameCore::Cache::City { class CulturalIdentity; }
namespace GameCore::City { class Instance; }
namespace GameCore::City { class Manager; }
namespace GameCore::Map::Plot { class Instance; }
namespace GameCore { struct PlotCoord; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.h"

#include "CivTech/Libs/String/Common/String_Basic.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameCore::City { class CulturalIdentity; }
namespace Serialization {
Serialization::OStream & operator<<(Serialization::OStream &, const GameCore::City::CulturalIdentity &);
Serialization::IStream & operator>>(Serialization::IStream &, GameCore::City::CulturalIdentity &);
}

namespace GameCore::City {

class CulturalIdentity {
    friend ::Serialization::OStream & ::Serialization::operator<<(::Serialization::OStream &, const GameCore::City::CulturalIdentity &);
    friend ::Serialization::IStream & ::Serialization::operator>>(::Serialization::IStream &, GameCore::City::CulturalIdentity &);
    friend class GameCore::Cache::City::CulturalIdentity;
    friend class Manager;
public:
    static const uint CULTURAL_IDENTITY_LOGGING = 2813426599;
private:
    FAutoArchiveClassContainer<GameCore::City::CulturalIdentity> m_syncArchive;
    GameCore::City::Instance * m_pCity;
    FAutoVariable<FixedPointT<8>, GameCore::City::CulturalIdentity> m_xLoyalty;
    FAutoVariable<FixedPointT<8>, GameCore::City::CulturalIdentity> m_xLastLoyaltyChange;
    FAutoVariable<eastl::vector<GameCore::City::PlayerIdentityPresence, eastl::allocator>, GameCore::City::CulturalIdentity> m_aIdentitiesPresent;
    FAutoVariable<FixedPointT<8>, GameCore::City::CulturalIdentity> m_xIdentityPressureFromAges;
    FAutoVariable<FixedPointT<8>, GameCore::City::CulturalIdentity> m_xIdentityPressureFromGovernorOnDomestic;
    FAutoVariable<FixedPointT<8>, GameCore::City::CulturalIdentity> m_xIdentityPressureFromGovernorOnForeign;
    FAutoVariable<FixedPointT<8>, GameCore::City::CulturalIdentity> m_xIdentityPressureFromModifiers;
    FAutoVariable<int, GameCore::City::CulturalIdentity> m_iTurnLastNotifiedLosingCulturalIdentity;
    FAutoVariable<GameCore::PlayerTypes, GameCore::City::CulturalIdentity> m_eTransferTo;
    FAutoVariable<GameCore::PlayerTypes, GameCore::City::CulturalIdentity> m_eMartialLawTarget;
    FAutoVariable<int, GameCore::City::CulturalIdentity> m_iAlwaysLoyalFlagCount;
    FAutoVariable<FixedPointT<8>, GameCore::City::CulturalIdentity> m_xIdentityPerTurnFromModifiers;
    FAutoVariable<GameCore::LoyaltyLevels, GameCore::City::CulturalIdentity> m_eLoyaltyLevel;
    FAutoVariable<FixedPointT<8>, GameCore::City::CulturalIdentity> m_xExtraIdentityPerTurnPerCitizen;
    GameCore::IdentityConversionOutcome m_eConversionOutcome;
    int m_iTurnsToConversion;
public:
    // XP2 declaration 0x2872620
    CulturalIdentity();
    // XP2 declaration 0x2872de0
    ~CulturalIdentity();
    // XP2 declaration 0x2872bb0
    void Initialize(GameCore::City::Instance * pCity);
    // XP2 declaration 0x2872ea0
    void Uninitialize();
    GameCore::City::Instance & EditCity();
    // XP2 declaration 0x2713020
    const GameCore::City::Instance & GetCity() const;
    // XP2 declaration 0x2872f00
    void DoCityCreated();
    // XP2 declaration 0x28730f0
    void DoCityTransferred(const GameCore::City::PlayerIdentityPresenceList & kIdentitiesBeforeTransfer, GameCore::PlayerTypes eOwnerBeforeTransfer, GameCore::CityTransferTypes eTransferType, GameCore::FixedPoint xLoyaltyBeforeTransfer);
    // XP2 declaration 0x28737b0
    void DoCityUnitChanged();
    // XP2 declaration 0x28737c0
    void DoCityKept();
    // XP2 declaration 0x28737d0
    void DoGovernorChanged();
    // XP2 declaration 0x28737e0
    void DoTurnActivate();
    // XP2 declaration 0x2002a90
    GameCore::FixedPoint GetLoyalty() const;
    // XP2 declaration 0x28747e0
    void ChangeLoyalty(GameCore::FixedPoint xLoyaltyChange);
    // XP2 declaration 0x2874ab0
    GameCore::LoyaltyLevels GetLoyaltyLevel() const;
    // XP2 declaration 0x1fe5bf0
    GameCore::FixedPoint GetLastLoyaltyChnage() const;
    // XP2 declaration 0x2874960
    GameCore::FixedPoint CalculateLoyaltyPerTurn() const;
    // XP2 declaration 0x2873e20
    static GameCore::FixedPoint GetLoyaltyPerTurnFromIdentityPressureRatio(GameCore::PlayerTypes eCityPlayer, GameCore::PlotCoord kCityLocation, GameCore::PlayerTypes eCityLiberator, GameCore::City::CityIdentityPressureList * pkSourcesList, bool assumeCityConquered, bool absoluteAmount);
    // XP2 declaration 0x28752f0
    GameCore::FixedPoint CalculateIdentityPerTurn(GameCore::PlayerTypes eIdentityPlayer) const;
    // XP2 declaration 0x28757c0
    static GameCore::FixedPoint GetIdentityPerTurnFromOwnership(GameCore::PlayerTypes eCityPlayer, GameCore::PlotCoord kCityLocation);
    // XP2 declaration 0x28761b0
    GameCore::FixedPoint GetIdentityPerTurnPerCitizen() const;
    // XP2 declaration 0x2878fd0
    GameCore::FixedPoint GetExtraIdentityPerTurnPerCitizen() const;
    // XP2 declaration 0x2876320
    void ChangeExtraIdentityPerTurnPerCitizen(GameCore::FixedPoint xDelta);
    // XP2 declaration 0x2875860
    GameCore::FixedPoint GetIdentityPerTurnFromMartialLaw() const;
    // XP2 declaration 0x2875980
    GameCore::FixedPoint GetIdentityPerTurnFromOccupation() const;
    // XP2 declaration 0x2875ae0
    GameCore::FixedPoint GetIdentityPerTurnFromStarvation() const;
    // XP2 declaration 0x2875b90
    GameCore::FixedPoint GetIdentityPerTurnFromTradeRoutes() const;
    // XP2 declaration 0x2875c80
    GameCore::FixedPoint GetIdentityPerTurnFromGovernor() const;
    // XP2 declaration 0x2875ce0
    GameCore::FixedPoint GetIdentityPerTurnFromHappiness() const;
    // XP2 declaration 0x2875d60
    GameCore::FixedPoint GetIdentityPerTurnFromReligion() const;
    // XP2 declaration 0x2875e20
    GameCore::FixedPoint GetIdentityPerTurnFromInfluenceTokens() const;
    // XP2 declaration 0x2713270
    GameCore::FixedPoint GetIdentityPerTurnFromModifiers() const;
    // XP2 declaration 0x28763c0
    void ChangeIdentityPerTurnFromModifiers(GameCore::FixedPoint xDelta);
    // XP2 declaration 0x2875f30
    GameCore::FixedPoint GetIdentityPerTurnFromOriginalOwnership() const;
    // XP2 declaration 0x2875f80
    GameCore::FixedPoint GetIdentityPerTurnFromOwnershipBeforeOccupation() const;
    // XP2 declaration 0x2875eb0
    static GameCore::FixedPoint GetIdentityPerTurnFromFreeCities(GameCore::PlayerTypes eCityPlayer, GameCore::PlotCoord kCityLocation);
    // XP2 declaration 0x2875ef0
    static GameCore::FixedPoint GetIdentityPerTurnFromCityStates(GameCore::PlayerTypes eCityPlayer, GameCore::PlotCoord kCityLocation);
    // XP2 declaration 0x2875fd0
    static GameCore::FixedPoint GetIdentityPerTurnFromCapitalRadius(GameCore::PlayerTypes eCityPlayer, GameCore::PlotCoord kCityLocation, GameCore::PlayerTypes eIdentityPlayer);
    // XP2 declaration 0x28743d0
    static GameCore::FixedPoint GetIdentityPerTurnFromNearbyGovernors(GameCore::PlayerTypes eCityPlayer, GameCore::PlotCoord kCityLocation, GameCore::PlayerTypes eIdentityPlayer, GameCore::PlayerTypes eCityLiberator, GameCore::City::GovernorIdentityPressureList * pkSourcesList);
    // XP2 declaration 0x2874510
    static GameCore::FixedPoint GetIdentityPerTurnFromNearbyGreatWorks(GameCore::PlayerTypes eCityPlayer, GameCore::PlotCoord kCityLocation, GameCore::PlayerTypes eIdentityPlayer, GameCore::PlayerTypes eCityLiberator, GameCore::City::GreatWorkIdentityPressureList * pkSourcesList);
    // XP2 declaration 0x2874640
    static GameCore::FixedPoint GetIdentityPerTurnFromNearbyWonders(GameCore::PlayerTypes eCityPlayer, GameCore::PlotCoord kCityLocation, GameCore::PlayerTypes eIdentityPlayer, GameCore::PlayerTypes eCityLiberator, GameCore::City::WonderIdentityPressureList * pkSourcesList);
    // XP2 declaration 0x2876c90
    static GameCore::FixedPoint CalculateLoyaltyPerTurnAtPlot(GameCore::PlayerTypes eCityPlayer, GameCore::PlotCoord kCityLocation, bool assumeCaptured);
    // XP2 declaration 0x2876ed0
    static GameCore::FixedPoint CalculateIdentityPerTurnAtLocation(GameCore::PlayerTypes eCityPlayer, GameCore::PlayerTypes eIdentityPlayer, GameCore::PlotCoord kCityLocation);
    // XP2 declaration 0x28770a0
    static bool CanIgnoreIdentityPressureFromPlayer(GameCore::PlayerTypes eCityPlayer, GameCore::PlayerTypes eIdentityPlayer);
    // XP2 declaration 0x28771b0
    GameCore::FixedPoint GetIdentityPressureFromOwnership(GameCore::PlayerTypes eToPlayer) const;
    // XP2 declaration 0x28772b0
    GameCore::FixedPoint GetIdentityPressureFromPopulation(GameCore::PlayerTypes eToPlayer, GameCore::PlotCoord kToLocation) const;
    // XP2 declaration 0x2877580
    GameCore::FixedPoint GetIdentityPressureFromAges(GameCore::PlayerTypes eToPlayer) const;
    // XP2 declaration 0x28775e0
    void ChangeIdentityPressureFromAges(GameCore::FixedPoint xChange);
    // XP2 declaration 0x2877620
    GameCore::FixedPoint GetIdentityPressureFromModifiers(GameCore::PlayerTypes eToPlayer) const;
    // XP2 declaration 0x2877650
    void ChangeIdentityPressureFromModifiers(GameCore::FixedPoint xChange);
    // XP2 declaration 0x2877690
    GameCore::FixedPoint GetAccumulatedIdentity(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x2874280
    void ChangeAccumulatedIdentity(GameCore::PlayerTypes ePlayer, GameCore::FixedPoint xIdentityChange);
    // XP2 declaration 0x28734c0
    void ResetAccumulatedIdentity();
    // XP2 declaration 0x28777d0
    GameCore::FixedPoint GetAccumulatedIdentityPercent(GameCore::PlayerTypes ePlayer) const;
    bool HasAccumulatedIdentityMajority(GameCore::PlayerTypes) const;
    // XP2 declaration 0x2878da0
    bool IsMartialLaw() const;
    // XP2 declaration 0x2713290
    GameCore::PlayerTypes GetMartialLawTarget() const;
    // XP2 declaration 0x2874b60
    GameCore::PlayerTypes GetPotentialTransferPlayer() const;
    // XP2 declaration 0x29077b0
    GameCore::PlayerTypes GetTransferPlayer() const;
    // XP2 declaration 0x20a12f0
    const GameCore::IdentityConversionOutcome GetConversionOutcome() const;
    // XP2 declaration 0x27132a0
    const int GetTurnsToConversion() const;
    // XP2 declaration 0x2877900
    int SpawnRebelPartisans(int iRebellionLevel, const GameCore::Map::Plot::Instance * pkPlot);
    // XP2 declaration 0x2877ce0
    bool HasBeenRejectedByPlayer(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x2877d90
    void DoRejectedByPlayer(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x2874770
    bool IsAlwaysFullyLoyal() const;
    // XP2 declaration 0x2876e40
    static bool IsAlwaysFullyLoyalAtLocation(GameCore::PlayerTypes eCityPlayer, GameCore::PlotCoord kCityLocation, GameCore::PlayerTypes eCityOriginalOwner);
    // XP2 declaration 0x2877ea0
    void ChangeCountAlwaysLoyalFlags(int iDelta);
    // XP2 declaration 0x2873560
    void HandleLogging(::String::Basic sEventType);
    // XP2 declaration 0x2877ee0
    ::String::Basic GetLogIdentity(uint iIndex);
    // XP2 declaration 0x2877f70
    AutoVariableString toString() const;
private:
    // XP2 declaration 0x28734e0
    void BeginMartialLaw(GameCore::PlayerTypes eResistingPlayer);
    // XP2 declaration 0x2873540
    void EndMartialLaw();
    // XP2 declaration 0x2872f10
    void RecalculateConversionTrends();
};

} // namespace GameCore::City

#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
namespace GameCore::City {
inline AutoVariableString PlayerIdentityPresence::toString() const {
    AutoVariableString text;
    text.reserve(0x80);
    text.sprintf("ePlayer=%i, xIdentityTotal=%d, bRejectedCity=%d",
        ePlayer, xIdentityTotal.AsFloat(), bRejectedCity);
    return text;
}
}

namespace GameCore::City {
inline GameCore::FixedPoint CityIdentityPressure::GetIdentityPressureTotal() const {
    return xIdentityPressureFromOwnership + xIdentityPressureFromPopulation +
           xIdentityPressureFromAges + xIdentityPressureFromModifiers;
}
}

namespace GameCore::City {

inline const GameCore::City::Instance & CulturalIdentity::GetCity() const {
    return *m_pCity;
}

inline GameCore::FixedPoint CulturalIdentity::GetLoyalty() const {
    return m_xLoyalty.get();
}

inline GameCore::FixedPoint CulturalIdentity::GetLastLoyaltyChnage() const {
    return m_xLastLoyaltyChange.get();
}

inline GameCore::FixedPoint CulturalIdentity::GetExtraIdentityPerTurnPerCitizen() const {
    return m_xExtraIdentityPerTurnPerCitizen.get();
}

inline GameCore::FixedPoint CulturalIdentity::GetIdentityPerTurnFromModifiers() const {
    return m_xIdentityPerTurnFromModifiers.get();
}

inline GameCore::PlayerTypes CulturalIdentity::GetMartialLawTarget() const {
    return m_eMartialLawTarget.get();
}

inline GameCore::PlayerTypes CulturalIdentity::GetTransferPlayer() const {
    return m_eTransferTo.get();
}

inline const GameCore::IdentityConversionOutcome CulturalIdentity::GetConversionOutcome() const {
    return m_eConversionOutcome;
}

inline const int CulturalIdentity::GetTurnsToConversion() const {
    return m_iTurnsToConversion;
}

inline bool CulturalIdentity::IsMartialLaw() const {
    return GetMartialLawTarget() != PlayerTypes::NO_PLAYER;
}

} // namespace GameCore::City
