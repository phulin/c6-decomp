#include "GameCore/City/Districts.hpp"
#include "GameCore/ParentPtr.inl"

namespace GameCore::City {

// Linux XP2 RVA 0x2886de0
const GameCore::City::Instance & Districts::GetCity() const {
    return *m_pCity;
}

// Linux XP2 RVA 0x2886e90
GameCore::City::Instance & Districts::EditCity() {
    return *m_pCity;
}

} // namespace GameCore::City

#include "Types/Vector.inl"
#include "GameCore/City/CManager.hpp"
#include "GameCore/Map/Plot/CityAttributes.hpp"
#include "GameCore/Definition/Utility.hpp"
#include "GameCore/Rules/Movement/Functions.hpp"
#include "GameCore/Rules/Movement/Instance.hpp"
#include "GameCore/Rules/Districts/Functions.hpp"
#include "GameCore/Rules/Districts/Instance.hpp"
#include "GameCore/Types/Functions.hpp"
#include "GameCore/Game/GlobalParameters.hpp"
#include "GameCore/Game/Fallout/Manager.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "AutoVariableString.hpp"
#include "GameCore/City/Instance.inl"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Player/Districts.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/District_XP2.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Reporting/Event/Type.inl"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Reporting/Notification/Type.inl"
#include "GameCore/Reporting/Notification/Functions.hpp"
#include "GameCore/Rules/Appeal/Functions.hpp"
#include "GameCore/Rules/Appeal/Instance.hpp"
#include "GameCore/Player/DistrictID.hpp"
#include "GameCore/Player/Signals.hpp"
#include "Localization/Functions.hpp"

namespace GameCore::City {

// Linux XP2 RVA 0x2884cb0
Districts::~Districts() { DestroyAll(); }

// Linux XP2 RVA 0x2884c70
Districts::Districts() : m_pCity(nullptr) {}

// Linux XP2 RVA 0x28b0180
Districts& Districts::operator=(Districts&& other) {
    m_pCity = other.m_pCity;
    m_kDistricts.operator=(std::move(other.m_kDistricts));
    m_iExtraDistricts = other.m_iExtraDistricts;
    return *this;
}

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
    if (pkDistrict) {
        const int turnsRemaining = Game::Fallout::Manager::Get().GetFalloutTurnsRemaining(
            pkDistrict->GetPlot()->GetIndex());
        if (turnsRemaining > 0) return true;
    }
    return false;
}

// Linux XP2 RVA 0x28861c0
bool Districts::HasPrereqDistrictAt(GameCore::DistrictTypes eDistrictType, const GameCore::PlotCoord & kLocation) const {
    return HasPrereqDistrictAt(eDistrictType, Context::Globals::GetMap()->GetPlotIndex(kLocation));
}

} // namespace GameCore::City

namespace GameCore::City {

// Linux XP2 RVA 0x2884f30
void Districts::Destroy(GameCore::District::Instance * pkDistrict) {
    if (!pkDistrict) return;

    pkDistrict->MarkForDelete();
    Reporting::Event::Send(Reporting::Event::Type(0xfdf12323u), pkDistrict->GetComponentID(),
        pkDistrict->GetLocation(), 0, 0);

    auto& player = EditPlayer();
    if (!Context::Globals::IsShuttingDown()) {
        player.GetSignals().OnDistrictDestroyed.Dispatch(pkDistrict);
        if (auto* game = Context::Globals::GetGame())
            game->GetSignals().OnDistrictDestroyed.Dispatch(pkDistrict);
    }

    CManager::EditAttributes(pkDistrict->GetLocation()).SetDistrict(0xffffffffu);

    const auto* districtXP2 = Definitions::GetDistrict_XP2Definitions().Find(pkDistrict->GetTypeHash());
    if (districtXP2 && districtXP2->IsCanal()) {
        auto* plot = Context::Globals::EditMap()->EditPlot(pkDistrict->GetLocation());
        if (plot->HasCityAttributes())
            plot->EditCityAttributes().SetDomainValid(GameCore::DomainMask::DOMAIN_MASK_SEA, false);
    }

    const auto id = pkDistrict->GetID();
    for (auto it = m_kDistricts.begin(); it != m_kDistricts.end(); ++it) {
        if (*it == id) {
            m_kDistricts.erase(it);
            break;
        }
    }

    pkDistrict->GetType();
    player.EditDistricts().Destroy(pkDistrict);
}

// Linux XP2 RVA 0x2885c00
void Districts::SetPillaged(GameCore::District::Instance * pkDistrict, bool bPillaged,
    GameCore::PlayerTypes ePillagingPlayerForNotification, GameCore::CityTransferTypes eByCityTransferType) {
    if (!pkDistrict) return;

    const auto districtType = pkDistrict->GetType();
    pkDistrict->SetPillaged(bPillaged);

    const auto* district = Definitions::GetDistrictDefinitions().Find(static_cast<uint>(districtType));
    const auto* districtXP2 = district
        ? Definitions::GetDistrict_XP2Definitions().Find(district->GetDistrictTypeHash())
        : nullptr;
    const bool isCanal = districtXP2 && districtXP2->IsCanal();

    const int percent = EditCity().EditBuildQueue().OnDistrictPillagedStateChanged(pkDistrict);
    if (bPillaged) {
        if (isCanal) {
            Context::Globals::EditMap()->EditPlot(pkDistrict->GetLocation())
                ->EditCityAttributes().SetDomainValid(GameCore::DomainMask::DOMAIN_MASK_SEA, false);
        }

        if (Context::Globals::GetGame() && eByCityTransferType == GameCore::CityTransferTypes(-1))
            Context::Globals::GetGame()->GetSignals().OnDistrictPillaged.Dispatch(pkDistrict);

        if (ePillagingPlayerForNotification != GameCore::PlayerTypes::NO_PLAYER) {
            auto& player = Context::Globals::GetPlayer(ePillagingPlayerForNotification);
            const auto* notificationDistrict = Definitions::GetDistrictDefinitions().At(static_cast<uint>(districtType));
            if (notificationDistrict) {
                auto message = Localization::Lookup("LOC_NOTIFICATION_DISTRICT_PILLAGED_MESSAGE");
                auto summary = Localization::Lookup("LOC_NOTIFICATION_DISTRICT_PILLAGED_SUMMARY");
                summary << notificationDistrict->GetName();
                summary << GetCity().GetName();
                summary << player.GetCivilizationDescription();
                Reporting::Notification::Send(GetCity().GetOwner(),
                    Reporting::Notification::Type(0xcfc1e1c), pkDistrict->GetLocation(), message, summary);
            }
        }
    } else {
        if (isCanal) {
            Context::Globals::EditMap()->EditPlot(pkDistrict->GetLocation())
                ->EditCityAttributes().SetDomainValid(GameCore::DomainMask::DOMAIN_MASK_SEA, true);
        }

        Game::Fallout::Manager::GetInstance().RemoveFallout(pkDistrict->GetPlot()->GetIndex());

        if (Context::Globals::GetGame() && eByCityTransferType == GameCore::CityTransferTypes(-1))
            Context::Globals::GetGame()->GetSignals().OnDistrictRepaired.Dispatch(pkDistrict);
    }

    Reporting::Event::Send(Reporting::Event::Type(0x6d7163b0u, 0x51330671u), pkDistrict->GetComponentID(),
        pkDistrict->GetLocation(), static_cast<int>(districtType), percent);
    Rules::Appeal::Get().Update(pkDistrict->GetLocation());
}

} // namespace GameCore::City

namespace GameCore::City {

// Linux XP2 RVA 0x2884cf0
void Districts::DestroyAll() {
    if (m_pCity != nullptr) {
        auto& owner = EditOwnerDistricts();
        while (m_kDistricts.size()) {
            if (auto* district = owner.Find(m_kDistricts.back())) Destroy(district);
            else m_kDistricts.pop_back();
        }
    }
}

// Linux XP2 RVA 0x2884ee0
GameCore::District::Instance * Districts::Create(int iX, int iY, GameCore::DistrictTypes eDistrictType, bool bComplete, bool bOriginalCompletion) {
    return Create(PlotCoord(iX, iY), eDistrictType, bComplete, bOriginalCompletion);
}

// Linux XP2 RVA 0x2885b20
void Districts::SetPillaged(GameCore::DistrictTypes eDistrictType, GameCore::PlotCoord kLocation, bool bPillaged, GameCore::PlayerTypes ePillagingPlayerForNotification, GameCore::CityTransferTypes eByCityTransferType) {
    if (Types::GetIndex(eDistrictType) == DistrictTypes::NO_DISTRICT) return;
    if (auto* district = EditDistrictAt(kLocation))
        SetPillaged(district, bPillaged, ePillagingPlayerForNotification, eByCityTransferType);
}

// Linux XP2 RVA 0x28869c0
GameCore::City::Districts::MatchNextFunction Districts::GetMatchPillaged() const {
    return [this](const District::Instance* district) { return IsPillaged(district); };
}

// Linux XP2 RVA 0x28869f0
GameCore::City::Districts::MatchNextFunction Districts::GetMatchContaminated() const {
    return [this](const District::Instance* district) { return IsContaminated(district); };
}

// Linux XP2 RVA 0x2886a20
GameCore::City::Districts::MatchNextFunction Districts::GetMatchOccupiedByEnemy() const {
    return [this](const District::Instance* district) { return IsOccupiedByEnemy(district); };
}

// Linux XP2 RVA 0x28864a0
const GameCore::District::Instance * Districts::GetNext(GameCore::City::Districts::MatchNextFunction kFunc, uint uiWantIndex) const {
    const auto& owner = Player::Manager::GetInstance().GetPlayer(GetCity().GetOwner()).GetDistricts();
    const GameCore::District::Instance* result = nullptr;
    uint matched = 0;
    for (auto it = m_kDistricts.begin(); it != m_kDistricts.end(); ++it) {
        auto* district = owner.Find(*it);
        if (district && kFunc(district)) {
            if (matched == uiWantIndex) {
                result = district;
                break;
            }
            ++matched;
        }
    }
    return result;
}

// Linux XP2 RVA 0x2886570
const GameCore::District::Instance * Districts::GetNext(GameCore::DistrictTypes eDistrictType, GameCore::City::Districts::MatchNextFunction kFunc, uint uiWantIndex) const {
    const auto& owner = Player::Manager::GetInstance().GetPlayer(GetCity().GetOwner()).GetDistricts();
    const GameCore::District::Instance* result = nullptr;
    uint matched = 0;
    for (auto it = m_kDistricts.begin(); it != m_kDistricts.end(); ++it) {
        auto* district = owner.Find(*it);
        if (district && district->GetType() == eDistrictType && kFunc(district)) {
            if (matched == uiWantIndex) {
                result = district;
                break;
            }
            ++matched;
        }
    }
    return result;
}

// Linux XP2 RVA 0x2886660
const GameCore::District::Instance * Districts::GetNext(GameCore::DistrictTypes eDistrictType, uint uiWantIndex) const {
    const auto& owner = Player::Manager::GetInstance().GetPlayer(GetCity().GetOwner()).GetDistricts();
    const GameCore::District::Instance* result = nullptr;
    uint matched = 0;
    for (auto it = m_kDistricts.begin(); it != m_kDistricts.end(); ++it) {
        auto* district = owner.Find(*it);
        if (district && district->GetType() == eDistrictType) {
            if (matched == uiWantIndex) {
                result = district;
                break;
            }
            ++matched;
        }
    }
    return result;
}

// Linux XP2 RVA 0x2886730
GameCore::District::Instance * Districts::EditNext(GameCore::City::Districts::MatchNextFunction kFunc, uint uiWantIndex) {
    const auto& owner = Player::Manager::GetInstance().GetPlayer(GetCity().GetOwner()).GetDistricts();
    GameCore::District::Instance* result = nullptr;
    uint matched = 0;
    for (auto it = m_kDistricts.begin(); it != m_kDistricts.end(); ++it) {
        auto* district = owner.Find(*it);
        if (district && kFunc(district)) {
            if (matched == uiWantIndex) {
                result = district;
                break;
            }
            ++matched;
        }
    }
    return result;
}

// Linux XP2 RVA 0x2886800
GameCore::District::Instance * Districts::EditNext(GameCore::DistrictTypes eDistrictType, GameCore::City::Districts::MatchNextFunction kFunc, uint uiWantIndex) {
    const auto& owner = Player::Manager::GetInstance().GetPlayer(GetCity().GetOwner()).GetDistricts();
    GameCore::District::Instance* result = nullptr;
    uint matched = 0;
    for (auto it = m_kDistricts.begin(); it != m_kDistricts.end(); ++it) {
        auto* district = owner.Find(*it);
        if (district && district->GetType() == eDistrictType && kFunc(district)) {
            if (matched == uiWantIndex) {
                result = district;
                break;
            }
            ++matched;
        }
    }
    return result;
}

// Linux XP2 RVA 0x28868f0
GameCore::District::Instance * Districts::EditNext(GameCore::DistrictTypes eDistrictType, uint uiWantIndex) {
    const auto& owner = Player::Manager::GetInstance().GetPlayer(GetCity().GetOwner()).GetDistricts();
    GameCore::District::Instance* result = nullptr;
    uint matched = 0;
    for (auto it = m_kDistricts.begin(); it != m_kDistricts.end(); ++it) {
        auto* district = owner.Find(*it);
        if (district && district->GetType() == eDistrictType) {
            if (matched == uiWantIndex) {
                result = district;
                break;
            }
            ++matched;
        }
    }
    return result;
}

// Linux XP2 RVA 0x2886400
const GameCore::District::Instance * Districts::GetDistrictByIndex(uint uiIndex) const {
    if (uiIndex >= m_kDistricts.size()) return nullptr;
    return GetOwnerDistricts().Find(m_kDistricts.at(uiIndex));
}

// Linux XP2 RVA 0x2886450
GameCore::District::Instance * Districts::EditDistrictByIndex(uint uiIndex) {
    if (uiIndex >= m_kDistricts.size()) return nullptr;
    return EditOwnerDistricts().Find(m_kDistricts.at(uiIndex));
}

// Linux XP2 RVA 0x28858b0
const GameCore::District::Instance * Districts::GetDistrictAt(const GameCore::PlotCoord & kLocation) const {
    auto& owner = GetOwnerDistricts();
    for (auto it = m_kDistricts.begin(); it != m_kDistricts.end(); ++it) {
        auto* district = owner.Find(*it);
        if (district && kLocation == district->GetLocation()) return district;
    }
    return nullptr;
}

// Linux XP2 RVA 0x2885b80
GameCore::District::Instance * Districts::EditDistrictAt(const GameCore::PlotCoord & kLocation) {
    auto& owner = EditOwnerDistricts();
    for (auto it = m_kDistricts.begin(); it != m_kDistricts.end(); ++it) {
        auto* district = owner.Find(*it);
        if (district && kLocation == district->GetLocation()) return district;
    }
    return nullptr;
}

// Linux XP2 RVA 0x28862a0
const GameCore::District::Instance * Districts::GetDistrictAt(int iPlotIndex) const {
    auto& owner = GetOwnerDistricts();
    for (auto it = m_kDistricts.begin(); it != m_kDistricts.end(); ++it) {
        auto* district = owner.Find(*it);
        if (district && Context::Globals::GetMap()->GetPlotIndex(district->GetLocation()) == iPlotIndex) return district;
    }
    return nullptr;
}

// Linux XP2 RVA 0x2886330
GameCore::District::Instance * Districts::EditDistrictAt(int iPlotIndex) {
    auto& owner = EditOwnerDistricts();
    for (auto it = m_kDistricts.begin(); it != m_kDistricts.end(); ++it) {
        auto* district = owner.Find(*it);
        if (district && Context::Globals::GetMap()->GetPlotIndex(district->GetLocation()) == iPlotIndex) return district;
    }
    return nullptr;
}

// Linux XP2 RVA 0x2885990
bool Districts::AreAllPillaged(GameCore::DistrictTypes eDistrictType) const {
    bool found = false;
    auto& owner = GetOwnerDistricts();
    for (auto it = m_kDistricts.begin(); it != m_kDistricts.end(); ++it) {
        auto* district = owner.Find(*it);
        if (district && district->GetCityID() == GetCity().GetID() && district->GetType() == eDistrictType) {
            found = true;
            if (!district->IsPillaged()) return false;
        }
    }
    return found;
}

// Linux XP2 RVA 0x2885a70
bool Districts::AreAnyPillaged(GameCore::DistrictTypes eDistrictType) const {
    auto& owner = GetOwnerDistricts();
    for (auto it = m_kDistricts.begin(); it != m_kDistricts.end(); ++it) {
        auto* district = owner.Find(*it);
        if (district && district->GetCityID() == GetCity().GetID() &&
            district->GetType() == eDistrictType && district->IsPillaged()) return true;
    }
    return false;
}

// Linux XP2 RVA 0x2885230
GameCore::District::Instance * Districts::EditDistrict(GameCore::DistrictTypes eDistrictType) {
    const auto index = Types::GetIndex(eDistrictType);
    if (index == DistrictTypes::NO_DISTRICT) return nullptr;
    auto& owner = EditOwnerDistricts();
    for (auto it = m_kDistricts.begin(); it != m_kDistricts.end(); ++it) {
        auto* district = owner.Find(*it);
        if (district && district->GetType() == index) return district;
    }
    return nullptr;
}

// Linux XP2 RVA 0x28852f0
const GameCore::District::Instance * Districts::GetDistrict(GameCore::DistrictTypes eDistrictType, bool bAllowReplacements) const {
    const auto index = Types::GetIndex(eDistrictType);
    if (index == DistrictTypes::NO_DISTRICT) return nullptr;
    auto& owner = GetOwnerDistricts();
    for (auto it = m_kDistricts.begin(); it != m_kDistricts.end(); ++it) {
        auto* district = owner.Find(*it);
        if (!district || district->GetType() == index ||
            (bAllowReplacements && Rules::Districts::Get().AreSameOrReplacement(district->GetType(), index))) return district;
    }
    return nullptr;
}

// Linux XP2 RVA 0x2885790
bool Districts::HasDistrict(GameCore::DistrictTypes eDistrictType, bool bMustBeComplete, bool bAllowReplacements) const {
    eDistrictType = Types::GetIndex(eDistrictType);
    if (eDistrictType == DistrictTypes::NO_DISTRICT) return false;
    auto& owner = GetOwnerDistricts();
    for (auto it = m_kDistricts.begin(); it != m_kDistricts.end(); ++it) {
        auto* district = owner.Find(*it);
        if (!district) return false;
        if (district->GetType() == eDistrictType) {
            if (!bMustBeComplete || district->IsComplete()) return true;
        } else if (bAllowReplacements &&
                   Rules::Districts::Get().AreSameOrReplacement(district->GetType(), eDistrictType)) {
            if (!bMustBeComplete || district->IsComplete()) return true;
        }
    }
    return false;
}

// Linux XP2 RVA 0x2885670
int Districts::GetNumDistrictsOfType(GameCore::DistrictTypes eDistrictType, bool bMustBeComplete, bool bAllowReplacements) const {
    int count = 0;
    const auto index = Types::GetIndex(eDistrictType);
    if (index == DistrictTypes::NO_DISTRICT) return count;
    auto& owner = GetOwnerDistricts();
    for (auto it = m_kDistricts.begin(); it != m_kDistricts.end(); ++it) {
        auto* district = owner.Find(*it);
        if (!district || (bMustBeComplete && !district->IsComplete())) continue;
        if (district->GetType() == index) {
            ++count;
        } else if (bAllowReplacements) {
            count += Rules::Districts::Get().AreSameOrReplacement(district->GetType(), index);
        }
    }
    return count;
}

// Linux XP2 RVA 0x28854e0
int Districts::GetNumDistricts(bool bIgnoreInternal, bool bMustBeComplete, bool bMustHavePopulationRequirement, bool bMustBeSpecialty, bool bNotPillaged) const {
    int count = 0;
    const auto& definitions = Definitions::GetDistrictDefinitions();
    auto& owner = GetOwnerDistricts();
    for (auto it = m_kDistricts.begin(); it != m_kDistricts.end(); ++it) {
        auto* district = owner.Find(*it);
        if (!district) continue;
        if (bIgnoreInternal && definitions.At(uint(district->GetType()))->IsInternalOnly()) continue;
        if (bMustBeComplete && !district->IsComplete()) continue;
        if (bMustHavePopulationRequirement && !definitions.At(uint(district->GetType()))->IsRequiresPopulation()) continue;
        if (bMustBeSpecialty && !district->IsSpecialty()) continue;
        if (bNotPillaged && district->IsPillaged()) continue;
        ++count;
    }
    return count;
}

// Linux XP2 RVA 0x28853c0
int Districts::GetPrereqDistrictPlotID(GameCore::DistrictTypes eDistrictType) const {
    const auto index = Types::GetIndex(eDistrictType);
    if (index == DistrictTypes::NO_DISTRICT) return -1;
    auto& owner = GetOwnerDistricts();
    for (auto it = m_kDistricts.begin(); it != m_kDistricts.end(); ++it) {
        auto* district = owner.Find(*it);
        if (district && district->IsComplete() && Rules::Districts::Get().AreSameOrReplacement(district->GetType(), index))
            return district->GetPlot()->GetIndex();
    }
    return -1;
}

// Linux XP2 RVA 0x2886110
bool Districts::HasPrereqDistrictAt(GameCore::DistrictTypes eDistrictType, int iPlotIndex) const {
    const auto index = Types::GetIndex(eDistrictType);
    if (index == DistrictTypes::NO_DISTRICT) return false;
    auto& owner = GetOwnerDistricts();
    for (auto it = m_kDistricts.begin(); it != m_kDistricts.end(); ++it) {
        auto* district = owner.Find(*it);
        if (district && Rules::Districts::Get().AreSameOrReplacement(district->GetType(), index) &&
            district->GetPlot()->GetIndex() == iPlotIndex) return true;
    }
    return false;
}

// Linux XP2 RVA 0x2885f70
bool Districts::IsContaminated(GameCore::DistrictTypes eDistrictType) const {
    const auto index = Types::GetIndex(eDistrictType);
    if (index == DistrictTypes::NO_DISTRICT) return false;
    auto& owner = GetOwnerDistricts();
    for (auto it = m_kDistricts.begin(); it != m_kDistricts.end(); ++it) {
        auto* district = owner.Find(*it);
        if (district && district->GetType() == index && IsContaminated(district)) return true;
    }
    return false;
}

// Linux XP2 RVA 0x2886040
bool Districts::IsOccupiedByEnemy(GameCore::DistrictTypes eDistrictType) const {
    const auto index = Types::GetIndex(eDistrictType);
    if (index == DistrictTypes::NO_DISTRICT) return false;
    const auto* pkDistrict = GetDistrict(index, false);
    if (!pkDistrict) return false;
    auto& movement = Rules::Movement::Get();
    const auto owner = pkDistrict->GetOwner();
    return movement.IsOccupiedByEnemy(owner, pkDistrict->GetPlot()->GetIndex(), true);
}

// Linux XP2 RVA 0x28860b0
bool Districts::IsOccupiedByEnemy(const GameCore::District::Instance * pkDistrict) const {
    if (!pkDistrict) return false;
    auto& movement = Rules::Movement::Get();
    const auto owner = pkDistrict->GetOwner();
    return movement.IsOccupiedByEnemy(owner, pkDistrict->GetPlot()->GetIndex(), true);
}

} // namespace GameCore::City

namespace GameCore::City {

// Linux XP2 RVA 0x2884e10
GameCore::District::Instance * Districts::Create(GameCore::PlotCoord kLocation, GameCore::DistrictTypes eDistrictType, bool bComplete, bool bOriginalCompletion) {
    auto& owner = EditOwnerDistricts();
    auto* district = owner.Create(kLocation, eDistrictType, m_pCity.edit());
    if (district) {
        m_kDistricts.push_back(district->GetID());
        CManager::EditAttributes(kLocation).SetDistrict(district->GetID());
        district->SetComplete(bComplete, bOriginalCompletion);
    }
    return district;
}

// Linux XP2 RVA 0x2885100
void Districts::RemoveDistrict(GameCore::District::Instance * pkDistrict) {
    if (!pkDistrict) return;
    if (!pkDistrict->IsComplete()) {
        EditCity().EditBuildQueue().OnDistrictRemoved(pkDistrict);
        return;
    }
    BuildingTypeArray buildings;
    GetCity().GetBuildings().GetBuildingsAtLocation(pkDistrict->GetPlot()->GetIndex(), buildings);
    for (auto building : buildings) EditCity().EditBuildings().RemoveBuilding(building);
    EditCity().EditBuildQueue().OnDistrictRemoved(pkDistrict);
    Destroy(pkDistrict);
}

// Linux XP2 RVA 0x28861f0
bool Districts::HasDistrictOfMilitaryDomain(GameCore::DomainTypes eDomain) const {
    const auto& definitions = Definitions::GetDistrictDefinitions();
    const auto& owner = GetOwnerDistricts();
    for (auto it = m_kDistricts.begin(); it != m_kDistricts.end(); ++it) {
        const auto* district = owner.Find(*it);
        if (!district || !district->IsComplete()) continue;
        const auto hash = definitions.At(uint(district->GetType()))->GetMilitaryDomainHash();
        if (Definition::Utility::NameToDomainType(int(hash)) == eDomain) return true;
    }
    return false;
}

} // namespace GameCore::City
