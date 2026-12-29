#include "EASTL/vector.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_Diplomacy.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Alliance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.h"
#include "Reconstruction/inc/GameCore/Rules/Economic/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Economic.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Continent.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Types.h"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"
#include "Civ6/Src/GameCore/Shared/Reflection_BaseInstance.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Parameters.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Configuration.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/EngineUtilityAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Logging.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/EditGame.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/ScriptSystem.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Alliance.parts/Alliance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollection.inl"
#include "Reconstruction/src/GameCore/Definition/DefinitionCollectionWithTypeIndexIterators.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitAiInfoCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.parts/DiplomaticRelationship.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/TradeParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/WaterDamageParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GlobalParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GlobalParametersDistrictValue.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GrievanceParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GarrisonParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/BuyPlotRange.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/EconomicParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/EraParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GlobalParametersTrade.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/BombardParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/BarbarianCampParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/DistrictPopulationParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/TreasuryParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GlobalParametersGoodyHut.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/RiverDefense.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GlobalParametersStrategy.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GlobalParametersCapture.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GlobalParametersTourism.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/CombatParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GlobalParametersUnitProduction.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/CostEscalation.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/OuterDefenseCooldown.inl"
#include "Civ6/Src/GameCore/Shared/Optional.inl"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.parts/StaticHeapAllocator.inl"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/FastDelegate1.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchivePriority.inl"
#include "Reconstruction/src/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableDestructor.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableConstructor.inl"
#include "Reconstruction/src/String/Base.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Reconstruction/src/String/Buffer.inl"
#include "Reconstruction/src/String/TempT.inl"
#include "CivTech/Libs/Types/Types_Array.parts/ArrayWrapper.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/BufferVector.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Default.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/FixedBuffer.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorLifetime.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorAt.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorCapacity.inl"
#include "CivTech/Libs/Types/Types_Pair.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.inl"
#include "Reconstruction/auto/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchiveHeader.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Globals.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Alliance.parts/Alliance.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.hpp"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.parts/PropertyManagerAccessor.hpp"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/auto/GameCore/Definitions/Functions.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.parts/DiplomaticRelations.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GlobalParameters.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.inl"

namespace GameCore::Cache::Game {

// Linux XP2 RVA 0x2747190
void DiplomaticRelations::Initialize(const GameCore::Game::DiplomaticRelations* pkGame, bool) { Fill(pkGame, m_kValues, C6_CACHE_FULL); }

// Linux XP2 RVA 0x27471a0
void DiplomaticRelations::Fill(const GameCore::Game::DiplomaticRelations* pkGame, Values& kValues, bool) {
    constexpr auto SCALING = static_cast<GameSpeed_ScalingTypes>(0xafc894aa);
    kValues.m_vkGameSpeedCache.m_iMin_War_or_Peace =
        Rules::Economic::Get().AdjustForGameSpeed(GameCore::Context::Globals::GetParameters()->DIPLOMACY_PEACE_MIN_TURNS(), SCALING);
    kValues.m_vkGameSpeedCache.m_iDenounce =
        Rules::Economic::Get().AdjustForGameSpeed(GameCore::Context::Globals::GetParameters()->DIPLOMACY_DENOUNCE_TIME_LIMIT(), SCALING);

    const uint uiLevels = GameCore::Context::Globals::GetParameters()->ALLIANCE_LEVEL_COUNT();
    const uint uiCount = Definitions::GetAllianceDefinitions().GetCount() * uiLevels;
    kValues.m_vkCurrentCache.resize(uiCount);
    auto* pkEntry = kValues.m_vkCurrentCache.data();
    for (uint i = 0; i < uiCount; ++i, ++pkEntry) {
        pkEntry->m_eAlliance = static_cast<AllianceTypes>(i / uiLevels);
        pkEntry->m_iLevel = i - i / uiLevels * uiLevels + 1;
        pkGame->GetAllianceTypeLevelEffectText(pkEntry->m_sAllEffectsText, pkEntry->m_eAlliance, pkEntry->m_iLevel, true);
        pkGame->GetAllianceTypeLevelEffectText(pkEntry->m_sSingleEffectsText, pkEntry->m_eAlliance, pkEntry->m_iLevel, false);
    }
}

// Linux XP2 RVA 0x27472c0
void DiplomaticRelations::Update(const GameCore::Game::DiplomaticRelations* pkGame, bool, bool bSyncCheck) {
    if (bSyncCheck) Check(pkGame, m_kValues);
    Fill(pkGame, m_kValues, C6_CACHE_FULL);
}

DiplomaticRelations::DiplomaticRelations() = default;
}

namespace GameCore::Cache::Game {
DiplomaticRelations::~DiplomaticRelations() = default;
}

namespace GameCore::Cache::Game {

// Linux XP2 RVA 0x2747420
int DiplomaticRelations::GetGrievanceChangePerTurn(GameCore::PlayerTypes eTarget, GameCore::PlayerTypes eInitiator) {
    return GameCore::Game::DiplomaticRelations::Edit().GetGrievanceChangePerTurn(eTarget, eInitiator);
}

// Linux XP2 RVA 0x27473f0
const GameCore::Cache::Game::GrievanceLogItem * DiplomaticRelations::GetGrievanceLogEntryByIndex(int iIndex) const {
    return GameCore::Game::DiplomaticRelations::Get().GetGrievanceLogEntryByIndex(iIndex);
}

// Linux XP2 RVA 0x2747410
int DiplomaticRelations::GetNumGrievanceLogEntries() const {
    return GameCore::Game::DiplomaticRelations::Get().GetNumGrievanceLogEntries();
}

// Linux XP2 RVA 0x27473e0
int DiplomaticRelations::GetDenounceTimeLimit() {
    return m_kValues.m_vkGameSpeedCache.m_iDenounce;
}

// Linux XP2 RVA 0x27473d0
int DiplomaticRelations::GetMinPeaceDuration() {
    return m_kValues.m_vkGameSpeedCache.m_iMin_War_or_Peace;
}

} // namespace GameCore::Cache::Game

#ifdef _MSC_VER
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.h"
namespace GameCore::Cache::Game {

::String::Basic DiplomaticRelations::GetAllianceBenefitsString(AllianceTypes type, int level, bool previous) const {
    const int levels = GameCore::Context::Globals::GetParameters()->ALLIANCE_LEVEL_COUNT();
    if (static_cast<int>(type) < 0 || level < 1 || level > levels) return {};
    const uint index = static_cast<uint>(type) * levels + level - 1;
    if (index >= m_kValues.m_vkCurrentCache.size()) return {};
    const auto& entry = m_kValues.m_vkCurrentCache.at(index);
    return previous ? entry.m_sAllEffectsText : entry.m_sSingleEffectsText;
}

::String::Basic DiplomaticRelations::GetGrievanceChangeTooltip(PlayerTypes target, PlayerTypes initiator) {
    return GameCore::Game::DiplomaticRelations::Edit().GetGrievanceChangeTooltip(target, initiator);
}

} // namespace GameCore::Cache::Game
#endif

namespace GameCore::Cache::Game {

// Linux XP2 RVA 0x27472b0
void DiplomaticRelations::Uninitialize() {}

// Linux XP2 RVA 0x27472f0
void DiplomaticRelations::Check(const GameCore::Game::DiplomaticRelations* pkGame, const Values&) {
    Values kValues;
    Fill(pkGame, kValues, C6_CACHE_FULL);
}

} // namespace GameCore::Cache::Game
