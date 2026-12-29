#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Route.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/Array.inl"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_EconomicManager.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeUtility.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Memory.h"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.h"
#include "Reconstruction/inc/String/Base.hpp"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "CivTech/Libs/String/Common/String_Buffer.h"
#include "CivTech/Libs/Types/Types_Array.h"
#include "CivTech/Libs/Types/Types_Pair.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.hpp"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/auto/GameCore/Definitions/Functions.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Reconstruction/auto/GameCore/Utilities/Functions.inl"
#include "Reconstruction/auto/Serialization/Functions.inl"
#include "Reconstruction/auto/Serialization/IStream.inl"
#include "Reconstruction/auto/Serialization/OStream.inl"

namespace Serialization {

static const int CurrentVersion = 4;

// Linux XP2 RVA 0x2c113f0
OStream& operator<<(OStream& stream, const GameCore::Trade::Route& value) {
    stream << CurrentVersion;
    stream << value.m_iID;
    stream << value.m_iStartTurn;
    stream << value.m_kTraderUnit;
    stream << value.m_eResourceType;
    stream << value.m_iResourceQuantity;
    stream << value.m_Origin;
    stream << value.m_Destination;
    WriteIndexHashArray(stream, value.m_axOriginYields.begin(),
                        GameCore::Definitions::GetYieldDefinitions());
    WriteIndexHashArray(stream, value.m_axDestinationYields.begin(),
                        GameCore::Definitions::GetYieldDefinitions());
    return stream;
}

// Linux XP2 RVA 0x2c114b0
IStream& operator>>(IStream& stream, GameCore::Trade::Route& value) {
    int version;
    stream >> version;
    stream >> value.m_iID;
    stream >> value.m_iStartTurn;
    stream >> value.m_kTraderUnit;

    if (version <= 2) {
        eastl::vector<FixedPointT<8>, eastl::allocator> oldYields;
        oldYields.resize(GameCore::Definitions::GetYieldDefinitions().GetCount());
        ReadIndexHashArrayVersioned(stream, oldYields.begin(),
                                    GameCore::Definitions::GetYieldDefinitions(),
                                    version, 2, 0);
        ReadIndexHashArrayVersioned(stream, oldYields.begin(),
                                    GameCore::Definitions::GetYieldDefinitions(),
                                    version, 2, 0);
    }

    stream >> value.m_eResourceType;
    stream >> value.m_iResourceQuantity;
    ReadVersioned(stream, value.m_Origin, version, 3, GameCore::Player::CityID());
    ReadVersioned(stream, value.m_Destination, version, 3, GameCore::Player::CityID());
    ReadIndexHashArrayVersioned(stream, value.m_axOriginYields.begin(),
                                GameCore::Definitions::GetYieldDefinitions(),
                                version, 4, 0);
    ReadIndexHashArrayVersioned(stream, value.m_axDestinationYields.begin(),
                                GameCore::Definitions::GetYieldDefinitions(),
                                version, 4, 0);
    return stream;
}

} // namespace Serialization

#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/XP2/Common/Boost_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Route_Builder.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Trade.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_MakeTradeRoute.h"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Economic.h"
#include "Reconstruction/inc/GameCore/Rules/Economic/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Instance.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Graph.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.h"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "Civ6/Src/GameCore/Shared/Utilities.h"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"
#include "Civ6/Src/GameCore/Core/Common/City_IInstance.h"
#include "Civ6/Src/GameCore/Shared/Base/CityOperations/City_Operations_Build.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Power.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Resources.h"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress_Resolutions.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Shared/SharedParameters.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_BaseHandler.h"
#include "Civ6/Src/GameCore/Shared/Utilities_Queue.h"
#include "CivTech/Libs/Types/Types_BaseMath.h"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.h"
#include "Civ6/Src/GameCore/XP2/Common/Combat_Results.h"
#include "Reconstruction/inc/GameCore/Interfaces/ILoggingManager1.hpp"
#include "Reconstruction/inc/GameCore/Interfaces/ILogFile1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Boost.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BoostName.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_ValidResource.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Government.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernmentTier.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Policy.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.h"
#include "Reconstruction/inc/GameCore/Game/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Techs.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Culture.h"
#include "Reconstruction/inc/GameCore/Map/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.h"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Influence.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Treasury.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Reconstruction/inc/GameCore/Rules/Units/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Units.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
#include "Reconstruction/inc/GameCore/Rules/Districts/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Builder.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_RequirementSet.h"
#include "Reconstruction/inc/GameEffects/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_RequirementSystem.h"
#include "Civ6/Src/GameCore/Shared/Signals.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Player.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GameSpeed.h"
#include "Reconstruction/inc/GameCore/Types/Functions.hpp"
#include "CivTech/Libs/Telemetry/src/Telemetry.h"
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
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomAgendaForCivic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Visibility.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Initializer.h"
#include "Reconstruction/src/GameCore/Message/Functions.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Governors.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_GreatPeoplePoints.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Signals.h"

namespace GameCore::Trade {

// Linux XP2 RVA 0x2c11b40
String::Basic Route::toLogString() const {
    String::Basic retValue("");
    String::Basic temp("");
    retValue.Format("Resource %d (x%d)", static_cast<int>(m_eResourceType), m_iResourceQuantity);
    retValue.Append(",Origin Yields");
    const uint numYields = Definitions::GetYieldDefinitions().GetCount();
    for (uint i = 0; i < numYields; ++i) {
        temp.Format(",%.2f", GetOriginYieldAmount(static_cast<YieldTypes>(i)).AsFloat());
        retValue.Append(temp);
    }
    retValue.Append(",Destination Yields");
    for (uint i = 0; i < numYields; ++i) {
        temp.Format(",%.2f", GetDestinationYieldAmount(static_cast<YieldTypes>(i)).AsFloat());
        retValue.Append(temp);
    }
    return retValue;
}

} // namespace GameCore::Trade

// Linux XP2 RVA 0x2c11a20
GameCore::ResourceTypes GameCore::Trade::Route::GetResourceTypeAttached() const { return m_eResourceType; }

namespace GameCore::Trade {

// Linux XP2 RVA 0x2c116d0
Route::Route()
    : m_iID(-1), m_iStartTurn(-1), m_eResourceType(ResourceTypes::NO_RESOURCE),
      m_iResourceQuantity(0), m_bFinalizing(false) {
    const auto count = Definitions::GetYieldDefinitions().GetCount();
    m_axOriginYields.assign(count, FixedPoint(0));
    m_axDestinationYields.assign(count, FixedPoint(0));
}

// Linux XP2 RVA 0x2c117c0
void Route::Initialize(int id, int startTurn, Player::UnitID traderUnit, Player::CityID origin, Player::CityID destination) {
    m_iID = id;
    m_iStartTurn = startTurn;
    m_kTraderUnit = traderUnit;
    m_Origin = origin;
    m_Destination = destination;
    const auto count = Definitions::GetYieldDefinitions().GetCount();
    m_axOriginYields.assign(count, FixedPoint(0));
    m_axDestinationYields.assign(count, FixedPoint(0));
    m_bFinalizing = false;
}

// Linux XP2 RVA 0x2c11a40
void Route::SetResourceAttached(ResourceTypes type, int amount) {
    m_eResourceType = type;
    m_iResourceQuantity = amount;
}

// Linux XP2 RVA 0x2c11860
void Route::AdjustOriginYieldAmount(YieldTypes yield, FixedPoint xChange) {
    const auto index = static_cast<unsigned>(yield);
    if (index < m_axOriginYields.size())
        m_axOriginYields[index] += xChange;
}

// Linux XP2 RVA 0x2c11920
FixedPoint Route::GetOriginYieldAmount(YieldTypes yield) const {
    return Rules::Economic::Get().CalculateTradeRouteOriginYield(m_Origin, m_Destination, yield, m_eResourceType, false);
}

// Linux XP2 RVA 0x2c11cb0
FixedPoint Route::GetOriginYieldBonus(YieldTypes yield) const {
    FixedPoint bonus(0);
    const auto index = static_cast<unsigned>(yield);
    if (m_axOriginYields.size() > index) bonus += m_axOriginYields[index];
    return bonus;
}

// Linux XP2 RVA 0x2c118c0
void Route::AdjustDestinationYieldAmount(YieldTypes yield, FixedPoint xChange) {
    const auto index = static_cast<unsigned>(yield);
    if (index < m_axDestinationYields.size())
        m_axDestinationYields[index] += xChange;
}

// Linux XP2 RVA 0x2c119a0
FixedPoint Route::GetDestinationYieldAmount(YieldTypes yield) const {
    return Rules::Economic::Get().CalculateTradeRouteDestinationYield(m_Origin, m_Destination, yield, m_eResourceType, false);
}

} // namespace GameCore::Trade

// Linux XP2 RVA 0x2c11d50
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Trade::Route & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}

namespace GameCore::Trade {
Route::~Route() = default;
}

// Linux XP2 RVA 0x2c11a30
int GameCore::Trade::Route::GetResourceAmountAttached() const { return m_iResourceQuantity; }

namespace GameCore::Trade {

// Linux XP2 RVA 0x2c11a50
AutoVariableString Route::toString() const {
    AutoVariableString text;
    text.reserve(0x100);
    text.sprintf("m_iID = %i, m_iStartTurn = %i, m_kTraderUnit.GetOwner() = %i, m_kTraderUnit.GetID() = %i, m_eResourceType = %i, m_iResourceQuantity = %i, m_Origin.GetOwner() = %i, m_Origin.GetID() = %i, m_Destination.GetOwner() = %i, m_Destination.GetID() = %i",
        m_iID, m_iStartTurn, m_kTraderUnit.GetOwner(), m_kTraderUnit.GetID(), m_eResourceType,
        m_iResourceQuantity, m_Origin.GetOwner(), m_Origin.GetID(), m_Destination.GetOwner(),
        m_Destination.GetID());
    return text;
}

// Linux XP2 RVA 0x2c11d00
FixedPoint Route::GetDestinationYieldBonus(YieldTypes yield) const {
    FixedPoint bonus(0);
    const auto index = static_cast<unsigned>(yield);
    if (index < m_axDestinationYields.size()) bonus += m_axDestinationYields[index];
    return bonus;
}

} // namespace GameCore::Trade
