#include "GameCore/Types/Functions.hpp"
#include "GameCore/Game/GlobalParameters.hpp"
#include "GameCore/Game/Fallout/Manager.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/City/Districts.hpp"
#include "AutoVariableString.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Player/Districts.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/PlotCoord.hpp"

namespace GameCore::City {

// Linux XP2 RVA 0x2884cb0
Districts::~Districts() { DestroyAll(); }

// Linux XP2 RVA 0x2884c70
Districts::Districts() : m_pCity(nullptr) {}

// Linux XP2 RVA 0x2884d90
void Districts::Initialize(GameCore::City::Instance * pCity) {
    m_pCity = pCity;
    m_iExtraDistricts = 0;
    InitializeLists();
}

// Linux XP2 RVA 0x2884c20
void Districts::InitializeLists() {
    Definitions::GetDistrictDefinitions().GetCount();
}

// Linux XP2 RVA 0x2886de0
const GameCore::City::Instance & Districts::GetCity() const {
    return *m_pCity;
}

// Linux XP2 RVA 0x2886e90
GameCore::City::Instance & Districts::EditCity() {
    return *m_pCity;
}

// Linux XP2 RVA 0x285fa70
Districts::DistrictIDList::const_iterator Districts::Begin() const {
    return m_kDistricts.begin();
}

// Linux XP2 RVA 0x285fa80
Districts::DistrictIDList::const_iterator Districts::End() const {
    return m_kDistricts.end();
}

// Linux XP2 RVA 0x200dd00
Districts::DistrictIDList::const_iterator Districts::begin() const {
    return m_kDistricts.begin();
}

// Linux XP2 RVA 0x200dd10
Districts::DistrictIDList::const_iterator Districts::end() const {
    return m_kDistricts.end();
}

// Linux XP2 RVA 0x2429840
uint Districts::size() const {
    return m_kDistricts.size();
}

// Linux XP2 RVA 0x1fe56c0
const GameCore::City::Districts::DistrictIDList & Districts::GetList() const {
    return m_kDistricts;
}

// Linux XP2 RVA 0x285fd20
int Districts::GetExtraDistricts() const {
    return m_iExtraDistricts;
}

// Linux XP2 RVA 0x24200d0
void Districts::ChangeExtraDistricts(int iDelta) {
    m_iExtraDistricts += iDelta;
}

// Linux XP2 RVA 0x2884dd0
const GameCore::Player::Instance & Districts::GetPlayer() const {
    return Player::Manager::Get().GetPlayer(GetCity().GetOwner());
}

// Linux XP2 RVA 0x2884c30
GameCore::Player::Instance & Districts::EditPlayer() {
    return Player::Manager::Edit().EditPlayer(GetCity().GetOwner());
}

// Linux XP2 RVA 0x28850e0
void Districts::RemoveDistrict(GameCore::DistrictTypes eDistrictType) {
    RemoveDistrict(EditDistrict(eDistrictType));
}

// Linux XP2 RVA 0x28852c0
GameCore::District::Instance * Districts::Find(GameCore::IDType id) const {
    return GetOwnerDistricts().Find(id);
}

// Linux XP2 RVA 0x2885930
bool Districts::IsComplete(const GameCore::District::Instance * pkDistrict) const {
    return pkDistrict && pkDistrict->IsComplete();
}

// Linux XP2 RVA 0x2885980
bool Districts::IsPillaged(const GameCore::District::Instance * pkDistrict) const {
    return pkDistrict && pkDistrict->IsPillaged();
}

// Linux XP2 RVA 0x2886100
bool Districts::HasPrereqDistrict(GameCore::DistrictTypes eDistrictType) const {
    return GetPrereqDistrictPlotID(eDistrictType) != -1;
}

// Linux XP2 RVA 0x28863c0
const GameCore::District::Instance * Districts::GetDistrictByID(GameCore::Player::ComponentID::IDType id) const {
    return GetOwnerDistricts().Find(id);
}

// Linux XP2 RVA 0x28863e0
GameCore::District::Instance * Districts::EditDistrictByID(GameCore::Player::ComponentID::IDType id) {
    return EditOwnerDistricts().Find(id);
}

// Linux XP2 RVA 0x28852e0
const GameCore::Player::Districts & Districts::GetOwnerDistricts() const {
    return GetPlayer().GetDistricts();
}

// Linux XP2 RVA 0x2884ed0
GameCore::Player::Districts & Districts::EditOwnerDistricts() {
    return EditPlayer().EditDistricts();
}

// Linux XP2 RVA 0x2885620
int Districts::GetNumAllowedDistricts() const {
    const int required = Context::Globals::GetParameters()->DISTRICT_POPULATION_REQUIRED_PER();
    if (required <= 0) return 1;
    return (required + GetCity().GetPopulation() - 1) / required + m_iExtraDistricts;
}

// Linux XP2 RVA 0x2885870
bool Districts::IsComplete(GameCore::DistrictTypes eDistrictType, GameCore::PlotCoord kLocation) const {
    if (GameCore::Types::GetIndex(eDistrictType) == DistrictTypes::NO_DISTRICT) return false;
    const auto* district = GetDistrictAt(kLocation);
    return district && district->IsComplete();
}

// Linux XP2 RVA 0x2885940
bool Districts::IsPillaged(GameCore::DistrictTypes eDistrictType, GameCore::PlotCoord kLocation) const {
    if (GameCore::Types::GetIndex(eDistrictType) == DistrictTypes::NO_DISTRICT) return false;
    const auto* district = GetDistrictAt(kLocation);
    return district && IsPillaged(district);
}

// Linux XP2 RVA 0x2886000
bool Districts::IsContaminated(const GameCore::District::Instance * pkDistrict) const {
    return pkDistrict && Game::Fallout::Manager::Get().GetFalloutTurnsRemaining(
        pkDistrict->GetPlot()->GetIndex()) > 0;
}

// Linux XP2 RVA 0x28861c0
bool Districts::HasPrereqDistrictAt(GameCore::DistrictTypes eDistrictType, const GameCore::PlotCoord & kLocation) const {
    return HasPrereqDistrictAt(eDistrictType, Context::Globals::GetMap()->GetPlotIndex(kLocation));
}

} // namespace GameCore::City
