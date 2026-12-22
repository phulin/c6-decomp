#include "GameCore/Player/Operations/Manager.hpp"
#include "AutoVariableString.hpp"
#include "FixedPointT.inl"
#include "GameCore/Player/Operations/BribeClan.hpp"
#include "GameCore/Player/Operations/ExecuteScript.hpp"
#include "GameCore/Player/Operations/HandlerEntry.hpp"
#include "GameCore/Player/Operations/HandlerRegistry.hpp"
#include "GameCore/Player/Operations/HashToStringMap.hpp"
#include "GameCore/Player/Operations/HireClan.hpp"
#include "GameCore/Player/Operations/InciteClan.hpp"
#include "GameCore/Player/Operations/RansomClan.hpp"
#include "GameCore/Player/Operations/StartObserverMode.hpp"
#include "GameCore/Player/Operations/BaseHandler.hpp"
#include "GameCore/Player/Operations/Request.hpp"
#include "Data/TypedVariant.hpp"
#include "Data/TypedVariant.inl"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Congress/Manager.hpp"
#include "GameCore/Congress/Discussion.hpp"
#include "GameCore/Congress/Policy.hpp"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/Resolution.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Game/Culture.hpp"
#include "GameCore/Game/Economic/Manager.hpp"
#include "GameCore/Game/Eras.hpp"
#include "GameCore/Game/GlobalParameters.hpp"
#include "GameCore/Game/GreatPeople.hpp"
#include "GameCore/Game/Religion.hpp"
#include "GameCore/Game/Functions.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Phase/Processor.hpp"
#include "GameCore/Player/Cities.hpp"
#include "GameCore/Player/CityID.hpp"
#include "GameCore/Player/Culture.hpp"
#include "GameCore/Player/Congress.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/Espionage.hpp"
#include "GameCore/Player/Governors.hpp"
#include "GameCore/Player/Influence.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Player/Processor.hpp"
#include "GameCore/Player/Religion.hpp"
#include "GameCore/Player/Techs.hpp"
#include "GameCore/Player/Treasury.hpp"
#include "GameCore/Player/UnitID.hpp"
#include "GameCore/Player/Units.hpp"
#include "GameCore/City/Buildings.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Unit/Archaeology.hpp"
#include "GameCore/Unit/Espionage.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Rules/Espionage/Instance.hpp"
#include "GameCore/Rules/Espionage/Functions.hpp"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Reporting/Event/Type.hpp"
#include "GameCore/Message/Signal.inl"
#include "GameCore/Types/Functions.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "GameCore/Utilities/Queue.hpp"
#include "GameCore/Utilities/Queue.inl"
#include "String/BasicU8.hpp"
#include "String/BasicT.inl"

namespace GameCore::Player::Operations {

static HashToStringMap ms_mHashToName;
HandlerRegistry ms_kHandlerRegistry;

// Linux XP2 RVA 0x2b56860
void Manager::RegisterName(const char * szName) {
    if (szName) {
        const uint hash = Utilities::MakeHash(szName);
        auto it = ms_mHashToName.find(hash);
        if (it != ms_mHashToName.end()) return;
        ms_mHashToName[hash] = szName;
    }
}

// Linux XP2 RVA 0x2b568f0
const char * Manager::GetKeyName(uint hID) {
    HashToStringMap::const_iterator it = ms_mHashToName.find(hID);
    const auto end = ms_mHashToName.end();
    if (it != end) {
        return (*it).second.c_str();
    }
    return nullptr;
}

// Linux XP2 RVA 0x2b56970
const char * Manager::GetSafeKeyName(uint uiKey) {
    const char * name = GetKeyName(uiKey);
    return name ? name : "Unknown";
}

// Linux XP2 RVA 0x2b59510
void Manager::RegisterHandler(Types::TypeHash eType, CreateHandlerFunc kFunc) {
    auto it = ms_kHandlerRegistry.find(eType);
    if (it != ms_kHandlerRegistry.end()) {
        (*it).second.m_kCreator = kFunc;
        return;
    }
    HandlerEntry entry;
    entry.m_uiID = eType;
    entry.m_kCreator = kFunc;
    ms_kHandlerRegistry[eType] = entry;
}

// Linux XP2 RVA 0x2b56c40
void Manager::RegisterHandler(const char * pszName, CreateHandlerFunc kFunc) {
    if (!pszName || !*pszName) return;
    RegisterName(pszName);
    const Types::TypeHash type = static_cast<Types::TypeHash>(Utilities::MakeHash(pszName));
    auto it = ms_kHandlerRegistry.find(type);
    if (it != ms_kHandlerRegistry.end()) {
        (*it).second.m_kCreator = kFunc;
        return;
    }
    HandlerEntry entry;
    entry.m_uiID = type;
    entry.m_szID = pszName;
    entry.m_kCreator = kFunc;
    ms_kHandlerRegistry[type] = entry;
}

// Linux XP2 RVA 0x2b56990
void Manager::Initialize() {
    RegisterName("RESEARCH");
    RegisterName("DECLARE_WAR");
    RegisterName("MAKE_PEACE");
    RegisterName("PROGRESS_CIVIC");
    RegisterName("FOUND_PANTHEON");
    RegisterName("FOUND_RELIGION");
    RegisterName("ADD_BELIEF");
    RegisterName("GIVE_INFLUENCE_TOKEN");
    RegisterName("RECRUIT_GREAT_PERSON");
    RegisterName("REJECT_GREAT_PERSON");
    RegisterName("PATRONIZE_GREAT_PERSON");
    RegisterName("UNLOCK_POLICIES");
    RegisterName("LEVY_MILITARY");
    RegisterName("RETURN_LEVIED_MILITARY");
    RegisterName("SET_ESCAPE_ROUTE");
    RegisterName("CHOOSE_ARTIFACT_PLAYER");
    RegisterName("MOVE_GREAT_WORK");
    RegisterName("APPOINT_GOVERNOR");
    RegisterName("ASSIGN_GOVERNOR");
    RegisterName("PROMOTE_GOVERNOR");
    RegisterName("COMMEMORATE");
    RegisterName("COMPLIMENT_PRIDE_MOMENT");
    RegisterName("REJECT_EMERGENCY");
    RegisterName("ACCEPT_EMERGENCY");
    RegisterName("NAME_CORPORATION");
    RegisterHandler("EXECUTE_SCRIPT", ExecuteScript::Create);
    RegisterHandler("START_OBSERVER_MODE", StartObserverMode::Create);
    RegisterHandler("HIRE_CLAN", HireClan::Create);
    RegisterHandler("BRIBE_CLAN", BribeClan::Create);
    RegisterHandler("RANSOM_CLAN", RansomClan::Create);
    RegisterHandler("INCITE_CLAN", InciteClan::Create);
}

// Linux XP2 RVA 0x2b57830
static bool GetInsertMode(const Data::TypedVariantVectorMap & kParameters, Request * pkRequest) {
    const Data::TypedVariant * pkMode = kParameters.FindVariant(0xac2fdc09u);
    if (!pkMode) return true;
    const int mode = *pkMode;
    if (mode == static_cast<int>(0x97fea5c6u)) {
        pkRequest->m_eInsertMode = Request::EXCLUSIVE;
        return true;
    }
    if (mode == static_cast<int>(0x39d9fbb1u)) {
        pkRequest->m_eInsertMode = Request::PREPEND;
        return true;
    }
    if (mode == 0x1609071a) {
        pkRequest->m_eInsertMode = Request::APPEND;
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x2b56e20
bool Manager::MakeRequest(PlayerTypes ePlayer, Types::TypeHash eType,
                          const ParameterMap & kParameters, Request * pkRequest) {
    BaseHandler * pkHandler = CreateHandler(eType);
    bool bResult = false;
    if (pkHandler) {
        bResult = pkHandler->MakeRequest(ePlayer, kParameters, pkRequest);
        delete pkHandler;
        return bResult;
    }

    bool parseMode = true;
    switch (eType) {
    case Types::RESEARCH: {
        pkRequest->m_eType = eType;
        const Data::TypedVariant * value = kParameters.FindVariant(0x14b7f8a8u);
        if (!value) return false;
        if (value->IsArray()) {
            const GameCore::TechTypes * values = value->GetAs<GameCore::TechTypes>();
            if (!values) return false;
            uint count = value->GetElementCount();
            while (count != 0) {
                if (GameCore::Types::GetIndex(*values) == static_cast<GameCore::TechTypes>(-1)) return false;
                --count;
                ++values;
            }
        } else if (GameCore::Types::GetIndex(static_cast<GameCore::TechTypes>(static_cast<uint>(*value))) ==
                   static_cast<GameCore::TechTypes>(-1)) {
            return false;
        }
        break;
    }
    case Types::PROGRESS_CIVIC: {
        pkRequest->m_eType = eType;
        const Data::TypedVariant * value = kParameters.FindVariant(0xa60f82f4u);
        if (!value) return false;
        if (value->IsArray()) {
            const GameCore::CivicTypes * values = value->GetAs<GameCore::CivicTypes>();
            if (!values) return false;
            uint count = value->GetElementCount();
            while (count != 0) {
                if (GameCore::Types::GetIndex(*values) == static_cast<GameCore::CivicTypes>(-1)) return false;
                --count;
                ++values;
            }
        } else if (GameCore::Types::GetIndex(static_cast<GameCore::CivicTypes>(static_cast<uint>(*value))) ==
                   static_cast<GameCore::CivicTypes>(-1)) {
            return false;
        }
        break;
    }
    case Types::FOUND_RELIGION: {
        pkRequest->m_eType = eType;
        const Data::TypedVariant * value = kParameters.FindVariant(0x22a25b8bu);
        if (!value || GameCore::Types::GetIndex(static_cast<GameCore::ReligionTypes>(static_cast<uint>(*value))) ==
                      static_cast<GameCore::ReligionTypes>(-1)) return false;
        if (!kParameters.FindVariant(0x0addd95fu)) return false;
        break;
    }
    case Types::FOUND_PANTHEON:
    case Types::ADD_BELIEF: {
        pkRequest->m_eType = eType;
        const Data::TypedVariant * value = kParameters.FindVariant(0xa44b2907u);
        if (!value || GameCore::Types::GetIndex(static_cast<GameCore::BeliefTypes>(static_cast<uint>(*value))) ==
                      static_cast<GameCore::BeliefTypes>(-1)) return false;
        break;
    }
    case Types::SET_ESCAPE_ROUTE: {
        pkRequest->m_eType = eType;
        const Data::TypedVariant * value = kParameters.FindVariant(0x5fae19efu);
        if (!value || GameCore::Types::GetIndex(static_cast<GameCore::DistrictTypes>(static_cast<uint>(*value))) ==
                      static_cast<GameCore::DistrictTypes>(-1)) return false;
        kParameters.FindVariant(0xc26f6f5bu);
        break;
    }
    case Types::DECLARE_WAR:
    case Types::MAKE_PEACE:
        pkRequest->m_eType = eType;
        if (!kParameters.FindVariant(0x0483191cu) || !kParameters.FindVariant(0x6f25158bu)) return false;
        parseMode = false;
        break;
    case Types::UNLOCK_POLICIES:
        pkRequest->m_eType = eType;
        parseMode = false;
        break;
    case Types::CHOOSE_ARTIFACT_PLAYER:
    case Types::LEVY_MILITARY:
    case Types::RETURN_LEVIED_MILITARY:
    case Types::GIVE_INFLUENCE_TOKEN:
        pkRequest->m_eType = eType;
        if (!kParameters.FindVariant(0x0483191cu)) return false;
        break;
    case Types::RECRUIT_GREAT_PERSON:
    case Types::REJECT_GREAT_PERSON:
        pkRequest->m_eType = eType;
        if (!kParameters.FindVariant(0x385fc342u)) return false;
        break;
    case Types::PATRONIZE_GREAT_PERSON:
        pkRequest->m_eType = eType;
        if (!kParameters.FindVariant(0x385fc342u) || !kParameters.FindVariant(0x2b8aba02u)) return false;
        break;
    case Types::APPOINT_GOVERNOR:
    case Types::ASSIGN_GOVERNOR:
    case Types::PROMOTE_GOVERNOR:
        pkRequest->m_eType = eType;
        if (!kParameters.FindVariant(0xaf5e1625u)) return false;
        break;
    case Types::MOVE_GREAT_WORK:
        pkRequest->m_eType = eType;
        if (!kParameters.FindVariant(0x0483191cu) || !kParameters.FindVariant(0x262cb79eu) ||
            !kParameters.FindVariant(0xe5f2cf9bu) || !kParameters.FindVariant(0xdc6e26b0u) ||
            !kParameters.FindVariant(0xb18e6fa8u) || !kParameters.FindVariant(0x2baddf94u)) return false;
        break;
    case Types::NAME_CORPORATION:
        pkRequest->m_eType = eType;
        if (!kParameters.FindVariant(0x0483191cu) || !kParameters.FindVariant(0x1c32c6fcu) ||
            !kParameters.FindVariant(0x71730cc2u)) return false;
        break;
    case Types::COMMEMORATE:
        pkRequest->m_eType = eType;
        if (!kParameters.FindVariant(0x6a475e64u)) return false;
        break;
    case Types::COMPLIMENT_PRIDE_MOMENT:
        pkRequest->m_eType = eType;
        if (!kParameters.FindVariant(0xdcbf23c7u)) return false;
        break;
    case Types::ACCEPT_EMERGENCY:
    case Types::REJECT_EMERGENCY:
        pkRequest->m_eType = eType;
        if (!kParameters.FindVariant(0x15323433u) || !kParameters.FindVariant(0xba2f6c9fu)) return false;
        break;
    case Types::WORLD_CONGRESS_RESOLUTION_VOTE:
        pkRequest->m_eType = eType;
        if (!kParameters.FindVariant(0x4adaf2b8u)) return false;
        [[fallthrough]];
    case Types::WORLD_CONGRESS_RESOLUTION_SELECTION:
        pkRequest->m_eType = eType;
        if (!kParameters.FindVariant(0x0ee7635du) || !kParameters.FindVariant(0xf6c73455u) ||
            !kParameters.FindVariant(0xdf52dc5bu)) return false;
        break;
    case Types::WORLD_CONGRESS_DISCUSSION_VOTE:
        pkRequest->m_eType = eType;
        if (!kParameters.FindVariant(0x0483191cu) || !kParameters.FindVariant(0x6f25158bu) ||
            !kParameters.FindVariant(0x4adaf2b8u)) return false;
        break;
    case Types::WORLD_CONGRESS_DISCUSSION_SELECTION:
        pkRequest->m_eType = eType;
        if (!kParameters.FindVariant(0xba2f6c9fu) || !kParameters.FindVariant(0xfb44138cu)) return false;
        break;
    case Types::WORLD_CONGRESS_INDICATE_DESIRE:
        pkRequest->m_eType = eType;
        if (!kParameters.FindVariant(0xc65a8ea6u)) return false;
        break;
    case Types::WORLD_CONGRESS_LOOKED_AT_AVAILABLE:
    case Types::WORLD_CONGRESS_SUBMIT_TURN:
        pkRequest->m_eType = eType;
        break;
    default:
        return false;
    }

    if (parseMode && !GetInsertMode(kParameters, pkRequest)) return false;
    pkRequest->m_kParameters.Copy(kParameters, nullptr, false);
    bResult = true;
    return bResult;
}

// Linux XP2 RVA 0x2b577c0
BaseHandler * Manager::CreateHandler(Types::TypeHash eType) {
    auto it = ms_kHandlerRegistry.find(eType);
    if (it != ms_kHandlerRegistry.end()) {
        return (*it).second.m_kCreator();
    }
    return nullptr;
}

// Linux XP2 RVA 0x2b57540
BaseHandler * Manager::CreateHandler(PlayerTypes ePlayer, const Request & kRequest) {
    BaseHandler * handler = CreateHandler(kRequest.m_eType);
    if (handler) {
        handler->Initialize(ePlayer, kRequest);
    }
    return handler;
}

// Linux XP2 RVA 0x2b57890
void Manager::Process(PlayerTypes ePlayer, const Request & kRequest) {
    if (static_cast<uint>(ePlayer) >= 64) return;

    BaseHandler * pkHandler = CreateHandler(ePlayer, kRequest);
    GameCore::Player::Instance & kPlayer = Context::Globals::GetPlayer(ePlayer);
    if (pkHandler) {
        if (CanStart(pkHandler, false, nullptr)) {
            pkHandler->Start();
            Reporting::Event::Type kEvent(0x059d6cc2u, kRequest.m_eType);
            Reporting::Event::Send(kEvent, static_cast<int>(ePlayer));
            GameCore::Player::Processor::UpdateEndTurnBlockingState(kPlayer);
        }
        delete pkHandler;
        return;
    }
    if (!CanStart(ePlayer, kRequest, false, nullptr)) return;

    switch (kRequest.m_eType) {
    case Types::FOUND_PANTHEON: {
        GameCore::Game::Religion & kReligion = GameCore::Game::Religion::Edit();
        const PlayerTypes ePlayerID = kPlayer.GetID();
        const Data::TypedVariant & pkBelief = kRequest.GetParameters().GetVariant(0xa44b2907u);
        kReligion.FoundPantheon(ePlayerID, static_cast<GameCore::BeliefTypes>(static_cast<int>(pkBelief)));
        break;
    }
    case Types::ADD_BELIEF: {
        GameCore::Game::Religion & kReligion = GameCore::Game::Religion::Edit();
        const PlayerTypes ePlayerID = kPlayer.GetID();
        const Data::TypedVariant & pkBelief = kRequest.GetParameters().GetVariant(0xa44b2907u);
        kReligion.AddBelief(ePlayerID, static_cast<GameCore::BeliefTypes>(static_cast<int>(pkBelief)));
        break;
    }
    case Types::DECLARE_WAR: {
        const Data::TypedVariant & pkPlayer1 = kRequest.GetParameters().GetVariant(0x0483191cu);
        const Data::TypedVariant & pkPlayer2 = kRequest.GetParameters().GetVariant(0x6f25158bu);
        const PlayerTypes ePlayer1 = static_cast<PlayerTypes>(static_cast<int>(pkPlayer1));
        const PlayerTypes ePlayer2 = static_cast<PlayerTypes>(static_cast<int>(pkPlayer2));
        if (!Player::Manager::GetInstance().IsValid(ePlayer1) ||
            !Player::Manager::GetInstance().IsValid(ePlayer2) || ePlayer1 == ePlayer2) break;
        GameCore::Player::Instance & kFirstPlayer = Context::Globals::GetPlayer(ePlayer1);
        GameCore::Player::Instance & kSecondPlayer = Context::Globals::GetPlayer(ePlayer2);
        GameCore::Player::Diplomacy & kDiplomacy = kFirstPlayer.EditDiplomacy();
        kDiplomacy.DeclareWarOn(kSecondPlayer.GetID(), static_cast<GameCore::WarTypes>(0x4396d725u),
                                false, false, false);
        break;
    }
    case Types::MAKE_PEACE: {
        const Data::TypedVariant & pkPlayer1 = kRequest.GetParameters().GetVariant(0x0483191cu);
        const Data::TypedVariant & pkPlayer2 = kRequest.GetParameters().GetVariant(0x6f25158bu);
        const PlayerTypes ePlayer1 = static_cast<PlayerTypes>(static_cast<int>(pkPlayer1));
        const PlayerTypes ePlayer2 = static_cast<PlayerTypes>(static_cast<int>(pkPlayer2));
        if (!Player::Manager::GetInstance().IsValid(ePlayer1) ||
            !Player::Manager::GetInstance().IsValid(ePlayer2) || ePlayer1 == ePlayer2) break;
        GameCore::Player::Instance & kFirstPlayer = Context::Globals::GetPlayer(ePlayer1);
        GameCore::Player::Instance & kSecondPlayer = Context::Globals::GetPlayer(ePlayer2);
        GameCore::Player::Diplomacy & kDiplomacy = kFirstPlayer.EditDiplomacy();
        kDiplomacy.MakePeaceWith(kSecondPlayer.GetID(), false);
        break;
    }
    case Types::COMPLIMENT_PRIDE_MOMENT: {
        const Data::TypedVariant & pkMoment = kRequest.GetParameters().GetVariant(0xdcbf23c7u);
        GameCore::Game::Eras::Edit().ComplimentPrideMoment(
            kPlayer.GetID(), static_cast<int>(pkMoment));
        break;
    }
    case Types::NAME_CORPORATION: {
        const Data::TypedVariant & pkResource = kRequest.GetParameters().GetVariant(0x1c32c6fcu);
        const Data::TypedVariant & pkName = kRequest.GetParameters().GetVariant(0x71730cc2u);
        const GameCore::ResourceTypes eResource = static_cast<GameCore::ResourceTypes>(static_cast<int>(pkResource));
        const char * szName = pkName;
        GameCore::Game::Economic::Manager & kEconomicManager = GameCore::Game::Economic::Manager::Edit();
        const PlayerTypes ePlayerID = kPlayer.GetID();
        kEconomicManager.SetCorporationName(ePlayerID, eResource, String::BasicU8(szName));
        break;
    }
    case Types::LEVY_MILITARY: {
        const Data::TypedVariant & pkTarget = kRequest.GetParameters().GetVariant(0x0483191cu);
        const PlayerTypes eTarget = static_cast<PlayerTypes>(static_cast<int>(pkTarget));
        if (!Player::Manager::GetInstance().IsValid(eTarget)) break;
        kPlayer.EditInfluence().LevyMilitary(eTarget);
        break;
    }
    case Types::RETURN_LEVIED_MILITARY: {
        const Data::TypedVariant & pkTarget = kRequest.GetParameters().GetVariant(0x0483191cu);
        const PlayerTypes eTarget = static_cast<PlayerTypes>(static_cast<int>(pkTarget));
        if (!Player::Manager::GetInstance().IsValid(eTarget)) break;
        kPlayer.EditInfluence().ReturnLeviedMilitary(eTarget);
        break;
    }
    case Types::GIVE_INFLUENCE_TOKEN: {
        const Data::TypedVariant & pkTarget = kRequest.GetParameters().GetVariant(0x0483191cu);
        const PlayerTypes eTarget = static_cast<PlayerTypes>(static_cast<int>(pkTarget));
        if (!Player::Manager::GetInstance().IsValid(eTarget)) break;
        kPlayer.EditInfluence().GiveTokenToPlayer(eTarget);
        break;
    }
    case Types::APPOINT_GOVERNOR: {
        const Data::TypedVariant & pkGovernor = kRequest.GetParameters().GetVariant(0xaf5e1625u);
        const GameCore::GovernorTypes eGovernor = static_cast<GameCore::GovernorTypes>(static_cast<int>(pkGovernor));
        if (Player::Governors::Get(kPlayer).CanAppointGovernor(eGovernor))
            Player::Governors::Edit(kPlayer).AppointGovernor(eGovernor);
        break;
    }
    case Types::ASSIGN_GOVERNOR: {
        const Data::TypedVariant & pkGovernor = kRequest.GetParameters().GetVariant(0xaf5e1625u);
        const Data::TypedVariant & pkOwner = kRequest.GetParameters().GetVariant(0x0483191cu);
        const Data::TypedVariant & pkCity = kRequest.GetParameters().GetVariant(0xe5f2cf9bu);
        const GameCore::GovernorTypes eGovernor = static_cast<GameCore::GovernorTypes>(static_cast<int>(pkGovernor));
        const PlayerTypes eCityOwner = static_cast<PlayerTypes>(static_cast<int>(pkOwner));
        const uint uiCity = pkCity;
        if (static_cast<int>(eGovernor) == -1 || static_cast<int>(eCityOwner) == -1) break;
        GameCore::Player::CityID kCityID(eCityOwner, uiCity);
        Player::Governors::Edit(kPlayer).AssignGovernor(eGovernor, kCityID);
        break;
    }
    case Types::PROMOTE_GOVERNOR: {
        const Data::TypedVariant & pkGovernor = kRequest.GetParameters().GetVariant(0xaf5e1625u);
        const Data::TypedVariant & pkPromotion = kRequest.GetParameters().GetVariant(0x6d4bd4eau);
        const GameCore::GovernorTypes eGovernor = static_cast<GameCore::GovernorTypes>(static_cast<int>(pkGovernor));
        const GameCore::GovernorPromotionTypes ePromotion =
            static_cast<GameCore::GovernorPromotionTypes>(static_cast<int>(pkPromotion));
        if (static_cast<int>(eGovernor) == -1 || static_cast<int>(ePromotion) == -1) break;
        GameCore::Player::Governors & kGovernors = Player::Governors::Edit(kPlayer);
        GameCore::Governor::Instance * pkGovernorInstance = kGovernors.EditGovernor(eGovernor);
        if (pkGovernorInstance && kGovernors.CanEarnPromotion(pkGovernorInstance, ePromotion))
            kGovernors.PromoteGovernor(eGovernor, ePromotion);
        break;
    }
    case Types::SET_ESCAPE_ROUTE: {
        const auto eDistrict = static_cast<GameCore::DistrictTypes>(
            static_cast<int>(kRequest.GetParameters().GetVariant(0x5fae19efu)));
        uint uiUnitID = UINT32_MAX;
        if (kRequest.GetParameters().FindVariant(0xc26f6f5bu))
            uiUnitID = kRequest.GetParameters().GetVariant(0xc26f6f5bu);
        GameCore::Unit::Instance * pkSpy;
        if (uiUnitID == UINT32_MAX) {
            // XP2 0x2b58afa returns a const view; 0x2b58b0e edits that live spy.
            pkSpy = const_cast<GameCore::Unit::Instance *>(kPlayer.GetEspionage().GetNextEscapingSpy());
        } else {
            pkSpy = kPlayer.GetUnits().Find(uiUnitID);
        }
        if (pkSpy) {
            pkSpy->EditEspionage().SetEscapeRoute(eDistrict);
            GameCore::Rules::Espionage::Get().ResolveEscape(pkSpy);
        }
        break;
    }
    case Types::UNLOCK_POLICIES: {
        const int iCost = kPlayer.GetCulture().GetCostToUnlockPolicies();
        const bool bUseFaith = Context::Globals::GetParameters()->GOVERNMENT_UNLOCK_WITH_FAITH();
        if (bUseFaith) {
            kPlayer.EditReligion().ChangeFaithBalance(FixedPointT<8>(-iCost));
        } else {
            kPlayer.EditTreasury().ChangeGoldBalance(FixedPointT<8>(-iCost));
        }
        kPlayer.EditCulture().SetCivicCompletedThisTurn(true);
        break;
    }
    case Types::WORLD_CONGRESS_RESOLUTION_VOTE: {
        const GameCore::ResolutionTypes eResolution =
            static_cast<GameCore::ResolutionTypes>(static_cast<int>(kRequest.GetParameters().GetVariant(0xee7635du)));
        const int iVotes = kRequest.GetParameters().GetVariant(0x4adaf2b8u);
        GameCore::Congress::Manager::Edit().SubmitResolutionVotes(kPlayer.GetID(), eResolution, iVotes);
        const int iOption = kRequest.GetParameters().GetVariant(0xdf52dc5bu);
        const int iSelection = kRequest.GetParameters().GetVariant(0xf6c73455u);
        const GameCore::Definition::Resolution * pkDefinition =
            GameCore::Definitions::GetResolutionDefinitions().Find(static_cast<uint>(eResolution));
        if (!pkDefinition) break;
        switch (pkDefinition->GetTargetKindHash()) {
        case 0x971e421cu:
            GameCore::Congress::Manager::Edit().SubmitResolutionDecisionFromUi(
                kPlayer.GetID(), eResolution, static_cast<PlayerTypes>(iSelection), iOption);
            break;
        case 0x855d97a5u:
            GameCore::Congress::Manager::Edit().SubmitResolutionDecisionFromUi(
                kPlayer.GetID(), eResolution, static_cast<GameCore::ResourceTypes>(iSelection), iOption);
            break;
        case 0xdf6d7483u:
            GameCore::Congress::Manager::Edit().SubmitResolutionDecisionFromUi(
                kPlayer.GetID(), eResolution, static_cast<GameCore::FeatureTypes>(iSelection), iOption);
            break;
        case 0xa0ac91ecu:
            GameCore::Congress::Manager::Edit().SubmitResolutionDecisionFromUi(
                kPlayer.GetID(), eResolution, static_cast<GameCore::GreatPersonClassTypes>(iSelection), iOption);
            break;
        case 0x12739664u:
            GameCore::Congress::Manager::Edit().SubmitResolutionDecisionFromUi(
                kPlayer.GetID(), eResolution, static_cast<GameCore::MinorCivBonusTypes>(iSelection), iOption);
            break;
        case 0xa886d6d0u:
            GameCore::Congress::Manager::Edit().SubmitResolutionDecisionFromUi(
                kPlayer.GetID(), eResolution, static_cast<GameCore::GovernorTypes>(iSelection), iOption);
            break;
        case 0x2999974au:
            GameCore::Congress::Manager::Edit().SubmitResolutionDecisionFromUi(
                kPlayer.GetID(), eResolution, static_cast<GameCore::ReligionTypes>(iSelection), iOption);
            break;
        case 0x9ecbb9d8u:
            GameCore::Congress::Manager::Edit().SubmitResolutionDecisionFromUi(
                kPlayer.GetID(), eResolution, static_cast<GameCore::GreatWorkObjectTypes>(iSelection), iOption);
            break;
        case 0x080d3734u:
            GameCore::Congress::Manager::Edit().SubmitResolutionDecisionFromUi(
                kPlayer.GetID(), eResolution, static_cast<GameCore::DistrictTypes>(iSelection), iOption);
            break;
        case 0xd8a30267u:
            GameCore::Congress::Manager::Edit().SubmitResolutionDecisionFromUi(
                kPlayer.GetID(), eResolution, static_cast<GameCore::BuildingTypes>(iSelection), iOption);
            break;
        case 0x5f149060u:
            GameCore::Congress::Manager::Edit().SubmitResolutionDecisionFromUi(
                kPlayer.GetID(), eResolution, static_cast<GameCore::GovernmentTypes>(iSelection), iOption);
            break;
        case 0xef09d10bu:
            GameCore::Congress::Manager::Edit().SubmitResolutionDecisionFromUi(
                kPlayer.GetID(), eResolution, static_cast<GameCore::ProjectTypes>(iSelection), iOption);
            break;
        case 0x9bccf485u:
            GameCore::Congress::Manager::Edit().SubmitResolutionDecisionFromUi(
                kPlayer.GetID(), eResolution, static_cast<GameCore::UnitOperationTypes>(iSelection), iOption);
            break;
        case 0xff7a3d6fu:
            GameCore::Congress::Manager::Edit().SubmitResolutionDecisionFromUi(
                kPlayer.GetID(), eResolution, static_cast<GameCore::PolicyTypes>(iSelection), iOption);
            break;
        case 0xb1ee7844u:
            GameCore::Congress::Manager::Edit().SubmitResolutionDecisionFromUi(
                kPlayer.GetID(), eResolution, static_cast<GameCore::YieldTypes>(iSelection), iOption);
            break;
        case 0x3fb57bdbu:
            GameCore::Congress::Manager::Edit().SubmitResolutionDecisionFromUi(
                kPlayer.GetID(), eResolution, static_cast<GameCore::UnitPromotionClassTypes>(iSelection), iOption);
            break;
        }
        break;
    }
    case Types::WORLD_CONGRESS_RESOLUTION_SELECTION: {
        const GameCore::ResolutionTypes eResolution =
            static_cast<GameCore::ResolutionTypes>(static_cast<int>(kRequest.GetParameters().GetVariant(0xee7635du)));
        const int iOption = kRequest.GetParameters().GetVariant(0xdf52dc5bu);
        const int iSelection = kRequest.GetParameters().GetVariant(0xf6c73455u);
        const GameCore::Definition::Resolution * pkDefinition =
            GameCore::Definitions::GetResolutionDefinitions().Find(static_cast<uint>(eResolution));
        if (!pkDefinition) break;
        switch (pkDefinition->GetTargetKindHash()) {
        case 0x971e421cu:
            GameCore::Congress::Manager::Edit().SubmitResolutionDecisionFromUi(
                kPlayer.GetID(), eResolution, static_cast<PlayerTypes>(iSelection), iOption);
            break;
        case 0x855d97a5u:
            GameCore::Congress::Manager::Edit().SubmitResolutionDecisionFromUi(
                kPlayer.GetID(), eResolution, static_cast<GameCore::ResourceTypes>(iSelection), iOption);
            break;
        case 0xdf6d7483u:
            GameCore::Congress::Manager::Edit().SubmitResolutionDecisionFromUi(
                kPlayer.GetID(), eResolution, static_cast<GameCore::FeatureTypes>(iSelection), iOption);
            break;
        case 0xa0ac91ecu:
            GameCore::Congress::Manager::Edit().SubmitResolutionDecisionFromUi(
                kPlayer.GetID(), eResolution, static_cast<GameCore::GreatPersonClassTypes>(iSelection), iOption);
            break;
        case 0x12739664u:
            GameCore::Congress::Manager::Edit().SubmitResolutionDecisionFromUi(
                kPlayer.GetID(), eResolution, static_cast<GameCore::MinorCivBonusTypes>(iSelection), iOption);
            break;
        case 0xa886d6d0u:
            GameCore::Congress::Manager::Edit().SubmitResolutionDecisionFromUi(
                kPlayer.GetID(), eResolution, static_cast<GameCore::GovernorTypes>(iSelection), iOption);
            break;
        case 0x2999974au:
            GameCore::Congress::Manager::Edit().SubmitResolutionDecisionFromUi(
                kPlayer.GetID(), eResolution, static_cast<GameCore::ReligionTypes>(iSelection), iOption);
            break;
        case 0x9ecbb9d8u:
            GameCore::Congress::Manager::Edit().SubmitResolutionDecisionFromUi(
                kPlayer.GetID(), eResolution, static_cast<GameCore::GreatWorkObjectTypes>(iSelection), iOption);
            break;
        case 0x080d3734u:
            GameCore::Congress::Manager::Edit().SubmitResolutionDecisionFromUi(
                kPlayer.GetID(), eResolution, static_cast<GameCore::DistrictTypes>(iSelection), iOption);
            break;
        case 0xd8a30267u:
            GameCore::Congress::Manager::Edit().SubmitResolutionDecisionFromUi(
                kPlayer.GetID(), eResolution, static_cast<GameCore::BuildingTypes>(iSelection), iOption);
            break;
        case 0x5f149060u:
            GameCore::Congress::Manager::Edit().SubmitResolutionDecisionFromUi(
                kPlayer.GetID(), eResolution, static_cast<GameCore::GovernmentTypes>(iSelection), iOption);
            break;
        case 0xef09d10bu:
            GameCore::Congress::Manager::Edit().SubmitResolutionDecisionFromUi(
                kPlayer.GetID(), eResolution, static_cast<GameCore::ProjectTypes>(iSelection), iOption);
            break;
        case 0x9bccf485u:
            GameCore::Congress::Manager::Edit().SubmitResolutionDecisionFromUi(
                kPlayer.GetID(), eResolution, static_cast<GameCore::UnitOperationTypes>(iSelection), iOption);
            break;
        case 0xff7a3d6fu:
            GameCore::Congress::Manager::Edit().SubmitResolutionDecisionFromUi(
                kPlayer.GetID(), eResolution, static_cast<GameCore::PolicyTypes>(iSelection), iOption);
            break;
        case 0xb1ee7844u:
            GameCore::Congress::Manager::Edit().SubmitResolutionDecisionFromUi(
                kPlayer.GetID(), eResolution, static_cast<GameCore::YieldTypes>(iSelection), iOption);
            break;
        case 0x3fb57bdbu:
            GameCore::Congress::Manager::Edit().SubmitResolutionDecisionFromUi(
                kPlayer.GetID(), eResolution, static_cast<GameCore::UnitPromotionClassTypes>(iSelection), iOption);
            break;
        }
        break;
    }
    case Types::WORLD_CONGRESS_DISCUSSION_VOTE: {
        const Data::TypedVariant & pkPlayer1 = kRequest.GetParameters().GetVariant(0x0483191cu);
        const Data::TypedVariant & pkPlayer2 = kRequest.GetParameters().GetVariant(0x6f25158bu);
        const Data::TypedVariant & pkVotes = kRequest.GetParameters().GetVariant(0x4adaf2b8u);
        const PlayerTypes ePlayer1 = static_cast<PlayerTypes>(static_cast<int>(pkPlayer1));
        const PlayerTypes ePlayer2 = static_cast<PlayerTypes>(static_cast<int>(pkPlayer2));
        const int iVotes = pkVotes;
        const GameCore::Congress::Discussion * pkDiscussion =
            GameCore::Congress::Manager::Get().FindDiscussion(ePlayer1, ePlayer2);
        if (pkDiscussion)
            GameCore::Congress::Manager::Edit().SubmitVotes(kPlayer.GetID(), *pkDiscussion, iVotes);
        break;
    }
    case Types::WORLD_CONGRESS_DISCUSSION_SELECTION: {
        const Data::TypedVariant & pkTarget = kRequest.GetParameters().GetVariant(0xba2f6c9fu);
        const Data::TypedVariant & pkDiscussion = kRequest.GetParameters().GetVariant(0xfb44138cu);
        GameCore::Congress::Manager::Edit().SubmitDiscussionDecision(
            kPlayer.GetID(), static_cast<PlayerTypes>(static_cast<int>(pkTarget)),
            static_cast<GameCore::DiscussionTypes>(static_cast<int>(pkDiscussion)));
        break;
    }
    case Types::WORLD_CONGRESS_INDICATE_DESIRE: {
        const Data::TypedVariant & pkWants = kRequest.GetParameters().GetVariant(0xc65a8ea6u);
        Player::Congress::Edit(kPlayer.GetID()).ChangeWantsCongressToMeet(static_cast<bool>(pkWants));
        break;
    }
    case Types::WORLD_CONGRESS_LOOKED_AT_AVAILABLE: {
        const int iTurn = Context::Globals::GetGame()->GetCurrentGameTurn();
        Player::Congress::Edit(kPlayer.GetID()).SetLastTurnConsideredCongress(iTurn);
        break;
    }
    case Types::WORLD_CONGRESS_SUBMIT_TURN: {
        const int iTurn = Context::Globals::GetGame()->GetCurrentGameTurn();
        Player::Congress::Edit(kPlayer.GetID()).SetCongressCompletedTurn(iTurn);
        break;
    }
    case Types::RESEARCH: {
        const Data::TypedVariant * pkVariant = kRequest.GetParameters().FindVariant(0x14b7f8a8u);
        if (pkVariant->IsArray()) {
            if (pkVariant->GetElementSize() != sizeof(GameCore::TechTypes)) break;
            GameCore::Player::Techs & kTechs = kPlayer.EditTechs();
            const GameCore::TechTypes * pValues = pkVariant->GetAs<GameCore::TechTypes>();
            const uint uiCount = pkVariant->GetElementCount();
            GameCore::Utilities::Queue<GameCore::TechTypes, 4> kQueue(pValues, uiCount);
            kTechs.SetResearchingTech(kQueue,
                static_cast<GameCore::Player::Techs::InsertMode>(kRequest.m_eInsertMode));
        } else {
            GameCore::Player::Techs & kTechs = kPlayer.EditTechs();
            kTechs.SetResearchingTech(static_cast<GameCore::TechTypes>(static_cast<int>(*pkVariant)),
                                      static_cast<GameCore::Player::Techs::InsertMode>(kRequest.m_eInsertMode));
        }
        break;
    }
    case Types::PROGRESS_CIVIC: {
        const Data::TypedVariant * pkVariant = kRequest.GetParameters().FindVariant(0xa60f82f4u);
        if (pkVariant->IsArray()) {
            if (pkVariant->GetElementSize() != sizeof(GameCore::CivicTypes)) break;
            GameCore::Player::Culture & kCulture = kPlayer.EditCulture();
            const GameCore::CivicTypes * pValues = pkVariant->GetAs<GameCore::CivicTypes>();
            const uint uiCount = pkVariant->GetElementCount();
            GameCore::Utilities::Queue<GameCore::CivicTypes, 4> kQueue(pValues, uiCount);
            kCulture.SetProgressingCivic(kQueue,
                static_cast<GameCore::Player::Culture::InsertMode>(kRequest.m_eInsertMode));
        } else {
            GameCore::Player::Culture & kCulture = kPlayer.EditCulture();
            kCulture.SetProgressingCivic(static_cast<GameCore::CivicTypes>(static_cast<int>(*pkVariant)),
                                         static_cast<GameCore::Player::Culture::InsertMode>(kRequest.m_eInsertMode));
        }
        break;
    }
    case Types::CHOOSE_ARTIFACT_PLAYER: {
        const GameCore::Player::Units & kUnits = kPlayer.GetUnits();
        const uint uiUnitID = kPlayer.GetUnits().GetNextExtractingArchaeologistID();
        GameCore::Unit::Instance * pkUnit = kUnits.Find(uiUnitID);
        if (!pkUnit) break;
        const auto eOwner = static_cast<PlayerTypes>(
            static_cast<int>(kRequest.GetParameters().GetVariant(0x0483191cu)));
        const GameCore::GreatWorkListIndex iGreatWork = pkUnit->GetArchaeology().GetGreatWorkIndex();
        GameCore::Game::Culture::Edit().SetGreatWorkPlayer(static_cast<int>(iGreatWork), eOwner);
        pkUnit->EditArchaeology().SetChoosingArtifact(false);
        GameCore::Game::Culture::Edit().AddArtifactToBuilding(pkUnit);
        pkUnit->EditArchaeology().SetArtifactIndex(-1);
        pkUnit->EditArchaeology().SetGreatWorkIndex(static_cast<GameCore::GreatWorkListIndex>(-1));
        Reporting::Event::Type kChosenEvent(0x9d4424f5u);
        Reporting::Event::Send(kChosenEvent, pkUnit->GetComponentID());
        const GameCore::BuildingTypes eHomeBuilding = pkUnit->GetArchaeology().GetHomeBuilding();
        const uint uiHomeCity = pkUnit->GetArchaeology().GetHomeCityID();
        const GameCore::City::Instance * pkHomeCity = kPlayer.GetCities().Find(uiHomeCity);
        if (pkHomeCity->GetBuildings().GetFreeSlot(eHomeBuilding) != -1) break;
        GameCore::Player::Units & kPlayerUnits = kPlayer.EditUnits();
        for (auto it = kPlayerUnits.begin(), end = kPlayerUnits.end(); it != end; ++it) {
            GameCore::Unit::Instance & kOtherUnit = *it;
            const uint uiOtherCity = kOtherUnit.GetArchaeology().GetHomeCityID();
            const GameCore::BuildingTypes eOtherBuilding = kOtherUnit.GetArchaeology().GetHomeBuilding();
            if (eHomeBuilding == eOtherBuilding && uiHomeCity == uiOtherCity && eOtherBuilding != static_cast<GameCore::BuildingTypes>(-1)) {
                Reporting::Event::Type kRetireEvent(0xc1300ee7u);
                Reporting::Event::Send(kRetireEvent, kOtherUnit.GetComponentID(), 0);
                kPlayer.EditUnits().DelayedDestroy(&kOtherUnit);
            }
        }
        break;
    }
    case Types::MOVE_GREAT_WORK: {
        const PlayerTypes ePlayer1 = static_cast<PlayerTypes>(
            static_cast<int>(kRequest.GetParameters().GetVariant(0x0483191cu)));
        const uint uiSourceCityID = kRequest.GetParameters().GetVariant(0x262cb79eu);
        const uint uiDestCityID = kRequest.GetParameters().GetVariant(0xe5f2cf9bu);
        const auto iGreatWork = static_cast<GameCore::GreatWorkListIndex>(
            static_cast<int>(kRequest.GetParameters().GetVariant(0xdc6e26b0u)));
        if (static_cast<int>(iGreatWork) == -1) break;
        GameCore::BuildingTypes eSourceBuilding = static_cast<GameCore::BuildingTypes>(-1);
        if (kRequest.GetParameters().FindVariant(0x84dbad68u))
            eSourceBuilding = static_cast<GameCore::BuildingTypes>(
                static_cast<int>(kRequest.GetParameters().GetVariant(0x84dbad68u)));
        const auto eDestBuilding = static_cast<GameCore::BuildingTypes>(
            static_cast<int>(kRequest.GetParameters().GetVariant(0xb18e6fa8u)));
        const int iSlot = kRequest.GetParameters().GetVariant(0x2baddf94u);
        GameCore::Player::Instance & kOtherPlayerInstance = Context::Globals::GetPlayer(ePlayer1);
        GameCore::City::Instance * pkSourceCity = kOtherPlayerInstance.GetCities().Find(uiSourceCityID);
        GameCore::City::Instance * pkDestCity = kOtherPlayerInstance.GetCities().Find(uiDestCityID);
        if (!pkSourceCity || !pkDestCity) break;
        const GameCore::GreatWorkListIndex iDestGreatWork =
            pkDestCity->GetBuildings().GetGreatWorkInSlot(eDestBuilding, iSlot);
        const int iSourceSlot = pkSourceCity->EditBuildings().RemoveGreatWork(iGreatWork);
        if (iSourceSlot < 0) break;
        if (eSourceBuilding != static_cast<GameCore::BuildingTypes>(-1) &&
            iDestGreatWork != static_cast<GameCore::GreatWorkListIndex>(-1)) {
            GameCore::Game::Instance & kGame = *Context::Globals::GetGame();
            GameCore::Game::Signals & kSignals = kGame.GetSignals();
            const GameCore::GreatWorkTypes eOtherWork =
                GameCore::Game::Culture::Get().GetGreatWorks()[static_cast<uint>(iDestGreatWork)].m_eType;
            kSignals.OnGreatWorkRemoved.Dispatch(pkSourceCity, eOtherWork);
            kSignals.OnGreatWorkAdded.Dispatch(pkDestCity, eOtherWork);
            pkDestCity->EditBuildings().RemoveGreatWork(iDestGreatWork);
            pkSourceCity->EditBuildings().AddGreatWorkToSlot(iDestGreatWork, eSourceBuilding, iSourceSlot);
            Reporting::Event::Type kMovedEvent(0x9648f000u);
            Reporting::Event::Send(kMovedEvent, pkDestCity->GetComponentID(), pkSourceCity->GetComponentID(),
                                   static_cast<int>(iDestGreatWork), static_cast<int>(eSourceBuilding));
        }
        GameCore::Game::Instance & kGame = *Context::Globals::GetGame();
        GameCore::Game::Signals & kSignals = kGame.GetSignals();
        const GameCore::GreatWorkTypes eWork =
            GameCore::Game::Culture::Get().GetGreatWorks()[static_cast<uint>(iGreatWork)].m_eType;
        kSignals.OnGreatWorkRemoved.Dispatch(pkSourceCity, eWork);
        kSignals.OnGreatWorkAdded.Dispatch(pkDestCity, eWork);
        pkDestCity->EditBuildings().AddGreatWorkToSlot(iGreatWork, eDestBuilding, iSlot);
        Reporting::Event::Type kMovedEvent(0x9648f000u);
        Reporting::Event::Send(kMovedEvent, pkSourceCity->GetComponentID(), pkDestCity->GetComponentID(),
                               static_cast<int>(iGreatWork), static_cast<int>(eDestBuilding));
        break;
    }
    case Types::RECRUIT_GREAT_PERSON: {
        const Data::TypedVariant & pkPerson = kRequest.GetParameters().GetVariant(0x385fc342u);
        GameCore::Game::GreatPeople::Edit().RecruitPerson(
            kPlayer.GetID(), static_cast<GameCore::GreatPersonIndividualTypes>(static_cast<int>(pkPerson)));
        break;
    }
    case Types::REJECT_GREAT_PERSON: {
        const Data::TypedVariant & pkPerson = kRequest.GetParameters().GetVariant(0x385fc342u);
        GameCore::Game::GreatPeople::Edit().RejectPerson(
            kPlayer.GetID(), static_cast<GameCore::GreatPersonIndividualTypes>(static_cast<int>(pkPerson)));
        break;
    }
    case Types::PATRONIZE_GREAT_PERSON: {
        const Data::TypedVariant & pkPerson = kRequest.GetParameters().GetVariant(0x385fc342u);
        const Data::TypedVariant & pkYield = kRequest.GetParameters().GetVariant(0x2b8aba02u);
        GameCore::Game::GreatPeople::Edit().PatronizePerson(
            kPlayer.GetID(), static_cast<GameCore::GreatPersonIndividualTypes>(static_cast<int>(pkPerson)),
            static_cast<GameCore::YieldTypes>(static_cast<int>(pkYield)));
        break;
    }
    case Types::COMMEMORATE: {
        const Data::TypedVariant & pkCommemoration = kRequest.GetParameters().GetVariant(0x6a475e64u);
        GameCore::Game::Eras::Edit().Commemorate(
            kPlayer.GetID(), static_cast<GameCore::CommemorationTypes>(static_cast<int>(pkCommemoration)));
        break;
    }
    case Types::FOUND_RELIGION: {
        const Data::TypedVariant & pkReligion = kRequest.GetParameters().GetVariant(0x22a25b8bu);
        const Data::TypedVariant & pkName = kRequest.GetParameters().GetVariant(0x0addd95fu);
        const GameCore::ReligionTypes eReligion = static_cast<GameCore::ReligionTypes>(static_cast<int>(pkReligion));
        const GameCore::ReligionTypes eReligionIndex =
            static_cast<GameCore::ReligionTypes>(GameCore::Types::GetIndex(eReligion));
        const char * szName = pkName;
        GameCore::Game::Religion & kReligion = GameCore::Game::Religion::Edit();
        const PlayerTypes ePlayerID = kPlayer.GetID();
        kReligion.FoundReligion(ePlayerID, eReligionIndex, szName);
        break;
    }
    case Types::ACCEPT_EMERGENCY:
    case Types::REJECT_EMERGENCY: {
        const int iPlayer = kRequest.GetParameters().GetVariant(0x15323433u);
        const int iEmergency = kRequest.GetParameters().GetVariant(0xba2f6c9fu);
        (void)iPlayer;
        (void)iEmergency;
        break;
    }
    default:
        break;
    }

    Reporting::Event::Type kEvent(0x059d6cc2u, kRequest.m_eType);
    Reporting::Event::Send(kEvent, static_cast<int>(kPlayer.GetID()));
    GameCore::Player::Processor::UpdateEndTurnBlockingState(kPlayer);
}

// Linux XP2 RVA 0x2b577a0
bool Manager::CanStart(BaseHandler * pkHandler, const bool bIsExclusionTest, ResultsType * pkResults) {
    if (!pkHandler) return false;
    return pkHandler->CanStart(bIsExclusionTest, pkResults);
}

// Linux XP2 RVA 0x2b56d60
bool Manager::CanStart(PlayerTypes ePlayer, Types::TypeHash eType, const ParameterMap & kParameters,
                       const bool bIsExclusionTest, ResultsType * pkResults) {
    Request request;
    if (!MakeRequest(ePlayer, eType, kParameters, &request)) return false;
    BaseHandler * handler = CreateHandler(ePlayer, request);
    if (handler) {
        const bool result = handler->CanStart(bIsExclusionTest, pkResults);
        delete handler;
        return result;
    }
    return CanStart(ePlayer, request, bIsExclusionTest, pkResults);
}

// Linux XP2 RVA 0x2b57570
bool Manager::CanStart(PlayerTypes ePlayer, const Request & kRequest, const bool bIsExclusionTest, ResultsType * pkResults) {
    bool bResult = true;
    if (!bIsExclusionTest) {
        const auto & kPlayer = Context::Globals::GetPlayer(ePlayer);
        if (kPlayer.IsTurnActive() && !Phase::Processor::IsAllowStrategicCommands(ePlayer)) {
            switch (kRequest.m_eType) {
            case Types::RESEARCH:
            case Types::PROGRESS_CIVIC:
            case Types::FOUND_PANTHEON:
            case Types::FOUND_RELIGION:
            case Types::ADD_BELIEF:
            case Types::GIVE_INFLUENCE_TOKEN:
            case Types::LEVY_MILITARY:
            case Types::RETURN_LEVIED_MILITARY:
            case Types::RECRUIT_GREAT_PERSON:
            case Types::REJECT_GREAT_PERSON:
            case Types::PATRONIZE_GREAT_PERSON:
            case Types::UNLOCK_POLICIES:
            case Types::SET_ESCAPE_ROUTE:
            case Types::CHOOSE_ARTIFACT_PLAYER:
            case Types::MOVE_GREAT_WORK:
            case Types::APPOINT_GOVERNOR:
            case Types::ASSIGN_GOVERNOR:
            case Types::PROMOTE_GOVERNOR:
            case Types::COMMEMORATE:
            case Types::COMPLIMENT_PRIDE_MOMENT:
            case Types::REJECT_EMERGENCY:
            case Types::ACCEPT_EMERGENCY:
            case Types::NAME_CORPORATION:
            case Types::HIRE_CLAN:
            case Types::BRIBE_CLAN:
            case Types::RANSOM_CLAN:
            case Types::INCITE_CLAN:
                bResult = false;
                break;
            default:
                break;
            }
        }
        if (bResult) {
            if (!kPlayer.IsTurnActive()) {
                bResult = false;
            } else {
                const auto & kGame = GameCore::Game::GetInstance();
                if (kPlayer.IsHuman() && kGame.IsPaused()) bResult = false;
            }
        }
    }
    return bResult;
}

// Linux XP2 RVA 0x2b56d50
void GameCore::Player::Operations::Manager::Uninitialize() {
}

} // namespace GameCore::Player::Operations
