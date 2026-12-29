#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Item_Captive.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.hpp"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Instance.h"
#include "Reconstruction/src/GameCore/Lua/API.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Espionage.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_NameManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Espionage.parts/OffMapSpy.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordXY.inl"
#include "Reconstruction/inc/GameCore/Reporting/Functions.hpp"
#include "Reconstruction/src/Localization/Functions.hpp"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Reconstruction/src/Platform/String.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Instance.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantValue.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantMap.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/Shared/Utilities.parts/CachedValue.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.parts/BuildQueueCity.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.parts/BuildQueue.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.parts/Buildings.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Culture.parts/CultureTourism.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.parts/DistrictsIterators.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.parts/DistrictsList.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.parts/Growth.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.parts/GrowthCity.inl"
#include "Civ6/Src/GameCore/Core/Common/City_IInstance.parts/IInstanceID.inl"
#include "Civ6/Src/GameCore/Core/Common/City_IInstance.parts/IInstance.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/InstanceYieldAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/UrbanDefenses.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/Population.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/InstanceLiberator.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/InstanceFounded.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/InstanceCulturalIdentity.inl"
#include "Civ6/Src/GameCore/Shared/Base/CityOperations/City_Operations_Build.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Placement.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Power.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.parts/ReligionCombatBonus.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.parts/Religion.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Resources.parts/Resources.inl"
#include "Reconstruction/src/GameCore/Definition/DefinitionCollectionWithTypeIndexIterators.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Instance.parts/InstanceProposal.inl"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Instance.parts/InstancePlayers.inl"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Item_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/IndexList.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.parts/UrbanDefenses.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.parts/CitiesOwner.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.parts/Cities.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAssignment.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAccess.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDEquality.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDFromPointer.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDNotEqual.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/TreasuryAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceID.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceEditDiplomacy.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/CultureAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceEditReligion.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceEditTreasury.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceEditEspionage.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Alive.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/FormationsAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/BoostSupportAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/ErasAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/EspionageAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/ReligionAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceResources.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/ScoringAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceCultureAI.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceScratch.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/HeroesAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/Manager.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/AliveIDs.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/ManagerTeams.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/ManagerLocalPlayer.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/ManagerMinorIDs.inl"
#include "Reconstruction/src/GameCore/PlotCoordDefault.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordOperations.inl"
#include "Civ6/Src/GameCore/Shared/Random.inl"
#include "Civ6/Src/GameCore/Shared/SharedParameters.parts/Instance.inl"
#include "Civ6/Src/GameCore/Shared/SharedParameters.parts/Modifiers.inl"
#include "Civ6/Src/GameCore/Shared/Utilities_Queue.inl"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.parts/RecycledIDContainer.inl"
#include "CivTech/Libs/Types/Types_BaseMath.inl"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/FastDelegate2.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchivePriority.inl"
#include "Reconstruction/src/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableDestructor.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableConstructor.inl"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.inl"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/OStream.inl"
#include "Reconstruction/src/String/Base.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Reconstruction/src/String/Buffer.inl"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.inl"
#include "Reconstruction/src/String/TempT.inl"
#include "CivTech/Libs/Types/Types_Array.parts/StaticArray.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorAt.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorCapacity.inl"
#include "CivTech/Libs/Types/Types_Pair.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/ArrayVariant.auto.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.auto.inl"
#include "Reconstruction/auto/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchiveHeader.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.parts/BuildQueue.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.parts/BuildQueueNode.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.parts/BuildQueueType.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.parts/Buildings.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/City_CInstance.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Citizens.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Combat.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.parts/CulturalIdentity.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Culture.parts/Culture.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.parts/Districts.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Gold.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.parts/Growth.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/City_IInstance.parts/IInstance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_BaseHandler.inl"
#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_Request.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Placement.parts/Placement.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.parts/Religion.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.parts/ReligionInCity.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Resources.parts/Resources.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Item_Captive.inl"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Item_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Espionage.parts/CapturedSpy.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.parts/Cities.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/CityID.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Espionage.parts/CityWithSources.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Espionage.parts/Espionage.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Espionage.parts/MissionHistoryRecord.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/StartingValues.auto.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantType.auto.inl"
#include <memory>

namespace GameCore::Diplomacy::Deal::Item {
const int CurrentVersion = 2;
}

// Linux XP2 RVA 0x2c6e4e0
bool GameCore::Diplomacy::Deal::Item::Captive::HasPossibleValues() const {
    return true;
}

// Linux XP2 RVA 0x2c6e4f0
bool GameCore::Diplomacy::Deal::Item::Captive::HasPossibleDurations() const {
    return false;
}

// Linux XP2 RVA 0x2c6e500
bool GameCore::Diplomacy::Deal::Item::Captive::HasPossibleAmounts() const {
    return false;
}

namespace GameCore::Diplomacy::Deal::Item {

// Linux XP2 RVA 0x2c6dc90
void Captive::Enact(uint dealId) {
    Instance::Enact(dealId);
    if (!Player::Manager::GetInstance().IsAlive(m_eFromPlayer) ||
        !Player::Manager::GetInstance().IsAlive(m_eToPlayer) ||
        GetCapturedSpyIndex() == -1) return;

    auto& to = Player::Manager::GetInstance().GetPlayer(m_eToPlayer);
    auto& from = Player::Manager::GetInstance().GetPlayer(m_eFromPlayer);
    auto* capital = to.GetCities().GetCapitalCity();
    const auto* spy = from.GetEspionage().GetCapturedSpy(m_eToPlayer, GetCapturedSpyIndex());
    if (spy && capital) {
        Player::OffMapSpy returning;
        returning.m_eUnitTypeHash = spy->m_eUnitTypeHash;
        returning.m_ePromotions = spy->m_ePromotions;
        returning.m_iLevel = spy->m_iLevel;
        returning.m_iNameIndex = spy->m_iNameIndex;
        returning.m_kReturnLocation = capital->GetLocation();
        returning.m_aiController = static_cast<uint>(-1);
    auto&& r_ = to.EditEspionage();
        r_.AddReturningSpy(&returning);
        r_.RemoveOffMapSpy(&returning);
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
    int version;
    stream >> version;
    if (version == 1 && Player::Manager::GetInstance().IsValid(m_eFromPlayer)) {
        const auto* spy = Player::Manager::GetInstance()
                              .GetPlayer(m_eFromPlayer)
                              .GetEspionage()
                              .GetNthCapturedSpy(GetCapturedSpyIndex());
        SetCapturedSpyIndex(spy ? spy->m_iNameIndex : -1);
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
                C6_SRC_XP2_COMMON_DIPLOMACY_DEALS("Deal_Item_Captive.cpp"),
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
        const auto* spy = Player::Manager::GetInstance().GetPlayer(m_eFromPlayer).GetEspionage().GetCapturedSpy(m_eToPlayer, GetCapturedSpyIndex());
        if (spy && spy->m_iNameIndex != -1) {
            const int nameIndex = spy->m_iNameIndex;
            const char* name = Player::Manager::GetInstance()
                                   .GetPlayer(m_eToPlayer)
                                   .GetNameManager()
                                   .GetCitizenNameFromIndex(nameIndex);
            lua_pushstring(L, name);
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
        return pszBuffer;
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
