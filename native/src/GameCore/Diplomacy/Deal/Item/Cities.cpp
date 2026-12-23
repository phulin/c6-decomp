#include "GameCore/Diplomacy/Deal/Item/Cities.hpp"
#include "Data/TypedVariant.hpp"
#include "GameCore/City/Districts.hpp"
#include "GameCore/City/Manager.hpp"
#include "GameCore/Player/Cities.hpp"
#include "GameCore/Configuration/Player/Instance.hpp"
#include "GameCore/Player/Culture.hpp"
#include "GameCore/Player/Districts.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Player/Resources.hpp"
#include "GameCore/Player/ResourceSourceSummary.hpp"
#include "GameCore/City/GreatWorkListIndexArray.hpp"
#include "GameCore/Player/CityID.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/DefenseTypes.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Diplomacy/Deal/Instance.hpp"
#include "GameCore/Diplomacy/Deal/Manager.hpp"
#include "GameCore/Diplomacy/Deal/Item/Agreements.hpp"
#include "GameCore/Diplomacy/Deal/Item/GreatWork.hpp"
#include "GameCore/Diplomacy/Deal/Item/Resources.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Lua/API.hpp"
#include "GameCore/Messages/DiplomacyDeal.hpp"
#include "GameCore/Reporting/Functions.hpp"
#include "GameCore/Reporting/Notification/Functions.hpp"
#include "GameCore/Reporting/Notification/Type.inl"
#include "GameCore/Rules/Placement/Functions.hpp"
#include "GameCore/Rules/Placement/Instance.hpp"
#include "Localization/Functions.hpp"
#include "Platform/Memory.hpp"
#include "Serialization/IStream.inl"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Unit/Operations/MakeTradeRoute.hpp"
#include "Serialization/IStream.hpp"
#include "Serialization/OStream.inl"
#include "Serialization/OStream.hpp"
#include "Types/StaticArray.inl"
#include "Types/Vector.inl"
#include "lua_State.hpp"

namespace GameCore::Diplomacy::Deal::Item {
const int CurrentVersion = 1;
}

// Linux XP2 RVA 0x2c6fe80
bool GameCore::Diplomacy::Deal::Item::Cities::HasPossibleValues() const {
    return true;
}

// Linux XP2 RVA 0x2c6fe90
bool GameCore::Diplomacy::Deal::Item::Cities::HasPossibleDurations() const {
    return false;
}

// Linux XP2 RVA 0x2c6fea0
bool GameCore::Diplomacy::Deal::Item::Cities::HasPossibleAmounts() const {
    return false;
}

namespace GameCore::Diplomacy::Deal::Item {

// Linux XP2 RVA 0x2c6e5c0
// Linux XP2 RVA 0x2c6e5d0
Cities::~Cities() = default;

// Linux XP2 RVA 0x2c6e560
void Cities::SetCityID(uint uiCityID) {
    SetValueType(::Data::TypedVariant(uiCityID));
}

// Linux XP2 RVA 0x2c6e600
void Cities::Enact(uint dealId) {
    Instance::Enact(dealId);
    if (!Player::Manager::GetInstance().IsAlive(m_eFromPlayer) ||
        !Player::Manager::GetInstance().IsAlive(m_eToPlayer)) return;

    City::Instance* pkCity = EditCity();
    if (!pkCity) return;

    if (GetSubType() == 1) {
        pkCity->SetOccupied(false);
        Context::Globals::GetGame()->GetSignals().OnCityCeded.Dispatch(m_eFromPlayer, pkCity);
        return;
    }

    Player::Instance& kFromPlayer = Player::Manager::GetInstance().GetPlayer(m_eFromPlayer);
    ::Types::StaticArray<int, 64> tempWarmonger;
    for (GameCore::PlayerTypes playerID : Player::Manager::GetInstance().GetAliveMajorIDs())
        tempWarmonger[static_cast<uint>(playerID)] = pkCity->GetLastWarmongerPenalty(playerID);

    bool bSetJustConquered =
        pkCity->GetOwner() != pkCity->GetOriginalOwner() ||
        pkCity->GetOwner() != pkCity->GetOwnerBeforeOccupation();
    if (bSetJustConquered) {
        pkCity = City::Manager::Transfer(pkCity, m_eToPlayer,
                                        static_cast<GameCore::CityTransferTypes>(0x9368ee51));
        pkCity->SetJustConqueredFrom(m_eFromPlayer);
        Reporting::Notification::Type notification(0xdac0133b);
        Reporting::Notification::Send(m_eToPlayer, notification, pkCity->GetLocation());
    } else {
        pkCity = City::Manager::Transfer(pkCity, m_eToPlayer,
                                        static_cast<GameCore::CityTransferTypes>(0x9368ee51));
    }

    for (GameCore::PlayerTypes playerID : Player::Manager::GetInstance().GetAliveMajorIDs())
        pkCity->SetLastWarmongerPenalty(playerID, tempWarmonger[static_cast<uint>(playerID)]);

    Rules::Placement::Get().ExpelFromCity(
        pkCity->GetComponentID(), Player::Diplomacy::ExpelReason::TRANSFER);
    Context::Globals::GetGame()->GetSignals().OnCityReturned.Dispatch(m_eFromPlayer, pkCity);

    for (GameCore::PlayerTypes playerID : Player::Manager::GetInstance().GetAliveMajorIDs())
        pkCity->SetLastWarmongerPenalty(playerID, 0);
    SetCityID(static_cast<uint>(-1));
    (void)kFromPlayer;
}

// Linux XP2 RVA 0x2c6eaa0
GameCore::Diplomacy::Deal::ValidationResult Cities::IsValid(
    const GameCore::Diplomacy::Deal::Instance* pkDeal,
    GameCore::Diplomacy::Deal::ResultsType* pkResults) const {
    GameCore::Diplomacy::Deal::ValidationResult eResult = Instance::IsValid(pkDeal, pkResults);
    if (eResult == GameCore::Diplomacy::Deal::ValidationResult::VALID) {
        const City::Instance* pkCity = GetCity();
        if (!pkCity) {
            eResult = GameCore::Diplomacy::Deal::ValidationResult::INVALID;
            if (pkResults) {
                Localization::String szString = Localization::Lookup("LOC_DEAL_CITY_NOT_FOUND");
                Reporting::AddString(*pkResults, 0x87150719, szString);
            }
        } else if (pkCity->IsOriginalCapital() && !pkCity->IsOccupied(true) &&
                   Player::Manager::GetInstance().GetPlayer(pkCity->GetOriginalOwner()).IsMajor()) {
            eResult = GameCore::Diplomacy::Deal::ValidationResult::INVALID;
        } else if (GetSubType() == 1 && pkCity->GetOwnerBeforeOccupation() != GetFromPlayer()) {
            eResult = GameCore::Diplomacy::Deal::ValidationResult::INVALID;
        } else if (pkDeal) {
            GameCore::Diplomacy::Deal::ItemArray::const_iterator itr =
                pkDeal->GetItems().begin();
            for (; itr != pkDeal->GetItems().end(); ++itr) {
                const auto* pkItem = itr->get();
                if (pkItem == this || pkItem->GetType() != GetType()) continue;
                if (static_cast<const Cities*>(pkItem)->GetCity() != pkCity) continue;

                eResult = GameCore::Diplomacy::Deal::ValidationResult::INVALID;
                if (pkResults) {
                    Localization::String szString = Localization::Lookup("LOC_DEAL_CITY_DUPLICATE");
                    Reporting::AddString(*pkResults, 0x87150719, szString);
                }
                break;
            }
        }
    }
    return eResult;
}

// Linux XP2 RVA 0x2c6ecc0
void Cities::Read(Serialization::IStream& kLoadFrom) {
    Instance::Read(kLoadFrom);
    int version;
    kLoadFrom >> version;
}

// Linux XP2 RVA 0x2c6ece0
void Cities::Write(Serialization::OStream& kSaveTo) {
    Instance::Write(kSaveTo);
    kSaveTo << CurrentVersion;
}

// Linux XP2 RVA 0x2c6ed00
Cities* Cities::Create() {
    return new (Platform::GetMemBlockType(),
                "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Item_Cities.cpp",
                0xf2, 0x33, 0) Cities();
}

// Linux XP2 RVA 0x2c6ed70
void Cities::CreatePossible(const GameCore::Diplomacy::Deal::Instance* pkForDeal,
                            GameCore::PlayerTypes eFromPlayer,
                            GameCore::PlayerTypes eToPlayer,
                            uint uiSubType,
                            GameCore::Diplomacy::Deal::ItemArray& kItems) {
    if (!Player::Manager::GetInstance().IsAlive(eFromPlayer)) return;
    if (!Player::Manager::GetInstance().IsAlive(eToPlayer)) return;

    const Player::Instance& kFromPlayer = Player::Manager::GetInstance().GetPlayer(eFromPlayer);
    bool bIsPeaceDeal = false;
    if (pkForDeal) {
        const auto* pkPeaceAgreement = pkForDeal->FindItemByType(
            eFromPlayer, eToPlayer, Types::AGREEMENTS, 0x209afa81);
        bIsPeaceDeal = pkPeaceAgreement && pkPeaceAgreement->IsLocked();
    }

    for (auto itr = kFromPlayer.GetCities().Begin(); itr != kFromPlayer.GetCities().End(); ++itr) {
        if (itr.operator->()->IsDelayedDeath()) continue;
        if (itr.operator->()->IsTransferring()) continue;
        if (!itr.operator->()->GetDistricts().GetNumDistricts(false, false, false, false, false)) continue;

        bool cityIsDamaged = itr.operator->()->GetDistrict().GetDamage(
                                 GameCore::DefenseTypes::DISTRICT_DEFENSE_GARRISON) > 0;
        if (!cityIsDamaged)
            cityIsDamaged = itr.operator->()->GetDistrict().GetDamage(
                                GameCore::DefenseTypes::DISTRICT_DEFENSE_OUTER) > 0;
        if (!cityIsDamaged) {
            for (const unsigned int cityDistrictId : itr.operator->()->GetDistricts()) {
                auto* const cityDistrict = kFromPlayer.GetDistricts().Find(cityDistrictId);
                if (!cityDistrict || cityDistrict->IsCityCenter()) continue;
                if (cityDistrict->GetMaxDamage(GameCore::DefenseTypes::DISTRICT_DEFENSE_GARRISON) <= 0)
                    continue;
                if (cityDistrict->GetDamage(GameCore::DefenseTypes::DISTRICT_DEFENSE_GARRISON) > 0) {
                    cityIsDamaged = true;
                } else if (cityDistrict->GetDamage(GameCore::DefenseTypes::DISTRICT_DEFENSE_OUTER) > 0) {
                    cityIsDamaged = true;
                }
            }
        }

        if (itr.operator->()->IsCapital() &&
            (!itr.operator->()->IsOccupied(true) || itr.operator->()->GetOwnerBeforeOccupation() != eToPlayer))
            continue;

        if (((cityIsDamaged && !bIsPeaceDeal) || itr.operator->()->IsOccupied(true)) &&
            itr.operator->()->GetOwnerBeforeOccupation() != eToPlayer)
            continue;

        Cities* pkItem = Create();
        pkItem->SetPlayers(eFromPlayer, eToPlayer);
        pkItem->SetCityID(itr.operator->()->GetID());
        pkItem->SetSubType(2);
        kItems.push_back(GameCore::Diplomacy::Deal::ItemRef(pkItem));
    }

    const Player::Instance& kToPlayer = Player::Manager::GetInstance().GetPlayer(eToPlayer);
    for (auto itr = kToPlayer.GetCities().Begin(); itr != kToPlayer.GetCities().End(); ++itr) {
        if (!itr.operator->()->IsOccupied(true) ||
            itr.operator->()->GetOwnerBeforeOccupation() != eFromPlayer)
            continue;
        Cities* pkOccupiedCity = Create();
        pkOccupiedCity->SetPlayers(eToPlayer, eFromPlayer);
        pkOccupiedCity->SetCityID(itr.operator->()->GetID());
        pkOccupiedCity->SetSubType(1);
        kItems.push_back(GameCore::Diplomacy::Deal::ItemRef(pkOccupiedCity));
    }
    (void)uiSubType;
}

// Linux XP2 RVA 0x2c6f270
void Cities::SetPossibleTableItems(lua_State* L, GameCore::PlayerTypes aiPlayer) {
    if (!Player::Manager::GetInstance().IsValid(m_eFromPlayer)) return;
    if (!Player::Manager::GetInstance().IsValid(m_eToPlayer)) return;
    const City::Instance* city = GetCity();
    if (!city) return;

    Instance::SetPossibleTableItems(L, aiPlayer);
    lua_pushinteger(L, GetCityID());
    lua_setfield(L, -2, "ForType");

    Localization::String szTypeNameToolTip;
    Localization::String szTypeName;
    const GameCore::Player::Instance& kFromPlayer =
        Player::Manager::GetInstance().GetPlayer(m_eFromPlayer);
    const GameCore::Player::Instance& kToPlayer =
        Player::Manager::GetInstance().GetPlayer(m_eToPlayer);
    if (GetSubType() == 0 || GetSubType() == 2) {
        if (city->IsOccupied(true)) {
            {
                const Localization::String szString =
                    Localization::Lookup("LOC_DIPLOMACY_DEAL_RETURN_CITY");
                szTypeName = szString;
            }
            szTypeName << city->GetName();
            {
                const Localization::String szString =
                    Localization::Lookup("LOC_DIPLOMACY_DEAL_RETURN_CITY_TOOLTIP");
                szTypeNameToolTip = szString;
            }
            szTypeNameToolTip << city->GetName() << kToPlayer.GetConfiguration().GetLeaderName();
        } else {
            szTypeName = city->GetName();
        }
    } else if (GetSubType() == 1) {
        {
            const Localization::String szString =
                Localization::Lookup("LOC_DIPLOMACY_DEAL_CEDE_CITY");
            szTypeName = szString;
        }
        szTypeName << city->GetName();
        {
            const Localization::String szString =
                Localization::Lookup("LOC_DIPLOMACY_DEAL_CEDE_CITY_TOOLTIP");
            szTypeNameToolTip = szString;
        }
        szTypeNameToolTip << city->GetName() << kToPlayer.GetConfiguration().GetLeaderName();
    }

    if (szTypeName.IsEmpty()) {
        lua_pushnil(L);
    } else {
        lua_pushstring(L, szTypeName.toUTF8());
    }
    lua_setfield(L, -2, "ForTypeName");
    if (szTypeNameToolTip.IsEmpty()) {
        lua_pushnil(L);
    } else {
        lua_pushstring(L, szTypeNameToolTip.toUTF8());
    }
    lua_setfield(L, -2, "ForTypeNameToolTip");
    (void)kFromPlayer;
}

// Linux XP2 RVA 0x2c6f660
GameCore::Player::CityID Cities::GetCityComponentID() const {
    if ((GetSubType() == 0 || GetSubType() == 2) &&
        Player::Manager::GetInstance().IsValid(m_eFromPlayer))
        return GameCore::Player::CityID(m_eFromPlayer, GetCityID());
    if (GetSubType() == 1 && Player::Manager::GetInstance().IsValid(m_eToPlayer))
        return GameCore::Player::CityID(m_eToPlayer, GetCityID());
    return GameCore::Player::CityID();
}

// Linux XP2 RVA 0x2c6f700
void Cities::OnRemoveFromDeal(GameCore::Diplomacy::Deal::Instance* pkParentDeal) {
    const City::Instance* city = GetCity();
    if (!city || !city->IsOccupied(true) || pkParentDeal->FindEquivalent(*this, nullptr)) return;

    Cities* reverse = Create();
    reverse->SetPlayers(GetToPlayer(), GetFromPlayer());
    reverse->SetCityID(city->GetID());
    if (city->GetOwner() == GetFromPlayer()) reverse->SetSubType(1);
    pkParentDeal->AddItem(reverse);
}

// Linux XP2 RVA 0x2c6f7c0
void Cities::SetValueType(const Instance::ValueType& kValue) {
    const uint translated = TranslateValueType(
        GetSubType(), static_cast<uint>(kValue));
    m_kParameters.SetVariant(0x234988cfu, translated);
}

// Linux XP2 RVA 0x2c6fa20
void Cities::MakeAssociated(GameCore::Diplomacy::Deal::ItemArray& kList) const {
    if (GetSubType() == 1) return;

    Player::Instance& kPlayer = Player::Manager::GetInstance().GetPlayer(GetFromPlayer());
    const Player::Resources& kPlayerResources = kPlayer.GetResources();
    {
        Player::ResourceSourceSummaryArray kResources;
        kPlayerResources.GetResourcesExtractedByCity(GetCityID(), kResources);
        if (kResources.size()) {
            for (Player::ResourceSourceSummary& kResource : kResources) {
                if (!Resources::CanTrade(kResource.m_eResource)) continue;

                GameCore::Diplomacy::Deal::ItemRef kItem =
                    GameCore::Diplomacy::Deal::Manager::CreateDealItem(Types::RESOURCES);
                if (kItem) {
                    kItem->SetPlayers(GetFromPlayer(), GetToPlayer());
                    kItem->SetLocked(true);
                    kItem->SetParentID(GetID());
                    static_cast<Resources&>(*kItem).SetResource(kResource.m_eResource);
                    kItem->SetAmount(kResource.m_iResourceAmount);
                    ValidateAssociated(*kItem);
                    kList.push_back(GameCore::Diplomacy::Deal::ItemRef(kItem.release()));
                }
            }
        }
    }

    Player::Culture::GreatWorkList kGreatWorks;
    kPlayer.GetCulture().GetGreatWorksInCity(GetCityID(), kGreatWorks);
    if (kGreatWorks.size()) {
        for (GameCore::GreatWorkListIndex& eGreatWorkIndex : kGreatWorks) {
            GameCore::Diplomacy::Deal::ItemRef kItem =
                GameCore::Diplomacy::Deal::Manager::CreateDealItem(Types::GREATWORK);
            if (kItem) {
                kItem->SetPlayers(GetFromPlayer(), GetToPlayer());
                kItem->SetLocked(true);
                kItem->SetParentID(GetID());
                static_cast<GreatWork&>(*kItem).SetGreatWorkIndex(eGreatWorkIndex);
                ValidateAssociated(*kItem);
                kList.push_back(GameCore::Diplomacy::Deal::ItemRef(kItem.release()));
            }
        }
    }
}

// Linux XP2 RVA 0x2c6f6f0
bool Cities::IsMutuallyExclusiveWith(const GameCore::Diplomacy::Deal::Item::Instance & other) const { return IsEquivalent(other); }

// Linux XP2 RVA 0x2c6e8d0
City::Instance* Cities::EditCity() {
    if ((GetSubType() == 0 || GetSubType() == 2) && Player::Manager::GetInstance().IsValid(m_eFromPlayer))
        return Player::Manager::GetInstance().GetPlayer(m_eFromPlayer).GetCities().Find(GetCityID());
    if (GetSubType() == 1 && Player::Manager::GetInstance().IsValid(m_eToPlayer))
        return Player::Manager::GetInstance().GetPlayer(m_eToPlayer).GetCities().Find(GetCityID());
    return nullptr;
}

// Linux XP2 RVA 0x2c6ea00
const City::Instance* Cities::GetCity() const {
    if ((GetSubType() == 0 || GetSubType() == 2) && Player::Manager::GetInstance().IsValid(m_eFromPlayer))
        return Player::Manager::GetInstance().GetPlayer(m_eFromPlayer).GetCities().Find(GetCityID());
    if (GetSubType() == 1 && Player::Manager::GetInstance().IsValid(m_eToPlayer))
        return Player::Manager::GetInstance().GetPlayer(m_eToPlayer).GetCities().Find(GetCityID());
    return nullptr;
}

// Linux XP2 RVA 0x2c6f600
bool Cities::IsEquivalent(const Instance& other) const {
    if (GetType() != other.GetType()) return false;
    const bool bEquivalent =
        GetCityComponentID() == static_cast<const Cities&>(other).GetCityComponentID();
    return bEquivalent;
}

// Linux XP2 RVA 0x2c6fe00
bool Cities::ValidateAssociated(Instance& child) const {
    if (child.GetParentID() != GetID()) return false;
    child.SetLocked(true);
    return true;
}

} // namespace GameCore::Diplomacy::Deal::Item
