#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Instance.inl"
#include "Reconstruction/src/GameCore/Interfaces/IEngineUtility1.hpp"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/EngineUtilityAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Reconstruction/inc/GameCore/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Ai_Diplomatic.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Diplomatic.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Diplomacy_EventStream.h"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Item_Instance.h"
#include "Reconstruction/inc/Localization/String.hpp"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantValue.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantMap.inl"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticActions.parts/ActionEvalVector.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Diplomatic.parts/DiplomaticEvaluators.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Diplomatic.parts/Diplomatic.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticActions.parts/DiplomaticActionHandler.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticState.parts/DiplomaticState.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticState.parts/StateVector.inl"
#include "Reconstruction/src/GameCore/Definition/DefinitionCollectionWithTypeIndexIterators.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Item_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/IndexList.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticActions.parts/ActionEvalVector.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Diplomatic.parts/Diplomatic.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticActions.parts/DiplomaticActionHandler.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticState.parts/DiplomaticState.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticState.parts/DiplomaticTransition.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticState.parts/StateVector.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticState.parts/TriggeredTransition.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Item_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Player_Reflection.inl"
#include "Reconstruction/auto/Platform/Job.inl"
#include "CivTech/Libs/Platform/Common/Platform_JobManager.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Ai_Diplomatic.inl"

namespace GameCore::Cache::AI {

// Linux XP2 RVA 0x2706050
Diplomatic::Diplomatic(GameCore::Cache::Player::Instance * pkParent)
    : m_pkParent(pkParent) {}

// Linux XP2 RVA 0x27061b0
void Diplomatic::Update(const GameCore::Cache::PlayerDiplomacy::EventStream::Entry & kEventData, bool) {
    m_kValues = kEventData.m_kAIValues;
}

// Linux XP2 RVA 0x27061d0
int Diplomatic::GetDiplomaticStateIndex(GameCore::PlayerTypes ePlayer) const {
    return m_kValues.m_kVariants.m_iDiplomaticStateIndex[static_cast<int>(ePlayer)];
}

// Linux XP2 RVA 0x27061f0
int Diplomatic::GetDiplomaticScore(GameCore::PlayerTypes ePlayer) const {
    return m_kValues.m_kVariants.m_iDiplomaticScore[static_cast<int>(ePlayer)];
}

// Linux XP2 RVA 0x2706280
GameCore::AI::DiplomaticThreat Diplomatic::GetThreatFrom(GameCore::PlayerTypes ePlayer) const {
    return m_kValues.m_kVariants.m_iKnownThreat[static_cast<int>(ePlayer)];
}

// Linux XP2 RVA 0x27062a0
GameCore::AI::DiplomaticTrust Diplomatic::GetTrustFrom(GameCore::PlayerTypes ePlayer) const {
    return m_kValues.m_kVariants.m_iKnownTrust[static_cast<int>(ePlayer)];
}

} // namespace GameCore::Cache::AI

void GameCore::Cache::AI::Diplomatic::Uninitialize() {
}

namespace GameCore::Cache::AI {

// Linux XP2 RVA 0x2706210
std::vector<std::pair<FixedPointT<8>, Localization::String>, std::allocator<std::pair<FixedPointT<8>, Localization::String> > > Diplomatic::GetDiplomaticModifiers(GameCore::PlayerTypes player) const {
    GameCore::Context::Globals::GetEngineUtility()->GetGameCoreLock();
    auto diplomaticModifiers = GameCore::Context::Globals::GetPlayer(m_pkParent->GetID()).GetDiplomaticAI().GetDiplomaticModifiers(player);
    GameCore::Context::Globals::GetEngineUtility()->ReleaseGameCoreLock();
    return diplomaticModifiers;
}

} // namespace GameCore::Cache::AI

#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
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
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceCultureAI.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceScratch.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/HeroesAccess.inl"
#include "Reconstruction/src/GameCore/PlotCoordDefault.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordXY.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordOperations.inl"
#include "CivTech/Libs/Types/Types_BaseMath.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/StartingValues.auto.inl"

namespace GameCore::Cache::AI {

// Linux XP2 RVA 0x2706060
void Diplomatic::Initialize(const GameCore::AI::Diplomatic* pkSource, bool) { Update(pkSource, false); }

// Linux XP2 RVA 0x2706070
void Diplomatic::Update(const GameCore::AI::Diplomatic* pkDiplomaticAI, bool) {
    if (m_pkParent->WasEverAlive()) Fill(pkDiplomaticAI, m_kValues);
}

// Linux XP2 RVA 0x27060c0
void Diplomatic::Fill(const GameCore::AI::Diplomatic* pkDiplomaticAI, Values& kValues) {
    if (!pkDiplomaticAI->GetPlayer() || !pkDiplomaticAI->GetPlayer()->IsInitialized()) return;
    auto& kVariants = kValues.m_kVariants;
    for (int i = 0; i < 64; ++i) {
        const auto ePlayer = static_cast<PlayerTypes>(i);
        kVariants.m_iDiplomaticScore[i] = pkDiplomaticAI->GetDiplomaticScore(ePlayer);
        kVariants.m_iDiplomaticStateIndex[i] = pkDiplomaticAI->GetDiplomaticStateIndex(ePlayer);
        kVariants.m_iKnownThreat[i] = pkDiplomaticAI->GetOpponentThreatRatingOfMe(ePlayer);
        kVariants.m_iKnownTrust[i] = pkDiplomaticAI->GetOpponentTrustRatingOfMe(ePlayer);
    }
}

} // namespace GameCore::Cache::AI
