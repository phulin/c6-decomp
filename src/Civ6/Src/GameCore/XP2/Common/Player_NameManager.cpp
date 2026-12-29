#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_NameManager.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/Array.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_EconomicManager.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeUtility.parts/BehaviorTreePriority.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/IndexList.inl"
#include "Civ6/Src/GameCore/Shared/Random.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Memory.inl"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.parts/StaticHeapAllocator.inl"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/FastDelegate2.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchivePriority.inl"
#include "Reconstruction/src/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableDestructor.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableConstructor.inl"
#include "CivTech/Libs/Types/Types_Array.parts/StaticArray.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorAt.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorCapacity.inl"
#include "CivTech/Libs/Types/Types_Pair.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.inl"
#include "Reconstruction/auto/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchiveHeader.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/OldPromiseData_Do_Not_Use.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/PromiseData.auto.inl"
#include "Reconstruction/auto/Serialization/Functions.inl"
#include "Reconstruction/auto/Serialization/IStream.inl"
#include "Reconstruction/auto/Serialization/OStream.inl"

namespace Serialization {

static const int CurrentVersion = 2;

// Linux XP2 RVA 0x2b54eb0
OStream& operator<<(OStream& stream, const GameCore::Player::NameManager& value) {
    stream << CurrentVersion;
    const auto& usage = value.m_aiCitizenNameUsageCount.get();
    stream << static_cast<unsigned>(usage.size());
    WriteArray(stream, &usage.front(), usage.size());
    return stream;
}

// Linux XP2 RVA 0x2b54f20
IStream& operator>>(IStream& stream, GameCore::Player::NameManager& value) {
    value.m_aiCitizenNameUsageCount.edit().clear();
    int version = 0;
    stream >> version;
    int count = 0;
    if (version == 1) {
        stream >> count;
        ::Types::Vector<short, ::Types::LinearAlloc::Default<1, 0>> oldUsage;
        oldUsage.push_back_copy(0, count);
        ReadArray(stream, &oldUsage.front(), count);
    }
    stream >> count;
    value.m_aiCitizenNameUsageCount.edit().push_back_copy(0, count);
    ReadArray(stream, &value.m_aiCitizenNameUsageCount.edit().front(), count);
    value.PadNameUsageCount();
    return stream;
}

} // namespace Serialization

#include "Reconstruction/src/GameCore/Definition/CivilizationCitizenNames.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Instance.parts/Instance.inl"
#include <cstring>
#include "Reconstruction/inc/AutoVariable/Functions.hpp"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollection.inl"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Utilities_WeightedVector.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Player.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AiScoutUse.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_PseudoYield.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resolution.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitOperation.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Discussion.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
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
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_Gossip_Manager.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Trade_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress.h"
#include "Civ6/Src/GameCore/XP2/Common/Emergency_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Formation_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Game_Capabilities.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Route.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Sight.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Value_Manager.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Mod_Manager.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Graph.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantValue.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantMap.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.parts/Instance.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civilization.parts/CivilizationAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civilization.parts/CivilizationHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civilization.parts/CivilizationTraits.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civilization.parts/Civilization.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitAiInfoCollection.inl"
#include "Civ6/Src/GameCore/Shared/Optional.inl"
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
#include "Reconstruction/src/GameCore/PlotCoordDefault.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordXY.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordOperations.inl"
#include "CivTech/Libs/FileSystem/Common/Path_Buffer.inl"
#include "CivTech/Libs/Platform/Common/Platform_Atomics.inl"
#include "CivTech/Libs/Types/Types_BaseMath.inl"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.inl"
#include "CivTech/Libs/String/Common/String_Palette.inl"
#include "Reconstruction/src/String/TempT.inl"
#include "CivTech/Libs/Types/Types_List.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/ArrayVariant.auto.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Map.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Globals.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civilization.parts/Civilization.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.hpp"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.parts/PropertyManagerAccessor.hpp"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/auto/GameCore/Definitions/Functions.inl"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/StartingValues.auto.inl"
#include "Reconstruction/auto/GameCore/Utilities/Functions.inl"

namespace GameCore::Player {

// Linux XP2 RVA 0x2b55220
int NameManager::GetNextCitizenNameIndex(Random::RandomNumberDelegate* rndFcn, DiplomaticSourceTypes eSourceType) {
    String::BasicT<Platform::StaticHeapAllocator<5, 0>, String::ASCII> name;
    const auto& config = Context::Globals::GetContext()->GetConfiguration();
    const auto type = config.GetPlayerConfiguration(uint(m_pPlayer->GetID())).GetCivilizationTypeID();
    const auto& kCivs = Definitions::GetCivilizationDefinitions();
    const auto* const civilization = kCivs.Find(uint(type));
    const auto& names = civilization->GetCitizenNameCollection();
    int usage = 0;
    bool found = false;
    Utilities::WeightedVector<int, 50> candidates;
    uint count = names.GetCount();
    if (!count) return -1;

    count = count < m_aiCitizenNameUsageCount.get().size() ? count : m_aiCitizenNameUsageCount.get().size();
    while (!found) {
        for (uint i = 0; i < count; ++i) {
            if (m_aiCitizenNameUsageCount.get()[i] == usage) {
                if (eSourceType == DiplomaticSourceTypes::DIPLO_SOURCE_ALL_NAMES ||
                    (eSourceType == DiplomaticSourceTypes::DIPLO_SOURCE_FEMALE_ONLY && names.At(i)->IsFemale()) ||
                    (eSourceType == DiplomaticSourceTypes::DIPLO_SOURCE_MALE_ONLY && !names.At(i)->IsFemale()) ||
                    (eSourceType == DiplomaticSourceTypes::DIPLO_SOURCE_FEMALE_ANCIENT &&
                     names.At(i)->IsFemale() && !names.At(i)->IsModern()) ||
                    (eSourceType == DiplomaticSourceTypes::DIPLO_SOURCE_MALE_ANCIENT &&
                     !names.At(i)->IsFemale() && !names.At(i)->IsModern()) ||
                    (eSourceType == DiplomaticSourceTypes::DIPLO_SOURCE_FEMALE_MODERN &&
                     names.At(i)->IsFemale() && names.At(i)->IsModern()) ||
                    (eSourceType == DiplomaticSourceTypes::DIPLO_SOURCE_MALE_MODERN &&
                     !names.At(i)->IsFemale() && names.At(i)->IsModern())) {
                    candidates.push_back(static_cast<int>(i), 1);
                    found = true;
                }
            }
        }
        if (!found) ++usage;
    }
    if (candidates.size() > 0) {
        const int result = candidates.ChooseByWeight(rndFcn, "Choosing a Citizen Name");
        ++m_aiCitizenNameUsageCount.edit()[result];
        return result;
    }
    return -1;
}

// Linux XP2 RVA 0x2b550f0
NameManager::NameManager(Instance* pPlayer)
    : m_syncArchive(*this, "PlayerNameManager", AutoVariable::GetSyncManager()),
      m_aiCitizenNameUsageCount("m_aiCitizenNameUsageCount", m_syncArchive) {
    m_pPlayer = pPlayer;
}

// Linux XP2 RVA 0x2b55210
void NameManager::Uninitialize() {
    m_syncArchive.SetID(0xffffffffu);
}

// Linux XP2 RVA 0x2b551b0
void NameManager::Initialize() {
    const ComponentID id(m_pPlayer->GetID(), 0, ComponentID::PLAYER_CITYNAMEMANAGER);
    m_syncArchive.SetID(id.GetBits());
    m_aiCitizenNameUsageCount.edit().clear();
    PadNameUsageCount();
}

// Linux XP2 RVA 0x2b55040
void NameManager::PadNameUsageCount() {
    const auto& config = Context::Globals::GetContext()->GetConfiguration();
    const auto type = config.GetPlayerConfiguration(uint(m_pPlayer->GetID())).GetCivilizationTypeID();
    const auto& defs = Definitions::GetCivilizationDefinitions();
    const auto* civ = defs.Find(uint(type));
    if (!civ || !m_pPlayer->IsMajor()) return;
    const uint count = civ->GetCitizenNameCollection().GetCount();
    const uint used = m_aiCitizenNameUsageCount.get().size();
    if (used < count) m_aiCitizenNameUsageCount.edit().push_back_copy(0, count - used);
}

// Linux XP2 RVA 0x2b55510
const char* NameManager::GetNextCitizenName(Random::RandomNumberDelegate* rndFcn, DiplomaticSourceTypes eSourceType) {
    const int index = GetNextCitizenNameIndex(rndFcn, eSourceType);
    if (index < 0) return "";
    return GetCitizenNameFromIndex(index);
}

// Linux XP2 RVA 0x2b55540
const char * NameManager::GetCitizenNameFromIndex(int iIndex) const {
    const auto& config = Context::Globals::GetContext()->GetConfiguration();
    const auto type = config.GetPlayerConfiguration(uint(m_pPlayer->GetID())).GetCivilizationTypeID();
    const auto& defs = Definitions::GetCivilizationDefinitions();
    const auto* civ = defs.Find(uint(type));
    const auto& names = civ->GetCitizenNameCollection();
    if (iIndex < 0 || iIndex >= int(names.GetCount())) return "";
    return names.At(iIndex)->GetCitizenName();
}

// Linux XP2 RVA 0x2b555d0
int NameManager::GetIndexFromCitizenName(const char * szName) const {
    const auto& definitions = Definitions::GetCivilizationDefinitions();
    const auto type = Context::Globals::GetConfiguration()->GetPlayerConfiguration(uint(m_pPlayer->GetID())).GetCivilizationTypeID();
    const auto& names = definitions.Find(uint(type))->GetCitizenNameCollection();
    for (int i = 0; i < int(names.GetCount()); ++i)
        if (std::strcmp(szName, names.At(i)->GetCitizenName()) == 0) return i;
    return -1;
}

} // namespace GameCore::Player

#include "Reconstruction/inc/AutoVariableBodies.hpp"
