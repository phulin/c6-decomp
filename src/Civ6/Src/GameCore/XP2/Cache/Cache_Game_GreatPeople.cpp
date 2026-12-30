#include "Civ6/Src/GameCore/Shared/ToString_Helpers.h"
#include "Civ6/Src/GameCore/Core/Cache/Cache_Context_Instance.h"
#include "EASTL/vector.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_GreatPeople.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatPersonClass.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GreatPeople.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/Shared/Optional.h"
#include "Civ6/Src/GameCore/Shared/Random.h"
#include "Civ6/Src/GameCore/Shared/Utilities_WeightedVector.h"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"
#include "CivTech/Libs/String/Common/String_Base.h"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "CivTech/Libs/String/Common/String_Buffer.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Types/Types_Pair.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "CivTech/Libs/Platform/Common/Platform_Memory.h"
#include "CivTech/Libs/Database/include/Database_Interfaces.h"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"

namespace GameCore::Cache::Game {

// Linux XP2 RVA 0x2757bd0
void GreatPeople::Initialize(const GameCore::Game::GreatPeople* pkGame, bool) { Fill(pkGame, m_kValues, ::GameCore::Cache::FullCopy); }

// Linux XP2 RVA 0x2757be0
void GreatPeople::Fill(const GameCore::Game::GreatPeople* pkGame, Values& kValues, bool) {
    kValues.m_vkPresentTimeline.clear();
    for (const auto& kSource : pkGame->m_vPresentTimeline.get()) {
        const auto* pkClass = Definitions::GetGreatPersonClassDefinitions().Find(static_cast<uint>(kSource.m_eClass));
        if (!pkClass || !pkClass->IsAvailableInTimeline()) continue;
        GameCore::GameGreatPeople::Reflection::TimelineEntry1 kEntry;
        kEntry.m_eIndividual = kSource.m_eIndividual;
        kEntry.m_eClass = kSource.m_eClass;
        kEntry.m_eEra = kSource.m_eEra;
        kEntry.m_iCost = kSource.m_iCost;
        kEntry.m_eClaimant = kSource.m_eClaimant;
        kEntry.m_iTurnGranted = kSource.m_iTurnGranted;
        pkGame->GetActionNameText(kSource.m_eIndividual, kEntry.m_sActionNameText, false);
        pkGame->GetActionUsageText(kSource.m_eIndividual, kEntry.m_sActionUsageText, false);
        pkGame->GetActionEffectText(kSource.m_eIndividual, kEntry.m_sActionEffectText, false);
        pkGame->GetPassiveNameText(kSource.m_eIndividual, kEntry.m_sPassiveNameText);
        pkGame->GetPassiveEffectText(kSource.m_eIndividual, kEntry.m_sPassiveEffectText);
        kValues.m_vkPresentTimeline.push_back(kEntry);
    }

    const auto& vPast = pkGame->m_vPastTimeline.get();
    const uint uiCount = vPast.size();
    kValues.m_vkPastTimeline.resize(uiCount);
    auto* pkEntry = kValues.m_vkPastTimeline.data();
    for (uint i = 0; i < uiCount; ++i, ++pkEntry) {
        const auto& kSource = vPast[i];
        pkEntry->m_eIndividual = kSource.m_eIndividual;
        pkEntry->m_eClass = kSource.m_eClass;
        pkEntry->m_eEra = kSource.m_eEra;
        pkEntry->m_iCost = kSource.m_iCost;
        pkEntry->m_eClaimant = kSource.m_eClaimant;
        pkEntry->m_iTurnGranted = kSource.m_iTurnGranted;
        pkGame->GetActionNameText(kSource.m_eIndividual, pkEntry->m_sActionNameText, true);
        pkGame->GetActionUsageText(kSource.m_eIndividual, pkEntry->m_sActionUsageText, true);
        pkGame->GetActionEffectText(kSource.m_eIndividual, pkEntry->m_sActionEffectText, true);
        pkGame->GetPassiveNameText(kSource.m_eIndividual, pkEntry->m_sPassiveNameText);
        pkGame->GetPassiveEffectText(kSource.m_eIndividual, pkEntry->m_sPassiveEffectText);
    }
}

// Linux XP2 RVA 0x2757e10
void GreatPeople::Update(const GameCore::Game::GreatPeople* pkGame, bool, bool bSyncCheck) {
    if (bSyncCheck) Check(pkGame, m_kValues);
    Fill(pkGame, m_kValues, ::GameCore::Cache::FullCopy);
}

// Linux XP2 RVA 0x2757e90
bool GreatPeople::Values::operator==(const Values& rhs) const {
    if (m_vkPresentTimeline.size() != rhs.m_vkPresentTimeline.size()) return false;
    if (m_vkPastTimeline.size() != rhs.m_vkPastTimeline.size()) return false;
    for (uint i = 0; i < m_vkPresentTimeline.size(); ++i)
        if (m_vkPresentTimeline[i] != rhs.m_vkPresentTimeline[i]) return false;
    for (uint i = 0; i < m_vkPastTimeline.size(); ++i)
        if (m_vkPastTimeline[i] != rhs.m_vkPastTimeline[i]) return false;
    return true;
}

// Linux XP2 RVA 0x2757f90
void GreatPeople::Update(const TimelineVector& vkPresentTimeline, const TimelineVector& vkPastTimeline) {
    m_kValues.m_vkPresentTimeline = vkPresentTimeline;
    m_kValues.m_vkPastTimeline = vkPastTimeline;
}

GreatPeople::GreatPeople() = default;
}

namespace GameCore::Cache::Game {
GreatPeople::~GreatPeople() = default;
}

namespace GameCore::Cache::Game {

// Linux XP2 RVA 0x2758070
bool GreatPeople::CanPatronizePerson(GameCore::PlayerTypes ePlayer, GameCore::GreatPersonIndividualTypes eIndividual, GameCore::YieldTypes eYield) const {
    return GameCore::Game::GreatPeople::Get().CanPatronizePerson(ePlayer, eIndividual, eYield);
}

// Linux XP2 RVA 0x2757fe0
bool GreatPeople::CanRecruitPerson(GameCore::PlayerTypes ePlayer, GameCore::GreatPersonIndividualTypes eIndividual) const {
    return GameCore::Game::GreatPeople::Get().CanRecruitPerson(ePlayer, eIndividual);
}

// Linux XP2 RVA 0x2758020
bool GreatPeople::CanRejectPerson(GameCore::PlayerTypes ePlayer, GameCore::GreatPersonIndividualTypes eIndividual) const {
    return GameCore::Game::GreatPeople::Get().CanRejectPerson(ePlayer, eIndividual);
}

// Linux XP2 RVA 0x27580f0
int GreatPeople::CountPeopleReceivedByPlayer(GameCore::GreatPersonClassTypes eClass, GameCore::PlayerTypes ePlayer) const {
    return GameCore::Game::GreatPeople::Get().CountPeopleReceivedByPlayer(eClass, ePlayer);
}

// Linux XP2 RVA 0x2758120
void GreatPeople::GetPastTimeline(GameCore::Cache::Game::GreatPeople::TimelineVector & kTimeline) const {
    kTimeline = m_kValues.m_vkPastTimeline;
}

// Linux XP2 RVA 0x2758040
int GreatPeople::GetPatronizeCost(GameCore::PlayerTypes ePlayer, GameCore::GreatPersonIndividualTypes eIndividual, GameCore::YieldTypes eYield) const {
    return GameCore::Game::GreatPeople::Get().GetPatronizeCost(ePlayer, eIndividual, eYield);
}

// Linux XP2 RVA 0x2757fc0
int GreatPeople::GetRecruitCost(GameCore::PlayerTypes ePlayer, GameCore::GreatPersonIndividualTypes eIndividual) const {
    return GameCore::Game::GreatPeople::Get().GetRecruitCost(ePlayer, eIndividual);
}

// Linux XP2 RVA 0x2758000
int GreatPeople::GetRejectCost(GameCore::PlayerTypes ePlayer, GameCore::GreatPersonIndividualTypes eIndividual) const {
    return GameCore::Game::GreatPeople::Get().GetRejectCost(ePlayer, eIndividual);
}

// Linux XP2 RVA 0x2758110
void GreatPeople::GetTimeline(GameCore::Cache::Game::GreatPeople::TimelineVector & kTimeline) const {
    kTimeline = m_kValues.m_vkPresentTimeline;
}

} // namespace GameCore::Cache::Game

#ifdef _MSC_VER
namespace GameCore::Cache::Game {

::String::Basic GreatPeople::GetEarnConditionsText(PlayerTypes player, GreatPersonIndividualTypes individual) const {
    ::String::Basic text;
    GameCore::Game::GreatPeople::Get().GetEarnConditionsText(player, individual, text);
    return text;
}

} // namespace GameCore::Cache::Game
#endif

namespace GameCore::Cache::Game {

// Linux XP2 RVA 0x2757e00
void GreatPeople::Uninitialize() {}

// Linux XP2 RVA 0x2757e40
void GreatPeople::Check(const GameCore::Game::GreatPeople* pkGame, const Values&) {
    Values kValues;
    Fill(pkGame, kValues, ::GameCore::Cache::FullCopy);
}

} // namespace GameCore::Cache::Game
