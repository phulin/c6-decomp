#include "Civ6/Src/GameCore/Core/Common/Game_Capabilities.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Instance.h"
#include <algorithm>
#include "Reconstruction/src/ASL/StdLib/Sort.inl"
#include "Reconstruction/src/Database/IDatabaseConnection1.hpp"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/Core/Common/Game_Capabilities.parts/Instance.inl"
#include "Reconstruction/inc/GameCore/Configuration/Game/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.parts/Instance.inl"
#include "Civ6/Src/GameCore/Core/Common/Game_IInstance.h"
#include "Reconstruction/src/GameCore/Interfaces/IEngineUtility1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeData.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTree.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/Blackboard.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Contract.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/SiteEvaluator.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/AiTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Instance.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_Gossip_Manager.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Trade_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress.h"
#include "Civ6/Src/GameCore/XP2/Common/Emergency_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Continent.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Types.h"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Route.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Sight.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Value_Manager.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Mod_Manager.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Graph.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.parts/CoreComponentContainer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantValue.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantMap.inl"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.parts/GameValues.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.parts/PlayerAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.parts/MapAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Player.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Player.parts/PlayerID.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Parameters.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Configuration.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/EngineUtilityAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Logging.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/EditGame.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/ScriptSystem.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Instance.parts/Instance.inl"
#include "CivTech/Libs/FileSystem/Common/Path_Buffer.inl"
#include "CivTech/Libs/Platform/Common/Platform_Atomics.inl"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.parts/StaticHeapAllocator.inl"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.inl"
#include "CivTech/Libs/String/Common/String_Palette.inl"
#include "Reconstruction/src/String/TempT.inl"
#include "CivTech/Libs/Types/Types_Array.parts/ArrayWrapper.inl"
#include "CivTech/Libs/Types/Types_List.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorAt.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorCapacity.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/ArrayVariant.auto.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Map.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Globals.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Events.parts/CacheEventStreamID.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Game_Capabilities.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Game_Capabilities.parts/InstanceComparator.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Game_Capabilities.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Game_Capabilities.parts/PlayerAllowances.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Interfaces.inl"
#include "Reconstruction/auto/GameCore/Interfaces/IEngineUtility1.inl"
#include "Reconstruction/auto/GameCore/Utilities/Functions.inl"
#include "Reconstruction/inc/GameCore/Game/Capabilities/Functions.hpp"

namespace GameCore::Game::Capabilities {

// Linux XP2 RVA 0x29656e0
bool Manager::HasCapability(const char * name) const {
    return name && HasCapability(GameCore::Utilities::MakeHash(name));
}

// Linux XP2 RVA 0x2965360
Manager::Manager(::Database::IDatabaseConnection1* database) {
    Initialize(database);
}

// Linux XP2 RVA 0x29653b0
void Manager::Initialize(::Database::IDatabaseConnection1* database) {
    m_Capabilities.clear();
    m_kSharedPlayerAllowances.clear();
    if (database) {
        const char* const szCountSQL = "SELECT Count(*) FROM GameCapabilities";
        const char* const szSQL = "SELECT T.Hash FROM GameCapabilities GC INNER JOIN Types T on GC.GameCapability = T.Type";
        Database::QueryPtr qCapabilityCount(database->Query(szCountSQL, -1));
        Database::QueryPtr qManager(database->Query(szSQL, -1));
        if (qCapabilityCount && qManager && qCapabilityCount->Step()) {
            const int size = qCapabilityCount->GetInt(0);
            m_Capabilities.reserve(size);
            while (qManager->Step()) {
                const uint uiHash = qManager->GetInt(0);
                m_Capabilities.push_back(Instance(uiHash));
            }
        }
        ASL::StdLib::Sort::sort(m_Capabilities.begin(), m_Capabilities.end());
    }
}

// Linux XP2 RVA 0x2965530
void Manager::IntializePlayerAllowances() {
    GameCore::Interfaces::IEngineUtility1* pkIApp = Context::Globals::GetEngineUtility();
    if (pkIApp) {
        m_kSharedPlayerAllowances.clear();
        PlayerAllowances kPlayerAllowances;
        for (auto& kCapability : m_Capabilities) {
            kPlayerAllowances.ClearTo(65, AllowanceTypes::Full);
            for (PlayerTypes ePlayer : GameCore::Configuration::Game::GetInstance().GetParticipantsIDs()) {
                AllowanceTypes eAllowance = pkIApp->GetCapabilityAllowance(ePlayer, kCapability.GetType());
                kPlayerAllowances.Set(ePlayer, eAllowance);
            }
            kCapability.SetAllowances(GetSharedAllowance(kPlayerAllowances));
        }
    }
}

// Linux XP2 RVA 0x2965520
void Manager::Initialize(Game::IInstance*) {
    IntializePlayerAllowances();
}

// Linux XP2 RVA 0x2965670
const PlayerAllowances* Manager::GetSharedAllowance(const PlayerAllowances& allowances) {
    for (const auto& shared : m_kSharedPlayerAllowances)
        if (shared == allowances) return &shared;
    m_kSharedPlayerAllowances.push_back(allowances);
    return &m_kSharedPlayerAllowances.back();
}

// Linux XP2 RVA 0x2965700
bool Manager::HasCapability(uint32_t hash) const {
    const auto range = std::equal_range(m_Capabilities.begin(), m_Capabilities.end(), hash, InstanceComparator{});
    return range.first != range.second;
}

// Linux XP2 RVA 0x2965760
AllowanceTypes Manager::GetAllowance(PlayerTypes player, uint32_t hash) const {
    const auto range = std::equal_range(m_Capabilities.begin(), m_Capabilities.end(), hash, InstanceComparator{});
    if (range.first != range.second) return range.first->GetAllowance(player);
    auto* engine = Context::Globals::GetEngineUtility();
    return engine ? engine->GetCapabilityAllowance(player, hash) : AllowanceTypes::None;
}

// Linux XP2 RVA 0x29657c0
const Manager& Manager::Get() {
    if (auto* context = Context::Globals::GetContext()) return *context->GetCapabilities();
    static const Manager ms_kEmpty(nullptr);
    return ms_kEmpty;
}

// Linux XP2 RVA 0x2965850
Manager& Manager::Edit() {
    if (auto* context = Context::Globals::EditContext()) return *context->EditCapabilities();
    static Manager ms_kEmpty(nullptr);
    return ms_kEmpty;
}

// Linux XP2 RVA 0x2965910
const Manager& Get() {
    return Manager::Get();
}

// Linux XP2 RVA 0x29652d0
void PlayerAllowances::Set(GameCore::PlayerTypes ePlayer, GameCore::AllowanceTypes eAllowance) {
    const auto index = static_cast<uint>(ePlayer);
    if (index < m_aAllowances.size()) m_aAllowances[index] = eAllowance;
}

// Linux XP2 RVA 0x29652f0
void PlayerAllowances::ClearTo(uint uiSize, GameCore::AllowanceTypes eAllowance) {
    m_aAllowances.assign(uiSize, eAllowance);
}

// Linux XP2 RVA 0x29658e0
const Manager& Manager::GetInstance() {
    return Get();
}

// Linux XP2 RVA 0x29658f0
bool Manager::HasInstance() {
    auto* context = Context::Globals::GetContext();
    return context && context->GetCapabilities();
}

// Linux XP2 RVA 0x2965930
bool HasInstance() {
    return Manager::HasInstance();
}

} // namespace GameCore::Game::Capabilities
