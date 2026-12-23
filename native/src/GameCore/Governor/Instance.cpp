#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Reporting/Event/Type.inl"
#include "GameCore/City/IInstance.hpp"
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
#include "GameCore/Governor/Instance.hpp"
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
#include "Types/Vector.inl"

// Linux XP2 RVA 0x2b0d770
void GameCore::Governor::Instance::SetID(int value) { this->m_iGovernorID = value; }

// Linux XP2 RVA 0x2b0d790
void GameCore::Governor::Instance::SetType(GameCore::GovernorTypes value) { this->m_eGovernorType = value; }

// Linux XP2 RVA 0x2b0d780
void GameCore::Governor::Instance::SetOwner(GameCore::PlayerTypes value) { this->m_eOwningPlayer = value; }

// Linux XP2 RVA 0x2b0d7b0
void GameCore::Governor::Instance::SetGovernCityState(bool value) { this->m_bGovernCityState = value; }

// Linux XP2 RVA 0x2b0d830
void GameCore::Governor::Instance::SetAssignToMajorCiv(bool value) { this->m_bAssignToMajor = value; }

// Linux XP2 RVA 0x242bbe0
void GameCore::Governor::Instance::ChangeAlliancePoints(int value) { this->m_iAlliancePoints += value; }

// Linux XP2 RVA 0x242bf00
void GameCore::Governor::Instance::ChangeIgnoreIdentityPressure(int value) { this->m_iIgnoreIdentityPressure += value; }

// Linux XP2 RVA 0x2bd3e30
int GameCore::Governor::Instance::GetFeatureNoImprovementAppealModifier() const { return m_iFeatureNoImprovementAppealModifier; }

// Linux XP2 RVA 0x242b720
void GameCore::Governor::Instance::ChangeFeatureNoImprovementAppealModifier(int value) { this->m_iFeatureNoImprovementAppealModifier += value; }

// Linux XP2 RVA 0x242cb10
void GameCore::Governor::Instance::ChangePreventStructuralDamage(int value) { this->m_iPreventStructuralDamage += value; }

// Linux XP2 RVA 0x2b74f40
int GameCore::Governor::Instance::GetResourcePowerProvidedChange() const { return m_iResourcePowerProvidedChange; }

// Linux XP2 RVA 0x242b250
void GameCore::Governor::Instance::ChangeResourcePowerProvidedChange(int value) { this->m_iResourcePowerProvidedChange += value; }

// Linux XP2 RVA 0x242b230
void GameCore::Governor::Instance::ChangeFaithPurchaseDistricts(int value) { this->m_iFaithPurchaseDistricts += value; }

// Linux XP2 RVA 0x2bf56b0
int GameCore::Governor::Instance::GetExtraHeal() const { return m_iExtraHeal; }

// Linux XP2 RVA 0x242b700
void GameCore::Governor::Instance::ChangeExtraHeal(int value) { this->m_iExtraHeal += value; }

namespace GameCore::Governor {

// Linux XP2 RVA 0x276d070
const int Instance::GetID() const {
    return m_iGovernorID;
}

// Linux XP2 RVA 0x211e0d0
const GameCore::GovernorTypes Instance::GetType() const {
    return m_eGovernorType;
}

// Linux XP2 RVA 0x242fdd0
const ::String::Basic Instance::GetName() const {
    return m_sGovernorName;
}

// Linux XP2 RVA 0x2b0d7a0
void Instance::SetName(::String::Basic sName) {
    m_sGovernorName = sName;
}

// Linux XP2 RVA 0x21d71f0
const GameCore::Player::CityID Instance::GetAssignedCityID() const {
    return m_AssignedCityID;
}

// Linux XP2 RVA 0x2b0da10
void Instance::SetAssignedCityID(GameCore::Player::CityID cityID) {
    m_AssignedCityID = cityID;
}

// Linux XP2 RVA 0x24294d0
const GameCore::PlayerTypes Instance::GetOwner() const {
    return m_eOwningPlayer;
}

// Linux XP2 RVA 0x242fd90
const GameCore::Player::GovernorID Instance::GetComponentID() const {
    return Player::GovernorID(m_eOwningPlayer, m_iGovernorID);
}

// Linux XP2 RVA 0x2429930
const bool Instance::IsEstablished() const {
    return m_bIsEstablished;
}

// Linux XP2 RVA 0x276d080
const bool Instance::IsGovernCityState() const {
    return m_bGovernCityState;
}

// Linux XP2 RVA 0x276d090
const bool Instance::CanAssignToMajorCiv() const {
    return m_bAssignToMajor;
}

// Linux XP2 RVA 0x2b0d960
void Instance::SetPromotion(GameCore::GovernorPromotionTypes ePromotion) {
    m_abPromotionsEarned[static_cast<int>(ePromotion)] = true;
}

// Linux XP2 RVA 0x2879490
const int Instance::GetIdentityPressureDomestic() const {
    return m_iDomesticIdentityPressure;
}

// Linux XP2 RVA 0x28794a0
const int Instance::GetIdentityPressureForeign() const {
    return m_iForeignIdentityPressure;
}

// Linux XP2 RVA 0x2879470
const int Instance::GetIdentityPressureDomesticOncePerCity() const {
    return m_iDomesticIdentityPressureOncePerCity;
}

// Linux XP2 RVA 0x2879480
const int Instance::GetIdentityPressureForeignOncePerCity() const {
    return m_iForeignIdentityPressureOncePerCity;
}

// Linux XP2 RVA 0x29887d0
const int Instance::GetAlliancePoints() const {
    return m_iAlliancePoints;
}

// Linux XP2 RVA 0x2a37ca0
const int Instance::GetIdentityPerTitle() const {
    return m_iIdentityPerTitle;
}


// Linux XP2 RVA 0x2879160
bool Instance::GetIgnoreIdentityPressure() const {
    return m_iIgnoreIdentityPressure > 0;
}

// Linux XP2 RVA 0x2a137d0
bool Instance::GetPreventStructuralDamage() const {
    return m_iPreventStructuralDamage > 0;
}

// Linux XP2 RVA 0x2705c60
bool Instance::GetCanFaithPurchaseDistricts() const {
    return m_iFaithPurchaseDistricts > 0;
}

// Linux XP2 RVA 0x2b0da20
void Instance::ClearAssignedCityID() {
    m_AssignedCityID.Reset();
}

// Linux XP2 RVA 0x2a375f0
void Instance::AddModifiedGrievancePoints(int iDelta, int iTurns) {
    const GrievenceScoreModifier entry{iDelta, iTurns};
    m_aGrievanceScore.push_back(entry);
}

// Linux XP2 RVA 0x2a37610
void Instance::RemoveModifiedGrievancePoints(int iDelta, int iTurns) {
    auto original = m_aGrievanceScore;
    m_aGrievanceScore.clear();
    for (const auto& entry : original) {
        if (entry.m_iScore != iDelta || entry.m_iTurns != iTurns)
            m_aGrievanceScore.push_back(entry);
    }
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

    GameCore::Reporting::Event::Type event(0xdb0807b6u);
    GameCore::Reporting::Event::Send(event, pkCity->GetComponentID(),
                                     static_cast<int>(GetOwner()),
                                     static_cast<int>(GetType()));

    Localization::String szMessage = Localization::Lookup(
        "LOC_NOTIFICATION_GOVERNOR_ESTABLISHED_IN_CITY_MESSAGE");
    szMessage << Localization::Lookup(sCityName);

    Localization::String szSummary = Localization::Lookup(
        "LOC_NOTIFICATION_GOVERNOR_ESTABLISHED_IN_CITY_SUMMARY");
    {
        const auto governorName = GetName();
        szSummary << Localization::Lookup(governorName.c_str());
    }
    szSummary << Localization::Lookup(sCityName);

    const auto owner = GetOwner();
    GameCore::Reporting::Notification::Type notificationType(0x348a9494u);
    GameCore::Reporting::Notification::Send(owner, notificationType,
                                             GetAssignedCity()->GetLocation(), szMessage,
                                             szSummary);

    auto& kPlayer = GameCore::Context::Globals::GetPlayer(m_eOwningPlayer);
    auto& kPlayerGovernors = GameCore::Player::Governors::Edit(kPlayer);
    kPlayerGovernors.HandleLogging(String::Basic("Governor Established"), this,
                                   const_cast<GameCore::City::Instance*>(pkCity));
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
            if (IsEstablished()) {
                bCityFound = true;
                itr->second -= delta;
            } else {
                itr->second += delta;
                bCityFound = true;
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
    GameCore::Reporting::Event::Send(GameCore::Reporting::Event::Type(0xcb6c9e05u),
                                     static_cast<int>(GetOwner()),
                                     static_cast<int>(GetType()));
}

// Linux XP2 RVA 0x2a37430
const int Instance::GetNeutralizedTurns() const {
    auto& player = GameCore::Context::Globals::GetPlayer(m_eOwningPlayer);
    const auto& governors = GameCore::Player::Governors::Edit(player);
    if (m_iNeutralizedTurns > 0)
        return m_iNeutralizedTurns;
    return governors.GetNeutralizedIndefinitely() ? 99 : 0;
}

// Linux XP2 RVA 0x2a37470
void Instance::EditIdentityPressure(int delta) {
    m_iCulturalPressure += delta;
    GameCore::Reporting::Event::Send(GameCore::Reporting::Event::Type(0xcb6c9e05u),
                                     static_cast<int>(GetOwner()),
                                     static_cast<int>(GetType()));
}

// Linux XP2 RVA 0x2a374b0
void Instance::EditIdentityPressureDomestic(int delta) {
    m_iDomesticIdentityPressure += delta;
    GameCore::Reporting::Event::Send(GameCore::Reporting::Event::Type(0xcb6c9e05u),
                                     static_cast<int>(GetOwner()),
                                     static_cast<int>(GetType()));
}

// Linux XP2 RVA 0x2a374f0
void Instance::EditIdentityPressureForeign(int delta) {
    m_iForeignIdentityPressure += delta;
    GameCore::Reporting::Event::Send(GameCore::Reporting::Event::Type(0xcb6c9e05u),
                                     static_cast<int>(GetOwner()),
                                     static_cast<int>(GetType()));
}

// Linux XP2 RVA 0x2a37530
void Instance::EditIdentityPressureDomesticOncePerCity(int delta) {
    m_iDomesticIdentityPressureOncePerCity += delta;
    GameCore::Reporting::Event::Send(GameCore::Reporting::Event::Type(0xcb6c9e05u),
                                     static_cast<int>(GetOwner()),
                                     static_cast<int>(GetType()));
}

// Linux XP2 RVA 0x2a37570
void Instance::EditIdentityPressureForeignOncePerCity(int delta) {
    m_iForeignIdentityPressureOncePerCity += delta;
    GameCore::Reporting::Event::Send(GameCore::Reporting::Event::Type(0xcb6c9e05u),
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
