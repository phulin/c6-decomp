#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Diplomacy {

enum DiplomacyDirection { INCOMING = 0, OUTGOING = 1, ANY_DIRECTION = 2, };

} // namespace GameCore::Diplomacy

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameCore::Diplomacy::MoodTypes {

enum class Type : uint { UNDEFINED = static_cast<uint>(-1), ANY = 229329601, HAPPY = static_cast<uint>(-1236877690), NEUTRAL = 1688134677, UNHAPPY = static_cast<uint>(-1447609367), ENRAGED = static_cast<uint>(-1444735172), DEFEATED = static_cast<uint>(-594997270), };

} // namespace GameCore::Diplomacy::MoodTypes

namespace GameCore::Diplomacy::Statement::Parameters {

enum class ParameterTypes : uint { StatementType = static_cast<uint>(-1158731330), StatementSubType = 304523663, Initiator = 940935371, FromPlayer = static_cast<uint>(-1671869697), ToPlayer = 406339414, SessionID = 2133911650, FromPlayerMood = static_cast<uint>(-1282938559), ToPlayerMood = 1206716586, ResponseType = static_cast<uint>(-1682300991), AiReason = static_cast<uint>(-334313654), AiModifier = static_cast<uint>(-1440307158), IsFirstStatementOfType = 654530884, SessionStatementIndex = static_cast<uint>(-1631193880), };

} // namespace GameCore::Diplomacy::Statement::Parameters

namespace GameCore::Diplomacy::Statement::Parameters {

enum class FirstMeetingParameterTypes : uint { FirstMeetingHospitalityCity = static_cast<uint>(-1610240504), };

} // namespace GameCore::Diplomacy::Statement::Parameters

namespace GameCore::Diplomacy::Statement::Parameters {

enum class MakeDealParameterTypes : uint { DealParameters = 653299807, DealAction = 1009080843, RespondingToDealAction = static_cast<uint>(-31576483), };

} // namespace GameCore::Diplomacy::Statement::Parameters

namespace GameCore::Diplomacy::Statement::Parameters {

enum class ProposeActionParameterTypes : uint { ProposedAction = static_cast<uint>(-2003735773), CounterAction = 1430300688, };

} // namespace GameCore::Diplomacy::Statement::Parameters

namespace GameCore::Diplomacy::Statement::Types {

enum class Type : uint { RESPONSE = 129460296, MAKE_DEAL = static_cast<uint>(-2065048438), FIRST_MEET_NEAR_INITIATOR = 1092515808, FIRST_MEET_NO_MANS = static_cast<uint>(-694546974), FIRST_MEET_NO_MANS_INFO_EXCHANGE = static_cast<uint>(-692650463), FIRST_MEET_NEAR_RECIPIENT = 1812035902, FIRST_MEET_VISIT_RECIPIENT = 1713530910, GREETING = 2133837592, DENOUNCE = static_cast<uint>(-1778523048), DECLARE_SURPRISE_WAR = static_cast<uint>(-356693587), DECLARE_FORMAL_WAR = static_cast<uint>(-1850036883), DECLARE_HOLY_WAR = static_cast<uint>(-942916006), DECLARE_LIBERATION_WAR = 454711589, DECLARE_RECONQUEST_WAR = static_cast<uint>(-1851811353), DECLARE_PROTECTORATE_WAR = 391246239, DECLARE_COLONIAL_WAR = static_cast<uint>(-1996955296), DECLARE_TERRITORIAL_WAR = static_cast<uint>(-373179782), DECLARE_GOLDEN_AGE_WAR = 867501510, DECLARE_EMERGENCY_WAR = static_cast<uint>(-499188023), DECLARE_WAR_OF_RETRIBUTION = 94666232, DECLARE_IDEOLOGICAL_WAR = 117570729, DECLARE_JOINT_FORMAL_WAR = 1116876355, DECLARE_JOINT_HOLY_WAR = 1677864898, DECLARE_JOINT_LIBERATION_WAR = static_cast<uint>(-100464331), DECLARE_JOINT_RECONQUEST_WAR = 1887881719, DECLARE_JOINT_PROTECTORATE_WAR = 922243875, DECLARE_JOINT_COLONIAL_WAR = static_cast<uint>(-145823234), DECLARE_JOINT_TERRITORIAL_WAR = static_cast<uint>(-191384754), DECLARE_JOINT_GOLDEN_AGE_WAR = static_cast<uint>(-760457770), DECLARE_JOINT_WAR_OF_RETRIBUTION = 1963753249, DECLARE_JOINT_IDEOLOGICAL_WAR = 441972125, DEFEAT = 128803452, MAKE_PEACE = 430381936, WARNING_DONT_SETTLE_NEAR_ME = static_cast<uint>(-1111294549), WARNING_TOO_MANY_TROOPS_NEAR_ME = static_cast<uint>(-45646777), WARNING_STOP_SPYING_ON_ME = 542715267, WARNING_STOP_DIGGING_UP_ARTIFACTS = static_cast<uint>(-1683407678), WARNING_STOP_CONVERTING_MY_CITIES = 2115881116, DIPLOMATIC_DELEGATION = static_cast<uint>(-883488896), RESIDENT_EMBASSY = 985077324, OPEN_BORDERS = 724027061, DECLARE_FRIEND = static_cast<uint>(-1061902145), MAKE_ALLIANCE = 1314288837, DIPLOMATIC_KUDO = 1004427747, DIPLOMATIC_WARNING = 932889739, DIPLOMATIC_HIDDEN_AGENDA_KUDO = 1612079318, DIPLOMATIC_HIDDEN_AGENDA_WARNING = static_cast<uint>(-1912527725), MAKE_DEMAND = 323789118, RENEW_ALLIANCE = 256275071, NO_DIPLOMACY_TYPE = static_cast<uint>(-1), };

} // namespace GameCore::Diplomacy::Statement::Types

namespace GameCore::Diplomacy::Statement::SubTypes {

enum class Type : uint { NONE = static_cast<uint>(-1225125244), POSITIVE = 1932720086, NEGATIVE = 373588173, AI_ACCEPT_DEAL = static_cast<uint>(-1735766092), AI_REFUSE_DEAL = 1842225918, HUMAN_ACCEPT_DEAL = static_cast<uint>(-1039206401), HUMAN_REFUSE_DEAL = 927636149, };

} // namespace GameCore::Diplomacy::Statement::SubTypes

namespace GameCore::Diplomacy::Statement::Groups {

enum class Group : uint { NONE = static_cast<uint>(-1225125244), WAR = 88756292, PEACE = 29237512, WARNING = static_cast<uint>(-2131452637), KUDO = static_cast<uint>(-1968192124), DEAL = 714396509, };

} // namespace GameCore::Diplomacy::Statement::Groups

namespace GameCore::Diplomacy::Statement::ResponseTypes {

enum class Type : uint { NONE = 0, INITIAL = 2124225610, ACKNOWLEDGE = static_cast<uint>(-889253693), POSITIVE = 1932720086, NEGATIVE = 373588173, REJECTED_PERMANENT = static_cast<uint>(-1884027395), RESPONSE_IGNORE = 895251213, };

} // namespace GameCore::Diplomacy::Statement::ResponseTypes

namespace GameCore::Diplomacy::Statement::InitiatorTypes {

enum class Type : uint { HUMAN = static_cast<uint>(-1379276614), AI = 1480878704, NO_INITIATOR_TYPE = static_cast<uint>(-1), };

} // namespace GameCore::Diplomacy::Statement::InitiatorTypes

namespace GameCore::Diplomacy::Session::MemberTypes {

enum class Type : int { INVALID = -1, AI_VS_AI = 0, AI_VS_HUMAN = 1, HUMAN_VS_HUMAN = 2, };

} // namespace GameCore::Diplomacy::Session::MemberTypes

namespace GameCore::Diplomacy::Session::CommandTypes {

enum class Type : uint { NO_COMMAND = 1036535446, CLOSE = 464174219, RESTORE = 1198337562, };

} // namespace GameCore::Diplomacy::Session::CommandTypes

namespace GameCore::Diplomacy::Action::Types {

enum class Type : uint { MAKE_DEAL = static_cast<uint>(-2065048438), MAKE_PROMISE = 2052853792, DENOUNCE = static_cast<uint>(-1778523048), SET_WAR_STATE = 1140857447, SET_DELEGATION = static_cast<uint>(-1064487821), SET_EMBASSY = static_cast<uint>(-407189263), SET_OPEN_BORDERS = static_cast<uint>(-1258728403), DECLARE_FRIEND = static_cast<uint>(-1061902145), ALLY = static_cast<uint>(-890731962), STATEMENT_RESULT = 1858814240, RENEW_ALLIANCE = 256275071, NO_DIPLOMACY_ACTION_TYPE = static_cast<uint>(-1), };

} // namespace GameCore::Diplomacy::Action::Types

namespace GameCore::Diplomacy::Action::Parameters {

enum class ParameterTypes : uint { ActionType = static_cast<uint>(-320896126), ActionSubType = 1298584034, FromPlayer = static_cast<uint>(-1671869697), ToPlayer = 406339414, OptionFlags = 109888622, AiReason = static_cast<uint>(-334313654), AiModifier = static_cast<uint>(-1440307158), State = static_cast<uint>(-1649606144), };

} // namespace GameCore::Diplomacy::Action::Parameters

namespace GameCore::Diplomacy::Action::Parameters {

enum class SetFriendParameterTypes : uint { StopAsking = static_cast<uint>(-12244082), };

} // namespace GameCore::Diplomacy::Action::Parameters

namespace GameCore::Diplomacy::Action::Parameters {

enum class SetWarParameterTypes : uint { WarState = 174406448, IsJointWar = 887977068, };

} // namespace GameCore::Diplomacy::Action::Parameters

namespace GameCore::Diplomacy::Action::Parameters {

enum class SetPromiseParameterTypes : uint { PromiseType = 430740706, PromiseTurnedDown = 1683229429, PromiseMadeTurn = static_cast<uint>(-295624709), };

} // namespace GameCore::Diplomacy::Action::Parameters

namespace GameCore::Diplomacy::Action::Parameters {

enum class StatementResultParameterTypes : uint { StatementParameters = static_cast<uint>(-1717463058), };

} // namespace GameCore::Diplomacy::Action::Parameters

namespace GameCore::Diplomacy::Action::Results {

enum class ResultTypes : uint { Consequences = static_cast<uint>(-1640190305), Benefits = static_cast<uint>(-1865165737), FailureReasons = static_cast<uint>(-1123828264), };

} // namespace GameCore::Diplomacy::Action::Results

namespace GameCore::Diplomacy::Action::Options {

enum class Option : uint { NONE = 0, NO_UI = 1, TO_IS_SENDER = 2, };

} // namespace GameCore::Diplomacy::Action::Options

namespace GameCore::Diplomacy::AI::AiReasonTypes {

enum class Type : uint { OPPORTUNITY = 0, MODIFIER = 1, WAR_ANY = 2, MODIFIER_KUDO = 3, MODIFIER_WARNING = 4, NO_REASON = static_cast<uint>(-1), };

} // namespace GameCore::Diplomacy::AI::AiReasonTypes

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::Diplomacy::AI {

struct AiStateInformation {
    GameCore::Diplomacy::AI::AiReasonTypes::Type iStatementReasonHash;
    uint iModifierHash;
    GameCore::PlayerTypes eModifierTarget;
    // XP2 declaration 0x208ea80
    AiStateInformation();
};

} // namespace GameCore::Diplomacy::AI
