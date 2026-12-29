#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Treasury.h"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Item_Gold.h"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DealItem.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Reconstruction/inc/GameCore/Reporting/Functions.hpp"
#include "Reconstruction/src/Localization/Functions.hpp"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Reconstruction/src/Platform/String.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/MapChanges.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTree.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/Blackboard.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BoostSupport.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Homeland.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Military.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/OperationEvaluator.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/SiteEvaluator.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Research.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"
#include "Civ6/Src/GameCore/XP2/Common/Formation_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Game_Capabilities.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Continent.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Types.h"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/Shared/Reflection_BaseInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Sight.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantValue.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantMap.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/GameAttribute.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/GameAttributeModifier.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitAiInfoCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Instance.parts/InstanceProposal.inl"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Instance.parts/InstancePlayers.inl"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Item_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/IndexList.inl"
#include "Civ6/Src/GameCore/Shared/Optional.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/TreasuryAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceID.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceEditDiplomacy.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/CultureAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Player_Treasury.parts/Treasury.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Treasury.parts/TreasuryUnitMaintenance.inl"
#include "Reconstruction/src/GameCore/PlotCoordDefault.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordXY.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordOperations.inl"
#include "CivTech/Libs/Types/Types_BaseMath.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/TrackedValue.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/TrackedValueLoad.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/TrackedValueShrinkToFit.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchivePriority.inl"
#include "Reconstruction/src/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableDestructor.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableConstructor.inl"
#include "Reconstruction/src/String/Buffer.inl"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.inl"
#include "Reconstruction/src/String/TempT.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorAt.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorCapacity.inl"
#include "CivTech/Libs/Types/Types_Pair.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/ArrayVariant.auto.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.auto.inl"
#include "Reconstruction/auto/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchiveHeader.auto.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/GameAttribute.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.hpp"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.parts/PropertyManagerAccessor.hpp"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/auto/GameCore/Definitions/Functions.inl"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Item_Gold.inl"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Item_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/StartingValues.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Treasury.parts/Treasury.auto.inl"
#include "Reconstruction/auto/GameCore/Utilities/Functions.inl"
#include "Reconstruction/auto/Serialization/IStream.inl"
#include "Reconstruction/auto/Serialization/OStream.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/TrackedValue.auto.inl"

namespace GameCore::Diplomacy::Deal::Item {
const int CurrentVersion = 1;
}

// Linux XP2 RVA 0x2c70c50
bool GameCore::Diplomacy::Deal::Item::Gold::HasPossibleDurations() const {
    return true;
}

// Linux XP2 RVA 0x2c70c60
bool GameCore::Diplomacy::Deal::Item::Gold::HasPossibleAmounts() const {
    return true;
}

// Linux XP2 RVA 0x2c70ef0
bool GameCore::Diplomacy::Deal::Item::Gold::HasPossibleValues() const {
    return false;
}

namespace GameCore::Diplomacy::Deal::Item {

// Linux XP2 RVA 0x2c704d0
void Gold::DoTurn(uint dealId) {
    if (!IsExpired() || m_iDuration <= 0) return;
    auto& from = Player::Manager::GetInstance().GetPlayer(m_eFromPlayer);
    auto& to = Player::Manager::GetInstance().GetPlayer(m_eToPlayer);
    const auto balance = from.GetTreasury().GetGoldBalance();
    const int payment = balance.AsInt() < m_iAmount
                            ? from.GetTreasury().GetGoldBalance().AsInt()
                            : m_iAmount;
    (void)payment;
    from.EditTreasury().ChangeGoldDiplomaticDeal(dealId, GetID(), false);
    to.EditTreasury().ChangeGoldDiplomaticDeal(dealId, GetID(), false);
}

// Linux XP2 RVA 0x2c705c0
void Gold::Enact(uint dealId) {
    Instance::Enact(dealId);
    if (m_iDuration == 0) {
        DoTransfer();
        return;
    }
    auto& from = Player::Manager::GetInstance().GetPlayer(m_eFromPlayer);
    auto& to = Player::Manager::GetInstance().GetPlayer(m_eToPlayer);
    const auto balance = from.GetTreasury().GetGoldBalance();
    const int payment = balance.AsInt() < m_iAmount
                            ? from.GetTreasury().GetGoldBalance().AsInt()
                            : m_iAmount;
    (void)payment;
    from.EditTreasury().ChangeGoldDiplomaticDeal(dealId, GetID(), true);
    to.EditTreasury().ChangeGoldDiplomaticDeal(dealId, GetID(), true);
}

// Linux XP2 RVA 0x2c707d0
GameCore::Diplomacy::Deal::ValidationResult Gold::IsValid(
    const GameCore::Diplomacy::Deal::Instance* deal,
    GameCore::Diplomacy::Deal::ResultsType* results) const {
    GameCore::Diplomacy::Deal::ValidationResult result =
        GameCore::Diplomacy::Deal::ValidationResult::VALID;
    if (Instance::IsValid(deal, results) ==
        GameCore::Diplomacy::Deal::ValidationResult::VALID) {
        const int maxAmount = GetMaxAmount();
        const int duration = GetDuration();
        if (duration) {
            if (maxAmount < m_iAmount) {
                result = GameCore::Diplomacy::Deal::ValidationResult::INVALID;
                if (results) {
                    GameCore::Reporting::AddString(
                        *results, 0x87150719,
                        Localization::Lookup("LOC_DEAL_GOLD_NOT_ENOUGH_YIELD"));
                }
            }
        } else if (maxAmount < m_iAmount) {
            result = GameCore::Diplomacy::Deal::ValidationResult::INVALID;
            if (results) {
                GameCore::Reporting::AddString(
                    *results, 0x87150719,
                    Localization::Lookup(
                        "LOC_DEAL_GOLD_NOT_ENOUGH_IN_TREASURY"));
            }
        }
    }
    return result;
}

// Linux XP2 RVA 0x2c70900
void Gold::Read(Serialization::IStream& stream) {
    Instance::Read(stream);
    int version;
    stream >> version;
    stream >> m_iAmount;
}

// Linux XP2 RVA 0x2c70940
void Gold::Write(Serialization::OStream& stream) {
    Instance::Write(stream);
    stream << CurrentVersion;
    stream << m_iAmount;
}

// Linux XP2 RVA 0x2c70980
Gold* Gold::Create() {
    return new (Platform::GetMemBlockType(),
                C6_SRC_XP2_COMMON_DIPLOMACY_DEALS("Deal_Item_Gold.cpp"),
                144, 51, 0)
        Gold();
}

// Linux XP2 RVA 0x2c709f0
void Gold::CreatePossible(
    const GameCore::Diplomacy::Deal::Instance*, GameCore::PlayerTypes fromPlayer,
    GameCore::PlayerTypes toPlayer, uint,
    GameCore::Diplomacy::Deal::ItemArray& items) {
    if (!Player::Manager::GetInstance().IsAlive(fromPlayer) ||
        !Player::Manager::GetInstance().IsAlive(toPlayer)) return;

    auto& player = Player::Manager::GetInstance().GetPlayer(fromPlayer);
    Gold* item = Create();
    item->SetPlayers(fromPlayer, toPlayer);
    item->m_iAmount = player.GetTreasury().GetGoldBalance().AsInt();
    items.push_back(std::unique_ptr<Instance>(item));

    const auto* definition =
        Definitions::GetDealItemDefinitions().Find(0x05eb0df7);
    if (!definition || !definition->IsAllowDurationTrade()) return;

    const int amount =
        (player.GetTreasury().GetGoldYield() -
         player.GetTreasury().CalculateTotalMaintenance(false).Value())
            .AsInt();
    if (amount < 1) return;

    item = Create();
    item->SetPlayers(fromPlayer, toPlayer);
    item->m_iDuration = 30;
    item->m_iAmount = amount;
    items.push_back(std::unique_ptr<Instance>(item));
}

// Linux XP2 RVA 0x2c70d50
int Gold::GetMaxAmount() const {
    if (!Player::Manager::GetInstance().IsValid(m_eFromPlayer)) return 0;
    if (!GetDuration()) return Player::Manager::GetInstance().GetPlayer(m_eFromPlayer).GetTreasury().GetGoldBalance().AsInt();
    return (Player::Manager::GetInstance().GetPlayer(m_eFromPlayer).GetTreasury().GetGoldYield() -
            Player::Manager::GetInstance().GetPlayer(m_eFromPlayer).GetTreasury().GetTotalMaintenance()).AsInt();
}

// Linux XP2 RVA 0x2c706c0
void Gold::DoTransfer() {
    if (!Player::Manager::GetInstance().IsAlive(m_eFromPlayer) ||
        !Player::Manager::GetInstance().IsAlive(m_eToPlayer)) return;
    auto& from = Player::Manager::GetInstance().GetPlayer(m_eFromPlayer);
    auto& to = Player::Manager::GetInstance().GetPlayer(m_eToPlayer);
    const auto balance = from.GetTreasury().GetGoldBalance();
    const int payment = balance.AsInt() < m_iAmount ? from.GetTreasury().GetGoldBalance().AsInt() : m_iAmount;
    from.EditTreasury().ChangeGoldBalance(FixedPointT<8>(static_cast<int>(0u - payment)));
    to.EditTreasury().ChangeGoldBalance(FixedPointT<8>(payment));
}

// Linux XP2 RVA 0x2c70ca0
bool Gold::IsMutuallyExclusiveWith(const Instance& other) const {
    if (GetType() != other.GetType()) return false;
    if (m_uiSubType != other.GetSubType()) return false;
    if (m_eFromPlayer != other.GetFromPlayer()) return false;
    if (m_eToPlayer != other.GetToPlayer()) return false;
    if (m_iDuration != 0 && other.GetDuration() != 0 || m_iDuration == 0 && other.GetDuration() == 0) return true;
    return false;
}

// Linux XP2 RVA 0x2c70bf0
const char* Gold::GetValueTypeID(char* pszBuffer, size_t uiBufferSize) {
    if (pszBuffer) Platform::strcpy_s(pszBuffer, uiBufferSize, "YIELD_GOLD");
    return pszBuffer;
}

// Linux XP2 RVA 0x2c70c20
const char* Gold::GetValueTypeNameID(char* pszBuffer, size_t uiBufferSize) {
    if (pszBuffer) Platform::strcpy_s(pszBuffer, uiBufferSize, "LOC_YIELD_GOLD_NAME");
    return pszBuffer;
}

// Linux XP2 RVA 0x2c70e10
const char* Gold::ItemDescription(char* pszBuffer, size_t uiBufferSize) const {
    if (reinterpret_cast<std::uintptr_t>(pszBuffer) > 0) {
        *pszBuffer = '\0';
        Platform::strcpy_s(pszBuffer, uiBufferSize, "Gold");
        return pszBuffer;
    }
    return pszBuffer;
}

// Linux XP2 RVA 0x3c0052c
uint Gold::ms_uiTypeHash = 0x05eb0df7;

// Linux XP2 RVA 0x2c70d30
int Gold::GetAmount() const { return m_iAmount; }

// Linux XP2 RVA 0x2c70d40
void Gold::SetAmount(int iAmount) { m_iAmount = iAmount; }

// Linux XP2 RVA 0x2c70be0
Types Gold::GetValueCategory() const { return Types::GOLD; }

// Linux XP2 RVA 0x2c708b0
Instance& Gold::operator=(const Instance& rhs) {
    if (this != &rhs && GetType() == rhs.GetType()) {
        Instance::operator=(rhs);
        m_iAmount = static_cast<const Gold&>(rhs).m_iAmount;
    }
    return *this;
}

// Linux XP2 RVA 0x2c70c70
bool Gold::IsEquivalent(const Instance& kItem) const { { if (Instance::IsEquivalent(kItem)) return m_iAmount == static_cast<const Gold&>(kItem).m_iAmount; return false; } }

// Linux XP2 RVA 0x2c704a0
Gold::Gold()
    : m_iAmount(0) {}

} // namespace GameCore::Diplomacy::Deal::Item
