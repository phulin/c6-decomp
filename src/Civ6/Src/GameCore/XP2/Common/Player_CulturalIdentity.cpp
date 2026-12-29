#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_CulturalIdentity.h"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.h"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_EconomicManager.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeUtility.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Memory.h"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.h"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"
#include "Reconstruction/inc/String/Base.hpp"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "CivTech/Libs/String/Common/String_Buffer.h"
#include "CivTech/Libs/Types/Types_Array.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Types/Types_Pair.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Reconstruction/auto/Serialization/Functions.inl"
#include "Reconstruction/auto/Serialization/IStream.inl"
#include "Reconstruction/auto/Serialization/OStream.inl"

namespace Serialization {

static const int CurrentVersion = 10;

// Linux XP2 RVA 0x2a6b4b0
OStream& operator<<(OStream& stream, const GameCore::Player::CulturalIdentity& value) {
    stream << CurrentVersion;
    stream << value.m_iExtraCapitalPressureRadius;
    stream << value.m_xIdentityPerTurnForDomesticTradeRouteOrigin;
    stream << value.m_iMartialLawModifier;
    stream << value.m_iPostCombatForeignLoyalty;
    stream << value.m_iPostCombatLocalLoyalty;
    stream << value.m_iAdditionalGoldenAgePostCombatLoyalty;
    stream << value.m_iPostPillageForeignLoyalty;
    stream << value.m_iPostPillageLocalLoyalty;
    stream << value.m_iGetSkipFreeCityStep;
    stream << value.m_xForeignIdentityPerTurnFromNearbyGreatWorks;
    stream << value.m_xDomesticIdentityPerTurnFromNearbyGreatWorks;
    stream << value.m_xForeignIdentityPerTurnFromNearbyWonders;
    stream << value.m_xDomesticIdentityPerTurnFromNearbyWonders;
    stream << value.m_iAlwaysLoyalCoastalHomeContinentCount;
    return stream;
}

// Linux XP2 RVA 0x2a6b5b0
IStream& operator>>(IStream& stream, GameCore::Player::CulturalIdentity& value) {
    int version;
    stream >> version;
    stream >> value.m_iExtraCapitalPressureRadius;
    ReadVersioned(stream, value.m_xIdentityPerTurnForDomesticTradeRouteOrigin.edit(), version, 2, 0);
    ReadVersioned(stream, value.m_iMartialLawModifier, version, 3, 0);
    ReadVersioned(stream, value.m_iPostCombatForeignLoyalty, version, 4, 0);
    ReadVersioned(stream, value.m_iPostCombatLocalLoyalty, version, 4, 0);
    ReadVersioned(stream, value.m_iAdditionalGoldenAgePostCombatLoyalty, version, 10, 0);
    ReadVersioned(stream, value.m_iPostPillageForeignLoyalty, version, 5, 0);
    ReadVersioned(stream, value.m_iPostPillageLocalLoyalty, version, 5, 0);
    ReadVersioned(stream, value.m_iGetSkipFreeCityStep, version, 6, 0);
    ReadVersioned(stream, value.m_xForeignIdentityPerTurnFromNearbyGreatWorks, version, 7, 0);
    ReadVersioned(stream, value.m_xDomesticIdentityPerTurnFromNearbyGreatWorks, version, 7, 0);
    ReadVersioned(stream, value.m_xForeignIdentityPerTurnFromNearbyWonders, version, 9, 0);
    ReadVersioned(stream, value.m_xDomesticIdentityPerTurnFromNearbyWonders, version, 9, 0);
    ReadVersioned(stream, value.m_iAlwaysLoyalCoastalHomeContinentCount, version, 8, 0);
    return stream;
}

} // namespace Serialization

#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Reconstruction/inc/AutoVariable/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AiScoutUse.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_PseudoYield.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resolution.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitOperation.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Discussion.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Instance.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Graph.h"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "Civ6/Src/GameCore/Shared/Utilities.h"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"
#include "Civ6/Src/GameCore/Core/Common/City_IInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/CityOperations/City_Operations_Build.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Placement.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Power.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Resources.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Shared/SharedParameters.h"
#include "Civ6/Src/GameCore/Shared/Utilities_Queue.h"
#include "CivTech/Libs/Types/Types_BaseMath.h"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.h"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.parts/BuildQueue.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/City_CInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Citizens.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Combat.h"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.parts/CulturalIdentity.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Culture.parts/Culture.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Gold.h"
#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_BaseHandler.h"
#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_Request.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Trade.h"

namespace GameCore::Player {

// Linux XP2 RVA 0x2a6b840
CulturalIdentity::CulturalIdentity()
    : m_syncArchive(*this, AutoVariableString("Player::CulturalIdentity"), AutoVariable::GetSyncManager()),
      m_iExtraCapitalPressureRadius(AutoVariableString("m_iExtraCapitalPressureRadius"), m_syncArchive, 0, false),
      m_xIdentityPerTurnForDomesticTradeRouteOrigin(
          AutoVariableString("m_xIdentityPerTurnForDomesticTradeRouteOrigin"), m_syncArchive, FixedPointT<8>(0), false),
      m_iMartialLawModifier(AutoVariableString("m_iMartialLawModifier"), m_syncArchive, 0, false),
      m_iPostCombatForeignLoyalty(AutoVariableString("m_iPostCombatForeignLoyalty"), m_syncArchive, 0, false),
      m_iPostCombatLocalLoyalty(AutoVariableString("m_iPostCombatLocalLoyalty"), m_syncArchive, 0, false),
      m_iAdditionalGoldenAgePostCombatLoyalty(
          AutoVariableString("m_iAdditionalGoldenAgePostCombatLoyalty"), m_syncArchive, 0, false),
      m_iPostPillageForeignLoyalty(AutoVariableString("m_iPostPillageForeignLoyalty"), m_syncArchive, 0, false),
      m_iPostPillageLocalLoyalty(AutoVariableString("m_iPostPillageLocalLoyalty"), m_syncArchive, 0, false),
      m_iGetSkipFreeCityStep(AutoVariableString("m_iGetSkipFreeCityStep"), m_syncArchive, 0, false),
      m_xForeignIdentityPerTurnFromNearbyGreatWorks(
          AutoVariableString("m_xForeignIdentityPerTurnFromNearbyGreatWorks"), m_syncArchive, FixedPointT<8>(0), false),
      m_xDomesticIdentityPerTurnFromNearbyGreatWorks(
          AutoVariableString("m_xDomesticIdentityPerTurnFromNearbyGreatWorks"), m_syncArchive, FixedPointT<8>(0), false),
      m_xForeignIdentityPerTurnFromNearbyWonders(
          AutoVariableString("m_xForeignIdentityPerTurnFromNearbyWonders"), m_syncArchive, FixedPointT<8>(0), false),
      m_xDomesticIdentityPerTurnFromNearbyWonders(
          AutoVariableString("m_xDomesticIdentityPerTurnFromNearbyWonders"), m_syncArchive, FixedPointT<8>(0), false),
      m_iAlwaysLoyalCoastalHomeContinentCount(
          AutoVariableString("m_iAlwaysLoyalCoastalHomeContinentCount"), m_syncArchive, 0, false),
      m_pkPlayer() {}

} // namespace GameCore::Player

#include "Civ6/Src/GameCore/Core/Common/Player_Processor.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.hpp"
#include <cmath>

namespace GameCore::Player {

// Linux XP2 RVA 0x2a6bee0
void CulturalIdentity::Reset() {
    m_iExtraCapitalPressureRadius = 0;
    m_xIdentityPerTurnForDomesticTradeRouteOrigin = 0;
    m_iMartialLawModifier = 0;
    m_iPostCombatForeignLoyalty = 0;
    m_iPostCombatLocalLoyalty = 0;
    m_iAdditionalGoldenAgePostCombatLoyalty = 0;
    m_iPostPillageForeignLoyalty = 0;
    m_iPostPillageLocalLoyalty = 0;
    m_iGetSkipFreeCityStep = 0;
    m_xForeignIdentityPerTurnFromNearbyGreatWorks = 0;
    m_xDomesticIdentityPerTurnFromNearbyGreatWorks = 0;
    m_xForeignIdentityPerTurnFromNearbyWonders = 0;
    m_xDomesticIdentityPerTurnFromNearbyWonders = 0;
    m_iAlwaysLoyalCoastalHomeContinentCount = 0;
}

// Linux XP2 RVA 0x2a6c050
void CulturalIdentity::Uninitialize() {
    m_syncArchive.SetID(UINT32_MAX);
}

// Linux XP2 RVA 0x2a6c1d0
void CulturalIdentity::ChangeExtraCapitalPressureRadius(int iChange) {
    m_iExtraCapitalPressureRadius += iChange;
}

// Linux XP2 RVA 0x2a6c1f0
GameCore::FixedPoint CulturalIdentity::GetIdentityPerTurnForDomesticTradeRouteOrigin() const {
    return m_xIdentityPerTurnForDomesticTradeRouteOrigin.get();
}

// Linux XP2 RVA 0x2a6c210
void CulturalIdentity::ChangeIdentityPerTurnForTradeRouteOrigin(GameCore::FixedPoint xChange) {
    m_xIdentityPerTurnForDomesticTradeRouteOrigin += xChange;
}

// Linux XP2 RVA 0x2a6c1b0
int CulturalIdentity::GetCapitalPressureRadius() const {
    const int radius = Context::Globals::GetParameters()->CAPITAL_IDENTITY_PRESSURE_TILE_RADIUS_MAXIUMUM_BASE()
        + m_iExtraCapitalPressureRadius.get();
    return std::max(0, radius);
}

// Linux XP2 RVA 0x2a6be70
void CulturalIdentity::Initialize(GameCore::Player::Instance * pkPlayer) {
    m_pkPlayer = pkPlayer;
    m_syncArchive.SetID(ComponentID(GetPlayer().GetID(), 0, ComponentID::PLAYER_CULTURALIDENTITY).GetBits());
    Reset();
}

} // namespace GameCore::Player

#include "Reconstruction/inc/AutoVariableBodies.hpp"

namespace GameCore::Player {

// Linux XP2 RVA 0x2a6c250
GameCore::FixedPoint CulturalIdentity::GetCivWideLoyaltyPerCivilian() const {
    GameCore::FixedPoint result(Context::Globals::GetParameters()->CITIZEN_IDENTITY_PRESSURE_BASE());
    if (m_pkPlayer != nullptr) {
        if (m_pkPlayer->GetCities().GetCapitalCity()) {
            result += m_pkPlayer->GetCities().GetCapitalCity()->GetCulturalIdentity().GetExtraIdentityPerTurnPerCitizen();
        }
        const int excessScore = m_pkPlayer->GetDynamicProperties().GetVariant(0xdee04aeeu);
        if (excessScore <= 10) {
            result += GameCore::FixedPoint(
                Context::Globals::GetParameters()->LOYALTY_FROM_EXCESS_SCORE_MULTIPLIER() * excessScore);
        } else {
            result += GameCore::FixedPoint(
                Context::Globals::GetParameters()->LOYALTY_FROM_EXCESS_SCORE_MULTIPLIER()
                * (std::sqrt(excessScore - 9.75f) + 9.5f));
        }
    }
    return result;
}

} // namespace GameCore::Player
