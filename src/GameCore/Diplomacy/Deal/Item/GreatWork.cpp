#include "GameCore/Diplomacy/Deal/Item/Instance.inl"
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
#include "GameCore/Diplomacy/Deal/Instance.inl"
#include "GameCore/Diplomacy/Deal/Item/Instance.hpp"
#include "GameCore/Game/Culture.hpp"
#include "GameCore/Types/Functions.hpp"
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
#include "Platform/String.hpp"
#include "Serialization/IStream.hpp"
#include "Serialization/IStream.inl"
#include "Serialization/OStream.hpp"
#include "Serialization/OStream.inl"
#include "Types/Vector.inl"
#include "lua_State.hpp"
#include "au/GameCore/Diplomacy/Deal/Item/GreatWork.cpp.h"
#include <memory>
#include <utility>

namespace GameCore::Diplomacy::Deal::Item {
const int CurrentVersion_GameCore_Diplomacy_Deal_Item_GreatWork = 1;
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
    auto eResult = Instance::IsValid(deal, results);
    const auto& kToPlayer = Player::Manager::GetInstance().GetPlayer(m_eToPlayer);

    if (eResult == ValidationResult::VALID) {
        bool ownerHasGreatWork = false;
        auto& kFromPlayer = Player::Manager::GetInstance().GetPlayer(m_eFromPlayer);
        for (auto itr = kFromPlayer.GetCities().Begin(); itr != kFromPlayer.GetCities().End(); ++itr) {
            if (itr->GetBuildings().IsInCity(GetGreatWorkIndex())) {
                ownerHasGreatWork = true;
                break;
            }
        }

        if (!ownerHasGreatWork) {
            if (results) {
                Localization::String szString =
                    Localization::Lookup("LOC_DEAL_GREAT_WORK_NOT_FOUND");
                Reporting::AddString(*results, 0x87150719u, szString);
            }
            return ValidationResult::INVALID;
        }

        if (GetParentType() != 0xd384eeb7u) {
            Player::Culture::GreatWorkList itemsToOpponent;
            Player::Culture::GreatWorkList itemsToMe;
            if (deal) {
                for (const auto& item : deal->GetItems()) {
                    if (item->GetType() == ms_uiTypeHash && !item->IsEquivalent(*this)) {
                        if (item->GetToPlayer() == m_eToPlayer) {
                            itemsToOpponent.push_back(static_cast<GameCore::GreatWorkListIndex>(
                                static_cast<int>(item->GetValueType())));
                        } else {
                            itemsToMe.push_back(static_cast<GameCore::GreatWorkListIndex>(
                                static_cast<int>(item->GetValueType())));
                        }
                    }
                }
            }

            if (!kToPlayer.GetCulture().HasSlotsForGreatWorks(
                    itemsToOpponent, itemsToMe,
                    static_cast<GameCore::GreatWorkListIndex>(static_cast<int>(GetValueType())))) {
                if (results) {
                    Localization::String szString =
                        Localization::Lookup("LOC_DEAL_NO_SLOT_TO_RECEIVE_WORK");
                    Reporting::AddString(*results, 0x87150719u, szString);
                }
                return ValidationResult::MISSING_DEPENDENCY;
            }
        }
    }
    return ValidationResult::VALID;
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
    stream << CurrentVersion_GameCore_Diplomacy_Deal_Item_GreatWork;
}

// Linux XP2 RVA 0x2c71780
GreatWork* GreatWork::Create() {
    return new (Platform::GetMemBlockType(),
                C6_SRC_XP2_COMMON_DIPLOMACY_DEALS("Deal_Item_GreatWork.cpp"),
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

    const auto& from = Player::Manager::GetInstance().GetPlayer(fromPlayer);
    for (auto city = from.GetCities().Begin(); city != from.GetCities().End(); ++city) {
        auto buildings = city->GetBuildings().GetGreatWorkBuildings();
        for (auto& building : buildings) {
            // Deal_Item_GreatWork.cpp:241 constructs this list for each building.
            eastl::vector<unsigned int> aCreatorNameHashes;
            for (auto& slot : building.m_kSlots) {
                if (slot.m_eGreatWorkIndex == GameCore::GreatWorkListIndex::NO_GREAT_WORK_LIST_ITEM)
                    continue;
                auto* item = Create();
                item->SetPlayers(fromPlayer, toPlayer);
                item->SetGreatWorkIndex(slot.m_eGreatWorkIndex);
                items.push_back(std::unique_ptr<Instance>(item));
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
    const uint valueType = static_cast<uint>(static_cast<int>(value));
    const auto translated = TranslateValueType(GetSubType(), valueType);
    m_kParameters.SetVariant(0x234988cfu, static_cast<int>(translated));
}

// Linux XP2 RVA 0x2c71730
bool GreatWork::IsMutuallyExclusiveWith(const Instance& other) const {
    return IsEquivalent(other);
}

// Linux XP2 RVA 0x2c71b40
const char* GreatWork::GetValueTypeID(char* pszBuffer, size_t uiBufferSize) {
    if (!pszBuffer) return pszBuffer;
    *pszBuffer = '\0';
    if (GetGreatWorkIndex() == GreatWorkListIndex::NO_GREAT_WORK_LIST_ITEM) return pszBuffer;
    const auto workType = Game::Culture::Get().GetGreatWorks()[
        static_cast<unsigned int>(GetGreatWorkIndex())].m_eType;
    const char* pszName = GameCore::Types::GetName(workType);
    if (pszName) Platform::strcpy_s(pszBuffer, uiBufferSize, pszName);
    return pszBuffer;
}

// Linux XP2 RVA 0x2c71bc0
const char* GreatWork::GetValueTypeNameID(char* pszBuffer, size_t uiBufferSize) {
    if (reinterpret_cast<std::uintptr_t>(pszBuffer) <= 0) return pszBuffer;
    *pszBuffer = '\0';
    const auto workType = Game::Culture::Get().GetGreatWorks()[
        static_cast<unsigned int>(GetGreatWorkIndex())].m_eType;
    const char* pszName = GameCore::Types::GetDisplayName(workType);
    if (pszName) Platform::strcpy_s(pszBuffer, uiBufferSize, pszName);
    return pszBuffer;
}

// Linux XP2 RVA 0x2c71c30
const char* GreatWork::ItemDescription(char* pszBuffer, size_t uiBufferSize) const {
    if (reinterpret_cast<std::uintptr_t>(pszBuffer) > 0) {
        *pszBuffer = '\0';
        Platform::strcpy_s(pszBuffer, uiBufferSize, "GreatWork");
        return pszBuffer;
    }
    return pszBuffer;
}

} // namespace GameCore::Diplomacy::Deal::Item
