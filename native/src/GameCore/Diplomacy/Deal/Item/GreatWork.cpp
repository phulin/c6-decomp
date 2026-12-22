#include "GameCore/Diplomacy/Deal/Item/GreatWork.hpp"
#include "Data/TypedVariant.hpp"
#include "Data/TypedVariant.inl"
#include "GameCore/City/Buildings.hpp"
#include "GameCore/City/GreatWorkBuilding.hpp"
#include "GameCore/City/GreatWorkSlot.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/City/Instance.inl"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/GreatWork.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Diplomacy/Deal/Instance.hpp"
#include "GameCore/Diplomacy/Deal/Item/Instance.hpp"
#include "GameCore/Game/Culture.hpp"
#include "GameCore/Lua/API.hpp"
#include "GameCore/Player/Cities.hpp"
#include "GameCore/Player/Culture.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Instance.inl"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Reporting/Functions.hpp"
#include "Localization/Functions.hpp"
#include "Localization/String.hpp"
#include "Platform/Memory.hpp"
#include "Serialization/IStream.hpp"
#include "Serialization/IStream.inl"
#include "Serialization/OStream.hpp"
#include "Serialization/OStream.inl"
#include "Types/Vector.inl"
#include "lua_State.hpp"
#include <memory>
#include <utility>

namespace GameCore::Diplomacy::Deal::Item {
const int CurrentVersion = 1;
}

// Linux XP2 RVA 0x2c71ce0
bool GameCore::Diplomacy::Deal::Item::GreatWork::HasPossibleValues() const {
    return false;
}

// Linux XP2 RVA 0x2c71cf0
bool GameCore::Diplomacy::Deal::Item::GreatWork::HasPossibleDurations() const {
    return false;
}

// Linux XP2 RVA 0x2c71d00
bool GameCore::Diplomacy::Deal::Item::GreatWork::HasPossibleAmounts() const {
    return true;
}

namespace GameCore::Diplomacy::Deal::Item {

// Linux XP2 RVA 0x2c71110
// Linux XP2 RVA 0x2c71120
GreatWork::~GreatWork() = default;

// Linux XP2 RVA 0x2c710b0
void GreatWork::SetGreatWorkIndex(GameCore::GreatWorkListIndex index) {
    SetValueType(Data::TypedVariant(static_cast<int>(index)));
}

// Linux XP2 RVA 0x2c71150
void GreatWork::Enact(uint dealId) {
    Instance::Enact(dealId);
    if (GetParentType() == 0xd384eeb7u) return;
    if (!Player::Manager::GetInstance().IsAlive(m_eFromPlayer)) return;
    if (!Player::Manager::GetInstance().IsAlive(m_eToPlayer)) return;
    if (GetGreatWorkIndex() == GameCore::GreatWorkListIndex::NO_GREAT_WORK_LIST_ITEM) return;

    auto& from = Player::Manager::GetInstance().GetPlayer(m_eFromPlayer);
    auto& to = Player::Manager::GetInstance().GetPlayer(m_eToPlayer);
    auto& cities = from.EditCities();
    auto city = cities.Begin();
    for (; city != cities.End(); ++city) {
        if (!city->GetBuildings().IsInCity(GetGreatWorkIndex())) continue;
        city->EditBuildings().RemoveGreatWork(GetGreatWorkIndex());
        if (!to.EditCulture().ReceiveGreatWork(GetGreatWorkIndex()))
            m_iHeldGreatWork = GetGreatWorkIndex();
        break;
    }
    SetGreatWorkIndex(GameCore::GreatWorkListIndex::NO_GREAT_WORK_LIST_ITEM);
}

// Linux XP2 RVA 0x2c71300
void GreatWork::PostEnact(uint dealId) {
    Instance::PostEnact(dealId);
    if (GetParentType() != 0xd384eeb7u &&
        m_iHeldGreatWork != GameCore::GreatWorkListIndex::NO_GREAT_WORK_LIST_ITEM) {
        Player::Manager::GetInstance()
            .EditPlayer(m_eToPlayer)
            .EditCulture()
            .ReceiveGreatWork(m_iHeldGreatWork);
    }
}

// Linux XP2 RVA 0x2c71350
GameCore::Diplomacy::Deal::ValidationResult GreatWork::IsValid(
    const GameCore::Diplomacy::Deal::Instance* deal,
    GameCore::Diplomacy::Deal::ResultsType* results) const {
    auto baseResult = Instance::IsValid(deal, results);
    auto& receiver = Player::Manager::GetInstance().GetPlayer(m_eToPlayer);
    GameCore::Diplomacy::Deal::ValidationResult result =
        GameCore::Diplomacy::Deal::ValidationResult::VALID;
    if (baseResult == GameCore::Diplomacy::Deal::ValidationResult::VALID) {
        auto& sender = Player::Manager::GetInstance().GetPlayer(m_eFromPlayer);
        auto city = sender.GetCities().Begin();
        bool found = false;
        for (; city != sender.GetCities().End(); ++city) {
            if (city->GetBuildings().IsInCity(GetGreatWorkIndex())) {
                found = true;
                break;
            }
        }

        if (!found) {
            result = GameCore::Diplomacy::Deal::ValidationResult::INVALID;
            if (results) {
                const auto message = Localization::Lookup("LOC_DEAL_GREAT_WORK_NOT_FOUND");
                Reporting::AddString(*results, 0x87150719u, message);
            }
        } else if (GetParentType() != 0xd384eeb7u) {
            Player::Culture::GreatWorkList incoming;
            Player::Culture::GreatWorkList outgoing;
            if (deal) {
                for (const auto& item : deal->GetItems()) {
                    if (item->GetType() != ms_uiTypeHash || item->IsEquivalent(*this)) continue;
                    if (item->GetToPlayer() == m_eToPlayer) {
                        auto value = static_cast<GameCore::GreatWorkListIndex>(
                            static_cast<int>(item->GetValueType()));
                        incoming.push_back(std::move(value));
                    } else {
                        auto value = static_cast<GameCore::GreatWorkListIndex>(
                            static_cast<int>(item->GetValueType()));
                        outgoing.push_back(std::move(value));
                    }
                }
            }

            if (!receiver.GetCulture().HasSlotsForGreatWorks(
                    incoming, outgoing, GetGreatWorkIndex())) {
                if (results) {
                    const auto message = Localization::Lookup("LOC_DEAL_NO_SLOT_TO_RECEIVE_WORK");
                    Reporting::AddString(*results, 0x87150719u, message);
                }
                result = GameCore::Diplomacy::Deal::ValidationResult::MISSING_DEPENDENCY;
            }
        }
    }
    return result;
}

// Linux XP2 RVA 0x2c71740
void GreatWork::Read(Serialization::IStream& stream) {
    Instance::Read(stream);
    int version;
    stream >> version;
}

// Linux XP2 RVA 0x2c71760
void GreatWork::Write(Serialization::OStream& stream) {
    Instance::Write(stream);
    stream << CurrentVersion;
}

// Linux XP2 RVA 0x2c71780
GreatWork* GreatWork::Create() {
    return new (Platform::GetMemBlockType(),
                "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Item_GreatWork.cpp",
                226, 51, 0)
        GreatWork();
}

// Linux XP2 RVA 0x2c717f0
void GreatWork::CreatePossible(
    const GameCore::Diplomacy::Deal::Instance*, GameCore::PlayerTypes fromPlayer,
    GameCore::PlayerTypes toPlayer, uint,
    GameCore::Diplomacy::Deal::ItemArray& items) {
    if (!Player::Manager::GetInstance().IsAlive(fromPlayer) ||
        !Player::Manager::GetInstance().IsAlive(toPlayer))
        return;

    auto& from = Player::Manager::GetInstance().GetPlayer(fromPlayer);
    auto city = from.GetCities().Begin();
    for (; city != from.GetCities().End(); ++city) {
        ::Types::Vector<GameCore::City::GreatWorkBuilding,
                        ::Types::LinearAlloc::Default<1, 0>> buildings(
            city->GetBuildings().GetGreatWorkBuildings());
        auto building = buildings.begin();
        auto buildingEnd = buildings.end();
        for (; building != buildingEnd; ++building) {
            auto& slots = building->m_kSlots;
            auto slot = slots.begin();
            auto slotEnd = slots.end();
            for (; slot != slotEnd; ++slot) {
                if (slot->m_eGreatWorkIndex ==
                    GameCore::GreatWorkListIndex::NO_GREAT_WORK_LIST_ITEM)
                    continue;
                std::unique_ptr<Instance> item(Create());
                item->SetPlayers(fromPlayer, toPlayer);
                static_cast<GreatWork&>(*item).SetGreatWorkIndex(slot->m_eGreatWorkIndex);
                items.push_back(std::move(item));
            }
        }
    }
}

// Linux XP2 RVA 0x2c71a30
void GreatWork::SetPossibleTableItems(lua_State* state, GameCore::PlayerTypes player) {
    Instance::SetPossibleTableItems(state, player);
    lua_pushinteger(state, static_cast<int>(GetGreatWorkIndex()));
    lua_setfield(state, -2, "ForType");

    const auto workType = Game::Culture::Get().GetGreatWorks()[
        static_cast<unsigned int>(GetGreatWorkIndex())].m_eType;
    if (workType != static_cast<GameCore::GreatWorkTypes>(-1)) {
        const auto* definition = Definitions::GetGreatWorkDefinitions().At(
            static_cast<unsigned int>(workType));
        lua_pushstring(state, definition->GetName());
    } else {
        lua_pushnil(state);
    }
    lua_setfield(state, -2, "ForTypeName");

    lua_pushinteger(state, static_cast<int>(workType));
    lua_setfield(state, -2, "ForTypeDescriptionID");
}

// Linux XP2 RVA 0x2c71b00
void GreatWork::SetValueType(const Instance::ValueType& value) {
    const uint subtype = GetSubType();
    const uint valueType = static_cast<uint>(static_cast<int>(value));
    m_kParameters.SetVariant(0x234988cfu, static_cast<int>(TranslateValueType(subtype, valueType)));
}

// Linux XP2 RVA 0x2c71730
bool GreatWork::IsMutuallyExclusiveWith(const Instance& other) const {
    return IsEquivalent(other);
}

} // namespace GameCore::Diplomacy::Deal::Item
