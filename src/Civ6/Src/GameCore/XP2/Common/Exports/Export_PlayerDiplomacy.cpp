#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_Context.h"
#include "CivTech/Libs/Types/Types_GUID.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_PlayerDiplomacy.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Diplomacy.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/Manager.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerDiplomacy_Reflection.h"
#include "Reconstruction/inc/Platform/Functions.hpp"
#include "CivTech/Libs/Platform/Windows/Platform_Math.h"
#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Instance.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Graph.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantValue.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantMap.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Parameters.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Configuration.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/EngineUtilityAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Logging.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/EditGame.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/ScriptSystem.inl"
#include "Reconstruction/src/GameCore/Definition/DefinitionCollectionWithTypeIndexIterators.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/IndexList.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/DiplomacyPlayerAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/Diplomacy.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/GrievanceDecay.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/AliveIDs.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/ManagerTeams.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/ManagerLocalPlayer.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/ManagerMinorIDs.inl"
#include "Reconstruction/src/GameCore/PlotCoordDefault.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordXY.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordOperations.inl"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.parts/StaticHeapAllocator.inl"
#include "CivTech/Libs/Types/Types_BaseMath.inl"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/FastDelegate1.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchivePriority.inl"
#include "Reconstruction/src/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableDestructor.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableConstructor.inl"
#include "Reconstruction/src/String/Base.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Reconstruction/src/String/Buffer.inl"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.inl"
#include "Reconstruction/src/String/TempT.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/DefaultInline.inl"
#include "CivTech/Libs/Types/Types_Array.parts/StaticArray.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorAt.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorCapacity.inl"
#include "CivTech/Libs/Types/Types_Pair.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/ArrayVariant.auto.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.auto.inl"
#include "Reconstruction/auto/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchiveHeader.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Globals.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Interfaces.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_IPlayerDiplomacy.inl"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/CasusBelliData.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/Diplomacy.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_DiplomacyBlackboard.parts/DiplomacyBlackboard.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/StartingValues.auto.inl"
#include "Reconstruction/auto/Platform/Functions.inl"
#include "Reconstruction/auto/Types/Functions.inl"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_PlayerDiplomacy.inl"

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c8eca0
PlayerDiplomacy::PlayerDiplomacy(GameCore::Player::Diplomacy * pkDiplomacy)
    : m_pkPlayerDiplomacy(pkDiplomacy), m_pkCachePlayerDiplomacy(nullptr), m_uiRefCount(1) {}

// Linux XP2 RVA 0x2c8ecf0
PlayerDiplomacy::PlayerDiplomacy(const GameCore::Cache::Player::Diplomacy * pkDiplomacy)
    : m_pkPlayerDiplomacy(nullptr), m_pkCachePlayerDiplomacy(pkDiplomacy), m_uiRefCount(1) {}

// Linux XP2 RVA 0x2c8edd0
void PlayerDiplomacy::Destroy() {
    DecrementReference();
}

} // namespace GameCore::Exports

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c8ec80
void PlayerDiplomacy::operator delete(void * p) {
    Context::Free(p);
}

// Linux XP2 RVA 0x2c8ec90
void * PlayerDiplomacy::operator new(size_t bytes) {
    return Context::Allocate(bytes);
}

// Linux XP2 RVA 0x2c8ed40
void * PlayerDiplomacy::QueryInterface(::Types::GUID guidInterface) {
    if (guidInterface == Interfaces::ICvUnknown::GetInterfaceId() ||
        guidInterface == Interfaces::IPlayerDiplomacy1::GetInterfaceId()) {
        IncrementReference();
        return static_cast<Interfaces::IPlayerDiplomacy1*>(this);
    }
    if (guidInterface == Interfaces::IPlayerDiplomacy2::GetInterfaceId()) {
        IncrementReference();
        return static_cast<Interfaces::IPlayerDiplomacy2*>(this);
    }
    return nullptr;
}

// Linux XP2 RVA 0x2c8ee40
int PlayerDiplomacy::GetMinAllianceLevel() const {
    if (m_pkPlayerDiplomacy) {
        int lowest = 0;
        const auto player = m_pkPlayerDiplomacy->GetPlayer().GetID();
        for (auto* const& other : GameCore::Context::Globals::GetPlayerManager().GetAliveMajors()) {
            if (!other || other->GetID() == player) continue;
            const int level = m_pkPlayerDiplomacy->GetAllianceLevelWithPlayer(other->GetID());
            if (level == 0) continue;
            lowest = lowest == 0 ? level : Platform::Min(lowest, level);
        }
        return lowest;
    }
    return 0;
}

// Linux XP2 RVA 0x2c8ef30
int PlayerDiplomacy::GetMaxAllianceLevel() const {
    if (m_pkPlayerDiplomacy) {
        int highest = 0;
        const auto player = m_pkPlayerDiplomacy->GetPlayer().GetID();
        for (auto* const& other : GameCore::Context::Globals::GetPlayerManager().GetAliveMajors()) {
            if (!other || other->GetID() == player) continue;
            const int level = m_pkPlayerDiplomacy->GetAllianceLevelWithPlayer(other->GetID());
            if (level == 0) continue;
            highest = highest == 0 ? level : Platform::Max(highest, level);
        }
        return highest;
    }
    return 0;
}

// Linux XP2 RVA 0x2c8f020
float PlayerDiplomacy::GetAverageAllianceLevel() const {
    if (m_pkPlayerDiplomacy) {
        float alliances = 0.0f;
        int total = 0;
        const auto player = m_pkPlayerDiplomacy->GetPlayer().GetID();
        for (auto* const& other : GameCore::Context::Globals::GetPlayerManager().GetAliveMajors()) {
            if (!other || other->GetID() == player) continue;
            const int level = m_pkPlayerDiplomacy->GetAllianceLevelWithPlayer(other->GetID());
            if (level != 0) alliances += 1.0f;
            total += level;
        }
        return alliances == 0.0f ? 0.0f : total / alliances;
    }
    return 0.0f;
}

} // namespace GameCore::Exports

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c8ee30
void PlayerDiplomacy::FillCache(GameCore::PlayerDiplomacy::Reflection::Variants1 * pkBuffer) {
    GameCore::Cache::Player::Diplomacy::Fill(m_pkPlayerDiplomacy, pkBuffer);
}

// Linux XP2 RVA 0x2c8edf0
bool PlayerDiplomacy::IsAtWarWith(GameCore::PlayerTypes ePlayer) const {
    if (m_pkPlayerDiplomacy) return m_pkPlayerDiplomacy->IsAtWarWith(ePlayer);
    return m_pkCachePlayerDiplomacy->IsAtWarWith(ePlayer);
}

// Linux XP2 RVA 0x2c8ee10
bool PlayerDiplomacy::IsEnforcingBorders(GameCore::PlayerTypes ePlayer) const {
    if (m_pkPlayerDiplomacy) return m_pkPlayerDiplomacy->IsEnforcingBorders(ePlayer);
    return m_pkCachePlayerDiplomacy->IsEnforcingBorders(ePlayer);
}

} // namespace GameCore::Exports
