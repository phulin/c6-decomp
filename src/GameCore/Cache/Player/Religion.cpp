#include "GameCore/Optional.inl"
#include "GameCore/Player/ComponentID.inl"
#include "FixedPointT.inl"
#include "GameCore/Cache/Player/Religion.hpp"
#include "GameCore/Cache/Player/Instance.hpp"
#include "GameCore/Cache/PlayerReligion/EventStream/Entry.hpp"
#include "GameCore/Player/CityID.hpp"
#include "GameCore/Player/Religion.hpp"
#include "Localization/String.hpp"
#include "au/GameCore/Cache/Player/Religion.cpp.h"

// Linux XP2 RVA 0x27e5780
void GameCore::Cache::Player::Religion::Uninitialize() {
}

namespace GameCore::Cache::Player {

// Linux XP2 RVA 0x27e55e0
Religion::Religion(GameCore::Cache::Player::Instance * pkPlayer)
    : m_pkPlayer(pkPlayer), m_FaithYield(true, 0, 0) {}

// Linux XP2 RVA 0x27e5880
void Religion::Update(const GameCore::Cache::PlayerReligion::EventStream::Entry & kEventData, bool) {
    m_Variants = kEventData.m_kVariants;
    m_FaithYield = kEventData.m_FaithYield;
}

// Linux XP2 RVA 0x27e5920
GameCore::ReligionTypes Religion::GetReligionTypeCreated() const {
    return m_Variants.m_eReligion;
}

// Linux XP2 RVA 0x27e5930
GameCore::BeliefTypes Religion::GetPantheon() const {
    return m_Variants.m_ePantheonBelief;
}

// Linux XP2 RVA 0x27e5940
bool Religion::CanCreatePantheon() const {
    return m_Variants.m_bCanCreatePantheon;
}

// Linux XP2 RVA 0x27e5950
bool Religion::HasReligiousFoundingUnit() const {
    return m_Variants.m_bHasReligiousFoundingUnit;
}

// Linux XP2 RVA 0x27e5960
bool Religion::HasLaunchedInquisition() const {
    return m_Variants.m_bHasLaunchedInquisition;
}

// Linux XP2 RVA 0x27e5970
GameCore::ReligionTypes Religion::GetReligionInMajorityOfCities() const {
    return m_Variants.m_eReligionMajorityOfCities;
}

// Linux XP2 RVA 0x27e5980
int Religion::GetNumBeliefsEarned() const {
    return m_Variants.m_iGetNumBeliefsEarned;
}

// Linux XP2 RVA 0x27e5990
GameCore::Player::CityID Religion::GetHolyCityID() const {
    return m_Variants.m_iHolyCityID;
}

} // namespace GameCore::Cache::Player

namespace GameCore::Cache::Player {


} // namespace GameCore::Cache::Player

namespace GameCore::Cache::Player {

// Linux XP2 RVA 0x27e58c0
GameCore::FixedPoint Religion::GetFaithYield() const {
    return m_FaithYield.Value();
}

// Linux XP2 RVA 0x27e5900
GameCore::FixedPoint Religion::GetFaithBalance() const {
    return m_Variants.m_xFaithBalance;
}

} // namespace GameCore::Cache::Player

namespace GameCore::Cache::Player {
Religion::~Religion() = default;
}

namespace GameCore::Cache::Player {

// Linux XP2 RVA 0x27e58e0
std::string Religion::GetFaithYieldToolTip() const {
    return m_FaithYield.GenerateToolTip();
}

} // namespace GameCore::Cache::Player
