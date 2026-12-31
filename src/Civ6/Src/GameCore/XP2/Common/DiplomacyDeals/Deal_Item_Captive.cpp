#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Item_Captive.h"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Instance.h"
#include "CivTech/SDKSources/HavokScript/source/lua.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Espionage.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_NameManager.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.h"
#include "CivTech/Libs/Platform/Common/Platform_Memory.h"
#include "CivTech/Libs/Platform/Common/Platform_String.h"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Instance.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/Shared/Utilities.h"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"
#include "Civ6/Src/GameCore/Core/Common/City_IInstance.h"
#include "Civ6/Src/GameCore/Shared/Base/CityOperations/City_Operations_Build.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Placement.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Power.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Resources.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Item_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/Shared/Random.h"
#include "Civ6/Src/GameCore/Shared/SharedParameters.h"
#include "Civ6/Src/GameCore/Shared/Utilities_Queue.h"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.h"
#include "CivTech/Libs/Types/Types_BaseMath.h"
#include "CivTech/Libs/Types/Types_FastDelegate.h"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"
#include "CivTech/Libs/String/Common/String_Base.h"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "CivTech/Libs/String/Common/String_Buffer.h"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.h"
#include "CivTech/Libs/Types/Types_Array.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Types/Types_Pair.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/Core/Common/City_CInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Citizens.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Combat.h"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Gold.h"
#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_BaseHandler.h"
#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_Request.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include <memory>

namespace GameCore::Diplomacy::Deal::Item {
const int CurrentVersion = 2;
}

namespace GameCore::Diplomacy::Deal::Item {

// Linux XP2 RVA 0x2c6dc90
void Captive::Enact(uint dealId) {
    Instance::Enact(dealId);
    if (!Player::Manager::GetInstance().IsAlive(m_eFromPlayer) || !Player::Manager::GetInstance().IsAlive(m_eToPlayer) || GetCapturedSpyIndex() == -1) return;
    auto& from = Player::Manager::GetInstance().GetPlayer(m_eFromPlayer);
    auto& to = Player::Manager::GetInstance().GetPlayer(m_eToPlayer);
    const auto* spy = from.GetEspionage().GetCapturedSpy(m_eToPlayer, GetCapturedSpyIndex());
    auto* capital = to.GetCities().GetCapitalCity();
    if (spy && capital) {
        Player::OffMapSpy returning;
        returning.m_eUnitTypeHash = spy->m_eUnitTypeHash;
        returning.m_ePromotions = spy->m_ePromotions;
        returning.m_iLevel = spy->m_iLevel;
        returning.m_iNameIndex = spy->m_iNameIndex;
        returning.m_kReturnLocation = capital->GetLocation();
        returning.m_aiController = static_cast<uint>(-1);
        to.EditEspionage().AddReturningSpy(&returning);
        to.EditEspionage().RemoveOffMapSpy(&returning);
        from.EditEspionage().RemoveCapturedSpy(m_eToPlayer, spy->m_iNameIndex);
        SetCapturedSpyIndex(-1);
    }
}

// Linux XP2 RVA 0x2c6de20
GameCore::Diplomacy::Deal::ValidationResult Captive::IsValid(
    const GameCore::Diplomacy::Deal::Instance* deal,
    GameCore::Diplomacy::Deal::ResultsType* results) const {
    if (Instance::IsValid(deal, results) == ValidationResult::VALID) {
        const auto& spies = Player::Manager::GetInstance()
                                .GetPlayer(m_eFromPlayer)
                                .GetEspionage()
                                .GetCapturedSpies();
        for (const auto spy : spies) {
            if (spy.m_iNameIndex == GetCapturedSpyIndex() &&
                spy.m_eOwningPlayer == m_eToPlayer) {
                return ValidationResult::VALID;
            }
        }
    }
    const auto message = Localization::Lookup("LOC_DEAL_SPY_NOT_FOUND");
    if (results) {
        Reporting::AddString(*results, 0x87150719u, message);
    }
    return ValidationResult::INVALID;
}

// Linux XP2 RVA 0x2c6dfe0
void Captive::Read(Serialization::IStream& stream) {
    Instance::Read(stream);
    int iVersion;
    stream >> iVersion;
    if (iVersion == 1) {
        if (Player::Manager::GetInstance().IsValid(m_eFromPlayer)) {
            const auto & kFromPlayer = Player::Manager::GetInstance().GetPlayer(m_eFromPlayer);
            const auto * pkSpy = kFromPlayer.GetEspionage().GetNthCapturedSpy(GetCapturedSpyIndex());
            if (pkSpy) {
                SetCapturedSpyIndex(pkSpy->m_iNameIndex);
            } else {
                SetCapturedSpyIndex(-1);
            }
        }
    }
}

// Linux XP2 RVA 0x2c6e070
void Captive::Write(Serialization::OStream& stream) {
    Instance::Write(stream);
    stream << CurrentVersion;
}

// Linux XP2 RVA 0x2c6e090
Captive* Captive::Create() {
    return new (Platform::GetMemBlockType(),
                C6_GAME_FILE(R"(XP2\Common\DiplomacyDeals\Deal_Item_Captive.cpp)", "XP2/Common/DiplomacyDeals/Deal_Item_Captive.cpp"),
                180, 51, 0)
        Captive();
}

// Linux XP2 RVA 0x2c6e100
void Captive::CreatePossible(
    const GameCore::Diplomacy::Deal::Instance*, GameCore::PlayerTypes fromPlayer,
    GameCore::PlayerTypes toPlayer, uint, GameCore::Diplomacy::Deal::ItemArray& items) {
    if (!Player::Manager::GetInstance().IsAlive(fromPlayer) ||
        !Player::Manager::GetInstance().IsAlive(toPlayer)) return;

    const auto& player = Player::Manager::GetInstance().GetPlayer(fromPlayer);
    const auto& spies = player.GetEspionage().GetCapturedSpies();
    for (const auto spy : spies) {
        if (spy.m_eOwningPlayer == toPlayer) {
            Captive* item = Create();
            item->SetPlayers(fromPlayer, toPlayer);
            item->SetCapturedSpyIndex(spy.m_iNameIndex);
            std::unique_ptr<Instance> owned(item);
            items.push_back(std::move(owned));
        }
    }
}

// Linux XP2 RVA 0x2c6e250
void Captive::SetPossibleTableItems(lua_State* L, GameCore::PlayerTypes player) {
    Instance::SetPossibleTableItems(L, player);
    lua_pushinteger(L, GetCapturedSpyIndex());
    lua_setfield(L, -2, "ForType");

    if (Player::Manager::GetInstance().IsValid(m_eFromPlayer)) {
        const Player::Instance & kFromPlayer = Player::Manager::GetInstance().GetPlayer(m_eFromPlayer);
        const Player::CapturedSpy * const pkSpy = kFromPlayer.GetEspionage().GetCapturedSpy(m_eToPlayer, GetCapturedSpyIndex());
        if (pkSpy) {
            const int iNameIndex = pkSpy->m_iNameIndex;
            if (iNameIndex != -1) {
                Player::Instance & kToPlayer = Player::Manager::GetInstance().GetPlayer(m_eToPlayer);
                lua_pushstring(L, kToPlayer.GetNameManager().GetCitizenNameFromIndex(iNameIndex));
            } else {
                lua_pushnil(L);
            }
        } else {
            lua_pushnil(L);
        }
    } else {
        lua_pushnil(L);
    }
    lua_setfield(L, -2, "ForTypeName");
}

// Linux XP2 RVA 0x2c6e350
void Captive::SetValueType(const Instance::ValueType& value) {
    const uint valueType = TranslateValueType(GetSubType(), static_cast<int>(value));
    m_kParameters.SetVariant(0x234988cfu, static_cast<int>(valueType));
}

// Linux XP2 RVA 0x2c6dfd0
bool Captive::IsMutuallyExclusiveWith(const GameCore::Diplomacy::Deal::Item::Instance& other) const { return IsEquivalent(other); }

// Linux XP2 RVA 0x2c6dbf0
void Captive::SetCapturedSpyIndex(int index) {
    SetValueType(::Data::TypedVariant(index));
}

// Linux XP2 RVA 0x2c6e390
const char* Captive::GetValueTypeID(char* pszBuffer, size_t uiBufferSize) {
    if (pszBuffer) {
        *pszBuffer = '\0';
        if (Player::Manager::GetInstance().IsValid(m_eFromPlayer)) {
            const auto& player = Player::Manager::GetInstance().GetPlayer(m_eFromPlayer);
            const auto* spy = player.GetEspionage().GetCapturedSpy(m_eToPlayer, GetCapturedSpyIndex());
            const int nameIndex = spy ? spy->m_iNameIndex : -1;
            if (nameIndex != -1) {
                const auto& owner = Player::Manager::GetInstance().GetPlayer(m_eToPlayer);
                Platform::strcpy_s(pszBuffer, uiBufferSize,
                                   owner.GetNameManager().GetCitizenNameFromIndex(nameIndex));
            }
        }
    }
    return pszBuffer;
}

// Linux XP2 RVA 0x2c6e450
const char* Captive::GetValueTypeNameID(char* pszBuffer, size_t uiBufferSize) {
    return GetValueTypeID(pszBuffer, uiBufferSize);
}

// Linux XP2 RVA 0x2c6e460
const char* Captive::ItemDescription(char* pszBuffer, size_t uiBufferSize) const {
    if (reinterpret_cast<std::uintptr_t>(pszBuffer) > 0) {
        *pszBuffer = '\0';
        Platform::strcpy_s(pszBuffer, uiBufferSize, "Captive");
        return pszBuffer;
    }
    return pszBuffer;
}

// Linux XP2 RVA 0x3c00520
uint Captive::ms_uiTypeHash = 0x9cadb110;

// Linux XP2 RVA 0x2c6e340
Types Captive::GetValueCategory() const { return Types::CAPTIVE; }

// Linux XP2 RVA 0x2c6df90
bool Captive::IsEquivalent(const Instance& kItem) const {
    if (Instance::IsEquivalent(kItem)) {
        if (GetCapturedSpyIndex() == static_cast<const Captive&>(kItem).GetCapturedSpyIndex()) return true;
    }
    return false;
}

// Linux XP2 RVA 0x2c6df50
Instance& Captive::operator=(const Instance& rhs) {
    if (this != &rhs && GetType() == rhs.GetType()) {
        Instance::operator=(rhs);
    }
    return *this;
}

// Linux XP2 RVA 0x2c6dba0
Captive::Captive() { SetCapturedSpyIndex(-1); }

// Linux XP2 RVA 0x2c6dc80
void Captive::DoTurn(uint dealId) {}

} // namespace GameCore::Diplomacy::Deal::Item

namespace GameCore::Diplomacy::Deal::Item {

Captive::~Captive() {}

} // namespace GameCore::Diplomacy::Deal::Item
