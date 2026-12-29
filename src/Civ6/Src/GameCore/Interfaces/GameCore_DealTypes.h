#pragma once

#include "Reconstruction/inc/Libraries.hpp"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameCore::Diplomacy::Deal {

enum class ValidationResult : uint { INVALID = 0, VALID = 1, MISSING_DEPENDENCY = 2, };

} // namespace GameCore::Diplomacy::Deal

namespace GameCore::Diplomacy::Deal {

enum class ProposalAction : uint { NONE = 0, ACCEPTED = 1, REJECTED = 2, ADJUSTED = 3, PROPOSED = 4, DEMANDED = 5, EQUALIZE = 6, INSPECT = 7, CLOSED = 8, PENDING = 9, EQUALIZE_FAILED = 10, GIFTED = 11, REJECTED_PERMANENT = 12, };

} // namespace GameCore::Diplomacy::Deal

namespace GameCore::Diplomacy::Deal {

enum class Direction : uint { OUTGOING = 0, INCOMING = 1, };

} // namespace GameCore::Diplomacy::Deal

namespace GameCore::Diplomacy::Deal::Parameters {

enum class ParameterTypes : uint { DealID = 427507196, Player1 = static_cast<uint>(-1898011271), Player2 = 400028867, IsEnacted = static_cast<uint>(-507969355), IsDemand = static_cast<uint>(-2056458752), IsGift = static_cast<uint>(-49121592), DealDataBlob = static_cast<uint>(-1757356775), };

} // namespace GameCore::Diplomacy::Deal::Parameters

namespace GameCore::Diplomacy::Deal::Results {

enum ResultsTypes { RESULT_PLOTS = 1933683541, RESULT_CITIES = 734809777, RESULT_UNITS = 354783260, RESULT_IMPROVEMENTS = -2060214815, RESULT_MODIFIERS = 628984671, RESULT_FAILURE_REASONS = -2028665063, };

} // namespace GameCore::Diplomacy::Deal::Results

namespace GameCore::Diplomacy::Deal::Item {

enum class Types : uint { NONE = 0, ALL = static_cast<uint>(-990196750), FAVOR = static_cast<uint>(-1992090236), GOLD = 99290615, RESOURCES = static_cast<uint>(-1069574269), CITIES = static_cast<uint>(-746262857), UNITS = 1059848129, AGREEMENTS = static_cast<uint>(-1950382900), TECHNOLOGY = 1493145601, CAPTIVE = static_cast<uint>(-1666338544), GREATWORK = 2069453869, };

} // namespace GameCore::Diplomacy::Deal::Item

namespace GameCore::Diplomacy::Deal::Item::SubTypes {

enum class Type : uint { NONE = 0, };

} // namespace GameCore::Diplomacy::Deal::Item::SubTypes

namespace GameCore::Diplomacy::Deal::Item::CitySubTypes {

enum class Type : uint { NONE = 0, CEDE_OCCUPIED = 1, OFFER = 2, };

} // namespace GameCore::Diplomacy::Deal::Item::CitySubTypes

namespace GameCore::Diplomacy::Deal::Item::Parameters {

enum class ParameterTypes : uint { Value = 592021711, WarType = static_cast<uint>(-906772509), };

} // namespace GameCore::Diplomacy::Deal::Item::Parameters

namespace GameCore::Diplomacy::Deal::Item {

enum class ActionTypes : uint { NO_DIPLOACTION = static_cast<uint>(-1), RESIDENT_EMBASSY = static_cast<uint>(-667497220), OPEN_BORDERS = static_cast<uint>(-242352742), ALLIANCE = 1764885355, DEFENSIVE_PACT = 1477418340, JOINT_WAR = 594401930, THIRD_PARTY_WAR = static_cast<uint>(-1258934878), RESEARCH_AGREEMENT = 1618981909, MAKE_PEACE = 547027585, DEMAND_TRIBUTE = 64039944, REQUEST_ASSISTANCE = static_cast<uint>(-1356730233), DENOUNCE = static_cast<uint>(-1447437121), DIPLOMATIC_DELEGATION = 516339376, DECLARE_FRIENDSHIP = static_cast<uint>(-426420889), GRANT_INFLUENCE_TOKEN = static_cast<uint>(-196941372), GIFT_UNIT = 1785201657, MILITARY_REQUEST = 1698628257, DECLARE_WAR_MINOR_CIV = static_cast<uint>(-2100994025), DECLARE_SURPRISE_WAR = 458071439, DECLARE_FORMAL_WAR = 326752926, DECLARE_HOLY_WAR = 625861866, DECLARE_LIBERATION_WAR = 1024915512, DECLARE_RECONQUEST_WAR = static_cast<uint>(-1215088390), DECLARE_PROTECTORATE_WAR = 1240213745, DECLARE_COLONIAL_WAR = 2030581058, DECLARE_TERRITORIAL_WAR = static_cast<uint>(-1964910078), DECLARE_GOLDEN_AGE_WAR = 364487899, DECLARE_WAR_OF_RETRIBUTION = 30740252, DECLARE_IDEOLOGICAL_WAR = 1679924433, PROPOSE_TRADE = 15407192, KEEP_PROMISE_DONT_SPY = static_cast<uint>(-1664805884), KEEP_PROMISE_DONT_CONVERT = static_cast<uint>(-530861341), KEEP_PROMISE_DONT_DIG_ARTIFACTS = static_cast<uint>(-2048463054), KEEP_PROMISE_DONT_SETTLE_TOO_NEAR = 2055951400, ALLIANCE_RESEARCH = 430927667, ALLIANCE_MILITARY = 204129001, ALLIANCE_ECONOMIC = static_cast<uint>(-1789054026), ALLIANCE_CULTURAL = static_cast<uint>(-1958696345), ALLIANCE_RELIGIOUS = 1439781421, ALLIANCE_TEAMUP = static_cast<uint>(-1221139338), };

} // namespace GameCore::Diplomacy::Deal::Item

namespace GameCore::Diplomacy::Deal::Item {

using AgreementTypes = GameCore::Diplomacy::Deal::Item::ActionTypes;

} // namespace GameCore::Diplomacy::Deal::Item

namespace GameCore::Diplomacy::Deal::Item {

// XP2 declaration 0x2c6da40
bool IsActionTypeAlliance(GameCore::Diplomacy::Deal::Item::ActionTypes action);

} // namespace GameCore::Diplomacy::Deal::Item

namespace GameCore::Diplomacy::Deal::Item {

inline bool IsActionTypeAlliance(ActionTypes action) {
    switch (action) {
    case ActionTypes::ALLIANCE:
    case ActionTypes::ALLIANCE_CULTURAL:
    case ActionTypes::ALLIANCE_ECONOMIC:
    case ActionTypes::ALLIANCE_MILITARY:
    case ActionTypes::ALLIANCE_RESEARCH:
    case ActionTypes::ALLIANCE_RELIGIOUS:
        return true;
    default:
        return false;
    }
}

} // namespace GameCore::Diplomacy::Deal::Item
