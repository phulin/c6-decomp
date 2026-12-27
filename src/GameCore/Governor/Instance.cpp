#include "GameCore/Governor/GrievanceScores.inl"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Reporting/Event/Type.inl"
#include "GameCore/City/IInstance.hpp"
#include "GameCore/Governor/InstanceEstablished.inl"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.hpp"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/Governor.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/Instance.inl"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/HashID.hpp"
#include "GameCore/Governor/Instance.inl"
#include "GameCore/Message/Signal.inl"
#include "GameCore/Player/Cities.hpp"
#include "GameCore/Player/ComponentID.inl"
#include "GameCore/Player/Governors.hpp"
#include "GameCore/Player/GovernorID.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Instance.inl"
#include "GameCore/Reporting/Notification/Functions.hpp"
#include "GameCore/Reporting/Notification/Type.inl"
#include "Localization/Functions.hpp"
#include "Localization/String.hpp"
#include "String/Functions.hpp"
#include "String/BasicT.inl"
#include "Types/Vector.inl"
#include "au/GameCore/Governor/Instance.cpp.h"































namespace GameCore::Governor {































// Linux XP2 RVA 0x2a37ca0
const int Instance::GetIdentityPerTitle() const {
    return m_iIdentityPerTitle;
}










// Linux XP2 RVA 0x2a375f0
void Instance::AddModifiedGrievancePoints(int iDelta, int iTurns) {
    const GrievenceScoreModifier entry{iDelta, iTurns};
    m_aGrievanceScore.push_back(entry);
}

// Linux XP2 RVA 0x2a37610
void Instance::RemoveModifiedGrievancePoints(int iDelta, int iTurns) {
    Detail::RemoveGrievances(m_aGrievanceScore, iDelta, iTurns);
}

// Linux XP2 RVA 0x2a36cc0
void Instance::Uninitialize() {
    m_EstablishedCities.clear();
    m_abPromotionsEarned.clear();
    m_aGrievanceScore.clear();
}

// Linux XP2 RVA 0x2a375b0
void Instance::ChangeIdentityPerTitle(int iDelta) {
    m_iIdentityPerTitle += iDelta;
    Reporting::Event::Type event(0xcb6c9e05u);
    const int owner = static_cast<int>(GetOwner());
    const int type = static_cast<int>(GetType());
    Reporting::Event::Send(event, owner, type);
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

// Linux XP2 RVA 0x2a36c90
Instance::~Instance() = default;

// Linux XP2 RVA 0x2a36cf0
const GameCore::City::Instance* Instance::GetAssignedCity() const {
    if (m_AssignedCityID.GetOwner() == static_cast<GameCore::PlayerTypes>(-1))
        return nullptr;
    const auto& player = GameCore::Context::Globals::GetPlayer(m_AssignedCityID.GetOwner());
    return player.GetCities().Find(m_AssignedCityID.GetID());
}

// Linux XP2 RVA 0x2a36d50
GameCore::City::Instance* Instance::EditAssignedCity() {
    if (m_AssignedCityID.GetOwner() == static_cast<GameCore::PlayerTypes>(-1))
        return nullptr;
    auto& player = GameCore::Context::Globals::GetPlayer(m_AssignedCityID.GetOwner());
    return player.GetCities().Find(m_AssignedCityID.GetID());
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
        GetOwner(), GameCore::Reporting::Notification::Type(0x348a9494u),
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
                const int turnsOnSite = itr->second;
                if (turnsOnSite >= kPlayerGovernors.GetTurnsToEstablish(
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

// Linux XP2 RVA 0x2a37340
void Instance::ResetTurnsOnSite(const GameCore::Player::CityID cityID) {
    if (!cityID.IsValid())
        return;
    auto it = m_EstablishedCities.find(cityID);
    const auto end = m_EstablishedCities.end();
    if (it == end)
        m_EstablishedCities[cityID] = 0;
    it->second = 0;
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

// Linux XP2 RVA 0x2a37530
void Instance::EditIdentityPressureDomesticOncePerCity(int delta) {
    m_iDomesticIdentityPressureOncePerCity += delta;
    GameCore::Reporting::Event::Send(0xcb6c9e05u,
                                     static_cast<int>(GetOwner()),
                                     static_cast<int>(GetType()));
}

// Linux XP2 RVA 0x2a37570
void Instance::EditIdentityPressureForeignOncePerCity(int delta) {
    m_iForeignIdentityPressureOncePerCity += delta;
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
