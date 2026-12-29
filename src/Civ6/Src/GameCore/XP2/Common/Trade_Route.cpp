#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Route.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/Array.inl"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.parts/FieldStreams.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "au/Serialization/GameCore/Trade/Route.cpp.h"

namespace Serialization {

static const int CurrentVersion_Trade_Route = 4;

// Linux XP2 RVA 0x2c113f0
OStream& operator<<(OStream& stream, const GameCore::Trade::Route& value) {
    stream << CurrentVersion_Trade_Route;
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

#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAccess.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/XP2/Common/Boost_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Route_Builder.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Trade.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_MakeTradeRoute.h"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Economic.h"
#include "Reconstruction/inc/GameCore/Rules/Economic/Functions.hpp"
#include "au/GameCore/Trade/Route.cpp.h"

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
