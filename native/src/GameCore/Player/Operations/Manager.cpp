#include "GameCore/Player/Operations/Manager.hpp"
#include "AutoVariableString.hpp"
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
#include "GameCore/Game/Functions.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Phase/Processor.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Types/Functions.hpp"
#include "GameCore/Utilities/Functions.hpp"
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

bool GetInsertMode(const Data::TypedVariantVectorMap & kParameters, Request * pkRequest) {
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
