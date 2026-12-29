#include "Reconstruction/src/GameCore/Governor/GrievanceScores.inl"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.parts/Type.inl"
#include "Civ6/Src/GameCore/Core/Common/City_IInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Governor_Instance.parts/InstanceEstablished.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Governor.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Governor_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Governors.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.inl"
#include "Reconstruction/inc/GameCore/Reporting/Notification/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Notification.parts/Type.inl"
#include "Reconstruction/src/Localization/Functions.hpp"
#include "Reconstruction/inc/Localization/String.hpp"
#include "CivTech/Libs/String/Common/String_Base.h"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "au/GameCore/Governor/Instance.cpp.h"

namespace GameCore::Governor {

// Linux XP2 RVA 0x2a375f0
void Instance::AddModifiedGrievancePoints(int iDelta, int iTurns) {
    const GrievenceScoreModifier entry{iDelta, iTurns};
    m_aGrievanceScore.push_back(entry);
}

// Linux XP2 RVA 0x2a37610
void Instance::RemoveModifiedGrievancePoints(int iDelta, int iTurns) {
    Detail::RemoveGrievances(m_aGrievanceScore, iDelta, iTurns);
}

// Linux XP2 RVA 0x2a375b0
void Instance::ChangeIdentityPerTitle(int iDelta) {
    m_iIdentityPerTitle += iDelta;
    const int owner = static_cast<int>(GetOwner());
    const int type = static_cast<int>(GetType());
    Reporting::Event::Send(0xcb6c9e05u, owner, type);
}

} // namespace GameCore::Governor

namespace GameCore::Governor {

// Linux XP2 RVA 0x2a36b30
Instance::Instance()
    : m_iGovernorID(-1),
      m_eGovernorType(static_cast<GameCore::GovernorTypes>(-1)),
      m_sGovernorName(),
      m_AssignedCityID(),
      m_eOwningPlayer(static_cast<GameCore::PlayerTypes>(-1)),
      m_iTurnsOnSite(0),
      m_iCulturalPressure(0),
      m_iDomesticIdentityPressure(0),
      m_iForeignIdentityPressure(0),
      m_iDomesticIdentityPressureOncePerCity(0),
      m_iForeignIdentityPressureOncePerCity(0),
      m_bIsEstablished(false),
      m_EstablishedCities(eastl::allocator("EASTL map")),
      m_abPromotionsEarned(),
      m_bGovernCityState(false),
      m_iNeutralizedTurns(0),
      m_iNeutralizedIndefinitely(0),
      m_iIdentityPerTitle(0),
      m_iAlliancePoints(0),
      m_bAssignToMajor(false),
      m_aGrievanceScore(),
      m_iIgnoreIdentityPressure(0),
      m_iFeatureNoImprovementAppealModifier(0),
      m_iPreventStructuralDamage(0),
      m_iResourcePowerProvidedChange(0),
      m_iFaithPurchaseDistricts(0),
      m_iExtraHeal(0) {
    Initialize();
}

// Linux XP2 RVA 0x2a36c30
void Instance::Initialize() {
    m_abPromotionsEarned.clear();
    const uint promotionCount =
        GameCore::Definitions::GetGovernorPromotionDefinitions().GetCount();
    const bool earned = false;
    m_abPromotionsEarned.resize(promotionCount, earned);
    m_uiPromotionArraySize = m_abPromotionsEarned.size();
    m_aGrievanceScore.clear();
}

// Linux XP2 RVA 0x2a36cf0
const GameCore::City::Instance* Instance::GetAssignedCity() const {
    if (m_AssignedCityID.GetOwner() != static_cast<GameCore::PlayerTypes>(-1)) {
        const auto& player = GameCore::Context::Globals::GetPlayer(m_AssignedCityID.GetOwner());
        return player.GetCities().Find(m_AssignedCityID.GetID());
    }
    return nullptr;
}

// Linux XP2 RVA 0x2a36d50
GameCore::City::Instance* Instance::EditAssignedCity() {
    if (m_AssignedCityID.GetOwner() != static_cast<GameCore::PlayerTypes>(-1)) {
        auto& player = GameCore::Context::Globals::GetPlayer(m_AssignedCityID.GetOwner());
        return player.GetCities().Find(m_AssignedCityID.GetID());
    }
    return nullptr;
}

// Linux XP2 RVA 0x2a36db0
const int Instance::GetIdentityPressure() const {
    return m_iCulturalPressure + GetIdentityPerTitle() * GetNumTitles();
}

// Linux XP2 RVA 0x2a36de0
const int Instance::GetNumTitles() const {
    int titles = 0;
    for (size_t index = 0; index < m_abPromotionsEarned.size(); ++index)
        titles += m_abPromotionsEarned[index];
    return titles;
}

// Linux XP2 RVA 0x2a36e30
void Instance::SetEstablished(bool established) {
    if (m_bIsEstablished == established)
        return;
    m_bIsEstablished = established;
    GameCore::Game::Instance* pGame = GameCore::Context::Globals::GetGame();
    if (!established)
        return;

    const GameCore::City::Instance* pkCity = GetAssignedCity();
    if (!pkCity)
        return;

    auto& governorEstablishedEvent = pGame->GetSignals().OnGovernorEstablished;
    governorEstablishedEvent.Dispatch(this, pkCity);
    const char* sCityName = pkCity->GetName();

    GameCore::Reporting::Event::Send(0xdb0807b6u,
                                     pkCity->GetComponentID(),
                                     static_cast<int>(GetOwner()),
                                     static_cast<int>(GetType()));

    Localization::String szMessage = Localization::Lookup(
        "LOC_NOTIFICATION_GOVERNOR_ESTABLISHED_IN_CITY_MESSAGE");
    szMessage << Localization::Lookup(sCityName);

    Localization::String szSummary = Localization::Lookup(
        "LOC_NOTIFICATION_GOVERNOR_ESTABLISHED_IN_CITY_SUMMARY");
    szSummary << Localization::Lookup(GetName().c_str());
    szSummary << Localization::Lookup(sCityName);

    GameCore::Reporting::Notification::Send(
        GetOwner(), 0x348a9494u,
        GetAssignedCity()->GetLocation(), szMessage, szSummary);

    auto& kPlayer = GameCore::Context::Globals::GetPlayer(m_eOwningPlayer);
    auto& kPlayerGovernors = GameCore::Player::Governors::Edit(kPlayer);
    kPlayerGovernors.HandleLogging(String::Basic("Governor Established"), this,
                                   nullptr);
}

// Linux XP2 RVA 0x2a370f0
const int Instance::GetTurnsOnSite(const GameCore::Player::CityID cityID) const {
    if (!cityID.IsValid())
        return 0;
    const auto it = m_EstablishedCities.find(cityID);
    const auto end = m_EstablishedCities.end();
    if (it == end)
        return 0;
    return it->second;
}

// Linux XP2 RVA 0x2a37160
void Instance::EditTurnsOnSite(const GameCore::Player::CityID cityID, int delta) {
    const GameCore::Player::Instance& kPlayer =
        GameCore::Context::Globals::GetPlayer(m_eOwningPlayer);
    const GameCore::Player::Governors& kPlayerGovernors =
        GameCore::Player::Governors::Get(kPlayer);

    bool bCityFound = false;
    auto itr = m_EstablishedCities.begin();
    while (itr != m_EstablishedCities.end()) {
        if (itr->first == cityID && cityID.IsValid()) {
            bCityFound = true;
            if (!IsEstablished()) {
                itr->second += delta;
                if (itr->second >= kPlayerGovernors.GetTurnsToEstablish(
                                       GameCore::HashID(
                                           GetDefinition()->GetGovernorTypeHash())))
                    SetEstablished(true);
            }
        } else if (itr->second > 0) {
            itr->second -= delta;
        } else {
            itr = m_EstablishedCities.erase(itr);
            continue;
        }
        ++itr;
    }

    if (!bCityFound)
        m_EstablishedCities[cityID] += delta;
}

// Linux XP2 RVA 0x2a37320
GameCore::Definition::GovernorReference Instance::GetDefinition() const {
    const auto governorType = GetType();
    const auto& definitions = GameCore::Definitions::GetGovernorDefinitions();
    return definitions.At(static_cast<uint32_t>(governorType));
}

// Linux XP2 RVA 0x2a373d0
const bool Instance::HasPromotion(GameCore::GovernorPromotionTypes promotion) const {
    return m_abPromotionsEarned[static_cast<size_t>(promotion)];
}

// Linux XP2 RVA 0x2a373f0
void Instance::ChangeNeutralizedTurns(int delta) {
    m_iNeutralizedTurns += delta;
    GameCore::Reporting::Event::Send(0xcb6c9e05u,
                                     static_cast<int>(GetOwner()),
                                     static_cast<int>(GetType()));
}

// Linux XP2 RVA 0x2a37470
void Instance::EditIdentityPressure(int delta) {
    m_iCulturalPressure += delta;
    GameCore::Reporting::Event::Send(0xcb6c9e05u,
                                     static_cast<int>(GetOwner()),
                                     static_cast<int>(GetType()));
}

// Linux XP2 RVA 0x2a374b0
void Instance::EditIdentityPressureDomestic(int delta) {
    m_iDomesticIdentityPressure += delta;
    GameCore::Reporting::Event::Send(0xcb6c9e05u,
                                     static_cast<int>(GetOwner()),
                                     static_cast<int>(GetType()));
}

// Linux XP2 RVA 0x2a374f0
void Instance::EditIdentityPressureForeign(int delta) {
    m_iForeignIdentityPressure += delta;
    GameCore::Reporting::Event::Send(0xcb6c9e05u,
                                     static_cast<int>(GetOwner()),
                                     static_cast<int>(GetType()));
}

// Linux XP2 RVA 0x2a376b0
int Instance::GetModifiedGrievancePointsCalculated() const {
    int total = 0;
    auto it = m_aGrievanceScore.begin();
    const auto end = m_aGrievanceScore.end();
    for (; it != end; ++it) {
        if (GameCore::Context::Globals::GetGame()->GetCurrentGameTurn() % it->m_iTurns == 0)
            total += it->m_iScore;
    }
    return total;
}

} // namespace GameCore::Governor

namespace GameCore::Governor {
Instance::~Instance() = default;
}

namespace GameCore::Governor {

const int Instance::GetNeutralizedTurns() const {
    auto& player = GameCore::Context::Globals::GetPlayer(m_eOwningPlayer);
    const auto& governors = GameCore::Player::Governors::Edit(player);
    if (m_iNeutralizedTurns > 0)
        return m_iNeutralizedTurns;
    return governors.GetNeutralizedIndefinitely() ? 99 : 0;
}

} // namespace GameCore::Governor
