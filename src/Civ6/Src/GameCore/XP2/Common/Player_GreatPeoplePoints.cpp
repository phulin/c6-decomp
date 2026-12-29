#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatPersonClass.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.parts/ParentPtr.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_GreatPeoplePoints.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/Array.inl"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/Enum.inl"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.parts/FieldStreams.inl"
#include "Reconstruction/inc/Serialization/Functions.hpp"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "au/Serialization/GameCore/Player/GreatPeoplePoints.cpp.h"
#include "au/Serialization/GameCore/Player/GreatPersonEarnedBoost.cpp.h"
#include "Reconstruction/inc/c6elems.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Sight.h"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.parts/FAutoArchiveClassContainer.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableConstructor.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableDestructor.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AiScoutUse.h"
#include "au/GameCore/Player/GreatPeoplePoints.cpp.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "Reconstruction/inc/AutoVariable/Functions.hpp"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.hpp"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Citizens.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building_GreatPersonPoint.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_CivilizationLevel.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District_CitizenGreatPersonPoint.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District_GreatPersonPoint.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project_GreatPersonPoint.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_PseudoYield.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Converter.h"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GreatPeople.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Bonuses.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/CultureAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.h"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.parts/Type.inl"
#include "Reconstruction/inc/GameCore/Rules/Economic/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Economic.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_GreatPerson.h"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include <algorithm>
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "au/GameCore/Player/YieldChangePerEarnedGreatPersonClassOnResourceType.cpp.h"
#include "au/GameCore/Player/GreatPersonEarnedBoost.cpp.h"

namespace Serialization {

static const int CurrentVersion = 13;

// Linux XP2 RVA 0x2b10b30
OStream& operator<<(OStream& stream, const GameCore::Player::YieldChangePerEarnedGreatPersonClassOnResourceType& value) {
    stream << CurrentVersion;
    stream << value.m_eYield;
    stream << value.m_eGreatPersonClass;
    stream << value.m_eResource;
    stream << value.m_iAmount;
    return stream;
}

// Linux XP2 RVA 0x2b10b90
IStream& operator>>(IStream& stream, GameCore::Player::YieldChangePerEarnedGreatPersonClassOnResourceType& value) {
    int version;
    stream >> version;
    stream >> value.m_eYield;
    stream >> value.m_eGreatPersonClass;
    stream >> value.m_eResource;
    stream >> value.m_iAmount;
    return stream;
}

// Linux XP2 RVA 0x2b10bf0
OStream& operator<<(OStream& stream, const GameCore::Player::GreatPersonEarnedBoost& value) {
    stream << CurrentVersion;
    stream << value.m_eGreatPersonClass;
    stream << value.m_bTechBoost;
    stream << value.m_bOtherPlayers;
    return stream;
}

// Linux XP2 RVA 0x2b10cb0
OStream& operator<<(OStream& stream, const GameCore::Player::GreatPeoplePoints& value) {
    stream << CurrentVersion;

    const GameCore::PlayerTypes player = value.m_pPlayer != nullptr
        ? value.GetPlayer().GetID() : GameCore::PlayerTypes::NO_PLAYER;
    EnumToStream<GameCore::PlayerTypes>(stream, player);

    WriteIndexHashArray(stream, value.m_axPointsTotal.get().begin(),
                        GameCore::Definitions::GetGreatPersonClassDefinitions());
    WriteIndexHashArray(stream, value.m_axPointsEarnedThisTurn.get().begin(),
                        GameCore::Definitions::GetGreatPersonClassDefinitions());
    WriteIndexHashArray(stream, value.m_axBonusPointsPerTurn.get().begin(),
                        GameCore::Definitions::GetGreatPersonClassDefinitions());
    stream << value.m_iFreeGreatPersonPoints;
    stream << value.m_iPointsRefundPercent;
    stream << value.m_bNoPatronageFaith;
    stream << value.m_bNoPatronageGold;
    WriteIndexHashArray(stream, value.m_aiPatronageDiscountPercent.get().begin(),
                        GameCore::Definitions::GetYieldDefinitions());
    WriteIndexHashArray(stream, value.m_aiBonusPointsPerTurnPercent.get().begin(),
                        GameCore::Definitions::GetGreatPersonClassDefinitions());
    WriteIndexHashArray(stream, value.m_axYieldModifierPerEarnedGreatPerson.get().begin(),
                        GameCore::Definitions::GetYieldDefinitions());
    stream << value.m_aYieldChangePerEarnedGreatPersonClass;
    stream << value.m_aGreatPersonBoostList;
    stream << value.m_aGreatPersonClassNoPoints;
    return stream;
}

// Linux XP2 RVA 0x2b10e80
IStream& operator>>(IStream& stream, GameCore::Player::GreatPeoplePoints& value) {
    int version;
    stream >> version;

    GameCore::PlayerTypes player = GameCore::PlayerTypes::NO_PLAYER;
    EnumFromStream<GameCore::PlayerTypes>(stream, player);
    value.Initialize(&GameCore::Context::Globals::GetPlayer(player));

    if (version <= 2) {
        eastl::vector<int> oldPoints;
        oldPoints.resize(GameCore::Definitions::GetGreatPersonClassDefinitions().GetCount(), 0);
        ReadIndexHashArray(stream, oldPoints.begin(),
                           GameCore::Definitions::GetGreatPersonClassDefinitions());
        if (oldPoints.size() == value.m_axPointsTotal.get().size()) {
            for (int i = 0; i < static_cast<int>(oldPoints.size()); ++i) {
                value.m_axPointsTotal.edit()[i] = oldPoints[i];
            }
        }
    } else {
        ReadIndexHashArray(stream, value.m_axPointsTotal.edit().begin(),
                           GameCore::Definitions::GetGreatPersonClassDefinitions());
    }

    ReadIndexHashArrayVersioned(stream, value.m_axPointsEarnedThisTurn.edit().begin(),
                                GameCore::Definitions::GetGreatPersonClassDefinitions(),
                                version, 8, FixedPointT<8>(0));
    ReadIndexHashArray(stream, value.m_axBonusPointsPerTurn.edit().begin(),
                       GameCore::Definitions::GetGreatPersonClassDefinitions());
    ReadVersioned(stream, value.m_iFreeGreatPersonPoints.edit(), version, 2, 0);
    ReadVersioned(stream, value.m_iPointsRefundPercent.edit(), version, 4, 0);
    ReadVersioned(stream, value.m_bNoPatronageFaith, version, 9, false);
    ReadVersioned(stream, value.m_bNoPatronageGold, version, 9, false);
    ReadIndexHashArrayVersioned(stream, value.m_aiPatronageDiscountPercent.edit().begin(),
                                GameCore::Definitions::GetYieldDefinitions(), version, 5, 0);
    ReadIndexHashArrayVersioned(stream, value.m_aiBonusPointsPerTurnPercent.edit().begin(),
                                GameCore::Definitions::GetGreatPersonClassDefinitions(),
                                version, 6, 0);
    ReadIndexHashArrayVersioned(stream, value.m_axYieldModifierPerEarnedGreatPerson.edit().begin(),
                                GameCore::Definitions::GetYieldDefinitions(), version, 7, 0);
    ReadVersioned(stream, value.m_aYieldChangePerEarnedGreatPersonClass.edit(), version, 13,
                  value.m_aYieldChangePerEarnedGreatPersonClass.edit());
    if (version >= 10) stream >> value.m_aGreatPersonBoostList;
    ReadVersioned(stream, value.m_aGreatPersonClassNoPoints.edit(), version, 12,
                  value.m_aGreatPersonClassNoPoints);
    return stream;
}

// Linux XP2 RVA 0x2b10c40
IStream& operator>>(IStream& stream, GameCore::Player::GreatPersonEarnedBoost& value) {
    int version;
    stream >> version;
    stream >> value.m_eGreatPersonClass;
    stream >> value.m_bTechBoost;
    ReadVersioned(stream, value.m_bOtherPlayers, version, 11, true);
    return stream;
}

} // namespace Serialization

namespace GameCore {
extern YieldTypes YIELD_FAITH;
extern YieldTypes YIELD_GOLD;
}

namespace GameCore::Player {

// Linux XP2 RVA 0x2b11300
GreatPeoplePoints::GreatPeoplePoints()
    : m_syncArchive(*this, AutoVariableString("PlayerGreatPeoplePoints"), AutoVariable::GetSyncManager()),
      m_axPointsTotal(AutoVariableString("m_axPointsTotal"), m_syncArchive),
      m_axPointsEarnedThisTurn(AutoVariableString("m_axPointsEarnedThisTurn"), m_syncArchive),
      m_axBonusPointsPerTurn(AutoVariableString("m_axBonusPointsPerTurn"), m_syncArchive),
      m_aiBonusPointsPerTurnPercent(AutoVariableString("m_aiBonusPointsPerTurnPercent"), m_syncArchive),
      m_iFreeGreatPersonPoints(AutoVariableString("m_iFreeGreatPersonPoints"), m_syncArchive),
      m_iPointsRefundPercent(AutoVariableString("m_iPointsRefundPercent"), m_syncArchive),
      m_aiPatronageDiscountPercent(AutoVariableString("m_aiPatronageDiscountPercent"), m_syncArchive),
      m_axYieldModifierPerEarnedGreatPerson(AutoVariableString("m_axYieldModifierPerEarnedGreatPerson"), m_syncArchive),
      m_aYieldChangePerEarnedGreatPersonClass(AutoVariableString("m_aYieldChangePerEarnedGreatPersonClass"), m_syncArchive),
      m_bNoPatronageFaith(AutoVariableString("m_bNoPatronageFaith"), m_syncArchive),
      m_bNoPatronageGold(AutoVariableString("m_bNoPatronageGold"), m_syncArchive),
      m_aGreatPersonBoostList(AutoVariableString("m_aGreatPersonBoostList"), m_syncArchive),
      m_aGreatPersonClassNoPoints(AutoVariableString("m_aGreatPersonClassNoPoints"), m_syncArchive),
      m_pPlayer(nullptr) {
    m_syncArchive.SetDebugFullPayloadDeltaUnion(true);
}

// Linux XP2 RVA 0x2b11290
void GreatPeoplePoints::Initialize(GameCore::Player::Instance * pPlayer) {
    m_pPlayer = pPlayer;
    ComponentID componentID(GetPlayer().GetID(), 0, ComponentID::PLAYER_GPPOINTS);
    m_syncArchive.SetID(componentID.GetBits());
    Reset();
}

// Linux XP2 RVA 0x2b12350
void GreatPeoplePoints::ChangePointsTotal(GameCore::GreatPersonClassTypes eClass, GameCore::FixedPoint xChange) {
    const int index = static_cast<int>(eClass);
    if (index < 0 || index >= static_cast<int>(m_axPointsTotal.get().size())) return;
    if (!CanEarnPoints() && xChange > GameCore::FixedPoint(0)) return;
    SetPointsTotal(eClass, m_axPointsTotal.edit()[static_cast<uint>(index)] + xChange);
}

// Linux XP2 RVA 0x2b123f0
GameCore::FixedPoint GreatPeoplePoints::GetPointsTotal(GameCore::GreatPersonClassTypes eClass) const {
    const int index = static_cast<int>(eClass);
    if (index < 0 || index >= static_cast<int>(m_axPointsTotal.get().size())) return GameCore::FixedPoint(0);
    return m_axPointsTotal.get()[static_cast<uint>(index)] + GameCore::FixedPoint(m_iFreeGreatPersonPoints.get());
}

// Linux XP2 RVA 0x2b12460
void GreatPeoplePoints::SetPointsTotal(GameCore::GreatPersonClassTypes eClass, GameCore::FixedPoint xValue) {
    if (static_cast<int>(eClass) < 0 ||
        static_cast<int>(eClass) >= static_cast<int>(m_axPointsTotal.get().size())) return;
    if (!(xValue >= GameCore::FixedPoint(0))) xValue = 0;
    if (!CanEarnPoints() && xValue > m_axPointsTotal.get()[static_cast<uint>(eClass)]) return;
    FixedPoint xOldValue = m_axPointsTotal.get()[static_cast<uint>(eClass)];
    if (xValue != xOldValue) {
        m_axPointsTotal.edit()[static_cast<uint>(eClass)] = xValue;
        Context::Globals::GetGame()->GetSignals().OnGreatPersonPointsChanged.Dispatch(
            m_pPlayer.edit(), eClass, xValue, xValue - xOldValue);
        Reporting::Event::Send(0x884c48ceu, static_cast<int>(GetPlayer().GetID()));
    }
}

// Linux XP2 RVA 0x2b12620
void GreatPeoplePoints::SetBonusPointsPerTurn(GameCore::GreatPersonClassTypes eClass, GameCore::FixedPoint xValue) {
    const int index = static_cast<int>(eClass);
    if (index < 0 || index >= static_cast<int>(m_axBonusPointsPerTurn.get().size())) return;
    if (xValue.AsInt() < 0) xValue = 0;
    m_axBonusPointsPerTurn.edit()[static_cast<uint>(index)] = xValue;
}

// Linux XP2 RVA 0x2b12680
void GreatPeoplePoints::ChangeBonusPointsPerTurn(GameCore::GreatPersonClassTypes eClass, GameCore::FixedPoint xChange) {
    const int index = static_cast<int>(eClass);
    if (index < 0 || index >= static_cast<int>(m_axBonusPointsPerTurn.get().size())) return;
    SetBonusPointsPerTurn(eClass, xChange + m_axBonusPointsPerTurn.edit()[static_cast<uint>(index)]);
}

// Linux XP2 RVA 0x2b12750
void GreatPeoplePoints::ChangeBonusPointsPerTurnPercent(GameCore::GreatPersonClassTypes eClass, int iChange) {
    const int index = static_cast<int>(eClass);
    if (index < 0 || index >= static_cast<int>(m_axBonusPointsPerTurn.get().size())) return;
    m_aiBonusPointsPerTurnPercent.edit()[static_cast<uint>(index)] += iChange;
    if (m_aiBonusPointsPerTurnPercent.get()[static_cast<uint>(index)] < 0)
        m_aiBonusPointsPerTurnPercent.edit()[static_cast<uint>(index)] = 0;
}

// Linux XP2 RVA 0x2b128b0
int GreatPeoplePoints::GetPatronageDiscountPercent(GameCore::YieldTypes eYield) const {
    const int index = static_cast<int>(eYield);
    if (index < 0 || index >= static_cast<int>(m_aiPatronageDiscountPercent.get().size())) return 0;
    return m_aiPatronageDiscountPercent.get()[static_cast<uint>(index)];
}

// Linux XP2 RVA 0x2b128f0
void GreatPeoplePoints::ChangePatronageDiscountPercent(GameCore::YieldTypes eYield, int iChange) {
    const int index = static_cast<int>(eYield);
    if (index < 0 || index >= static_cast<int>(m_aiPatronageDiscountPercent.get().size())) return;
    m_aiPatronageDiscountPercent.edit()[static_cast<uint>(index)] += iChange;
    if (m_aiPatronageDiscountPercent.get()[static_cast<uint>(index)] > 100)
        m_aiPatronageDiscountPercent.edit()[static_cast<uint>(index)] = 100;
    if (m_aiPatronageDiscountPercent.get()[static_cast<uint>(index)] < 0)
        m_aiPatronageDiscountPercent.edit()[static_cast<uint>(index)] = 0;
}

// Linux XP2 RVA 0x2b12990
bool GreatPeoplePoints::IsNoPatronageWith(GameCore::YieldTypes eYield) const {
    if (eYield == GameCore::YIELD_GOLD) return m_bNoPatronageGold.get();
    if (eYield == GameCore::YIELD_FAITH) return m_bNoPatronageFaith.get();
    return false;
}

// Linux XP2 RVA 0x2b129c0
void GreatPeoplePoints::SetNoPatronageWith(GameCore::YieldTypes eYield, bool bNewValue) {
    if (eYield == GameCore::YIELD_GOLD) m_bNoPatronageGold = bNewValue;
    else if (eYield == GameCore::YIELD_FAITH) m_bNoPatronageFaith = bNewValue;
}

// Linux XP2 RVA 0x2b12a00
bool GreatPeoplePoints::IsGreatPersonClassNoPoints(GameCore::GreatPersonClassTypes eGPClass) const {
    for (const auto eClass : m_aGreatPersonClassNoPoints.get())
        if (eClass == eGPClass) return true;
    return false;
}

// Linux XP2 RVA 0x2b12a50
GameCore::FixedPoint GreatPeoplePoints::GetCachedPointsPerTurn(GameCore::GreatPersonClassTypes eClass) const {
    GameCore::FixedPoint xPoints(0);
    if (!CanEarnPoints()) return xPoints;
    for (const auto & city : GetPlayer().GetCities()) {
        if (city.HasCityBuildAI()) {
            const auto & classInfo = Definitions::GetGreatPersonClassDefinitions().At(static_cast<uint>(eClass));
            const auto pseudoYield = classInfo->GetPseudoYieldReference()->GetCollectionIndex();
            xPoints += city.GetCityBuildAI().GetCityPseudoYield(static_cast<GameCore::PseudoYieldTypes>(pseudoYield));
        }
        const auto eHappiness = city.GetGrowth().GetHappiness();
        xPoints += city.GetCityHappinessGreatPersonModifier(eHappiness, eClass);
    }
    xPoints += GameCore::FixedPoint(GetBonusPointsPerTurn(eClass).AsInt());
    const int iPercent = GetBonusPointsPerTurnPercent(eClass);
    if (0 < iPercent) {
        xPoints += xPoints * (GameCore::FixedPoint(iPercent) / GameCore::FixedPoint(100));
    }
    return xPoints;
}

// Linux XP2 RVA 0x2b12c20
GameCore::FixedPoint GreatPeoplePoints::GetFaithFromUnusedGreatPeoplePoints() const {
    GameCore::FixedPoint xUnusedPoints(0);
    for (const auto * pClassInfo : Definitions::GetGreatPersonClassDefinitions()) {
        if (!pClassInfo) continue;
        const auto eClass = static_cast<GameCore::GreatPersonClassTypes>(pClassInfo->GetCollectionIndex());
        if (!Game::GreatPeople::Get().CanEverEarnClass(GetPlayer().GetID(), eClass, false, nullptr))
            xUnusedPoints += GetPointsEarnedThisTurn(eClass);
    }
    GameCore::FixedPoint xFaith(0);
    if (xUnusedPoints > GameCore::FixedPoint(0)) {
        GameCore::FixedPoint xRate(Context::Globals::GetParameters()->FAITH_PER_UNUSED_GREAT_PERSON_POINT());
        xFaith = xRate * xUnusedPoints;
    }
    return xFaith;
}

// Linux XP2 RVA 0x2b12d50
GameCore::FixedPoint GreatPeoplePoints::GetYieldModifierFromEarnedGreatPeople(GameCore::YieldTypes eYield) const {
    GameCore::FixedPoint xModifier(0);
    GameCore::Game::Instance * const pkGame = Context::Globals::GetGame();
    if (pkGame) {
        const FixedPoint xModifierPerPerson = GetYieldModifierPerEarnedGreatPerson(eYield);
        if (xModifierPerPerson > GameCore::FixedPoint(0)) {
            const int iGreatPeopleEarned = Game::GreatPeople::Get().CountPeopleReceivedByPlayer(
                static_cast<GameCore::GreatPersonClassTypes>(-1), GetPlayer().GetID());
            xModifier += xModifierPerPerson * GameCore::FixedPoint(iGreatPeopleEarned);
        }
    }
    const int iMaxModifier = Context::Globals::GetParameters()->YIELD_MODIFIER_PER_EARNED_GREAT_PERSON_MAXIMUM();
    if (xModifier > GameCore::FixedPoint(iMaxModifier)) xModifier = iMaxModifier;
    return xModifier;
}

// Linux XP2 RVA 0x2b12e50
GameCore::FixedPoint GreatPeoplePoints::GetYieldModifierPerEarnedGreatPerson(GameCore::YieldTypes eYield) const {
    const uint index = static_cast<uint>(eYield);
    if (index < m_axYieldModifierPerEarnedGreatPerson.get().size()) return m_axYieldModifierPerEarnedGreatPerson.get()[index];
    return GameCore::FixedPoint(0);
}

// Linux XP2 RVA 0x2b12ea0
void GreatPeoplePoints::SetYieldModifierPerEarnedGreatPerson(GameCore::YieldTypes eYield, GameCore::FixedPoint xValue) {
    const uint index = static_cast<uint>(eYield);
    if (index >= m_axYieldModifierPerEarnedGreatPerson.get().size()) return;
    m_axYieldModifierPerEarnedGreatPerson.edit()[index] = xValue;
}

// Linux XP2 RVA 0x2b11cb0
GameCore::FixedPoint GreatPeoplePoints::CalculatePointsPerTurn(GameCore::GreatPersonClassTypes eClass) {
    GameCore::FixedPoint xPoints(0);
    if (CanEarnPoints()) {
        if (IsGreatPersonClassNoPoints(eClass)) return GameCore::FixedPoint(0);
        const auto & districtPoints = Definitions::GetDistrict_GreatPersonPointDefinitions();
        const auto & districtPointsPerCitizen = Definitions::GetDistrict_CitizenGreatPersonPointDefinitions();
        for (GameCore::City::Instance & city : EditPlayer().EditCities()) {
            GameCore::FixedPoint xCityPoints(0);
            for (const unsigned int & districtID : city.GetDistricts().GetList()) {
                const GameCore::District::Instance * pkDistrict = city.GetDistricts().GetDistrictByID(districtID);
                if (!pkDistrict->IsComplete()) continue;
                if (pkDistrict->IsPillaged()) continue;
                for (auto * const & it : districtPoints) {
                    const GameCore::Definition::District * const pDistrictReference = it->GetDistrictReference();
                    if (!pDistrictReference) continue;
                    if (static_cast<uint>(pkDistrict->GetType()) != pDistrictReference->GetCollectionIndex()) continue;
                    const GameCore::Definition::GreatPersonClass * const pClassReference = it->GetGreatPersonClassReference();
                    if (!pClassReference) continue;
                    if (pClassReference->GetCollectionIndex() != static_cast<uint>(eClass)) continue;
                    xCityPoints += GameCore::FixedPoint(pkDistrict->GetGreatPersonPointAdjuster());
                    xCityPoints += GameCore::FixedPoint(
                        it->GetPointsPerTurn() * (pkDistrict->GetGreatPersonPointMultiplier() + 100) / 100);
                }
                xCityPoints += pkDistrict->GetGreatPersonPointChange(eClass);
                for (auto * const & it : districtPointsPerCitizen) {
                    const GameCore::Definition::District * const pDistrictReference = it->GetDistrictReference();
                    if (!pDistrictReference) continue;
                    if (static_cast<uint>(pkDistrict->GetType()) != pDistrictReference->GetCollectionIndex()) continue;
                    const GameCore::Definition::GreatPersonClass * const pClassReference = it->GetGreatPersonClassReference();
                    if (!pClassReference) continue;
                    if (pClassReference->GetCollectionIndex() != static_cast<uint>(eClass)) continue;
                    const GameCore::Map::Plot::Instance * districtPlot = pkDistrict->GetPlot();
                    if (!districtPlot) break;
                    const int citizensWorkingDistrict = city.GetCitizens().GetPlotWorkers(districtPlot) +
                        city.GetCitizens().GetPlotForcedWorkers(districtPlot);
                    if (citizensWorkingDistrict <= 0) continue;
                    xCityPoints += GameCore::FixedPoint(it->GetPointsPerTurn() * citizensWorkingDistrict);
                }
            }
            const auto & buildingPoints = Definitions::GetBuilding_GreatPersonPointDefinitions();
            for (auto * const & it : buildingPoints) {
                const GameCore::Definition::GreatPersonClass * const pClassReference = it->GetGreatPersonClassReference();
                if (!pClassReference) continue;
                if (pClassReference->GetCollectionIndex() != static_cast<uint>(eClass)) continue;
                const GameCore::Definition::Building * const pBuildingReference = it->GetBuildingReference();
                if (!pBuildingReference) continue;
                const GameCore::BuildingTypes eBuilding = static_cast<GameCore::BuildingTypes>(pBuildingReference->GetCollectionIndex());
                const int iNumBuildings = city.GetBuildings().HasBuilding(eBuilding);
                if (iNumBuildings == 0) continue;
                if (city.GetBuildings().IsPillaged(eBuilding)) continue;
                xCityPoints += GameCore::FixedPoint(it->GetPointsPerTurn());
            }
            const int iCityBonusPercent = city.GetGreatPersonPointBonusPercent();
            if (xCityPoints != GameCore::FixedPoint(0)) {
                if (iCityBonusPercent != 0) {
                    xCityPoints = (xCityPoints * GameCore::FixedPoint(iCityBonusPercent + 100)) /
                        GameCore::FixedPoint(100);
                }
            }
            xPoints += xCityPoints;
            if (city.HasCityBuildAI()) {
                city.EditCityBuildAI().CacheCityPseudoYield(
                    xCityPoints,
                    static_cast<GameCore::PseudoYieldTypes>(Definitions::GetGreatPersonClassDefinitions()
                        .At(static_cast<uint>(eClass))->GetPseudoYieldReference()->GetCollectionIndex()));
            }
        }
        for (const GameCore::City::Instance & kCity : GetPlayer().GetCities()) {
            const GameCore::HappinessTypes eHappiness = kCity.GetGrowth().GetHappiness();
            xPoints += kCity.GetCityHappinessGreatPersonModifier(eHappiness, eClass);
        }
        xPoints += GameCore::FixedPoint(GetBonusPointsPerTurn(eClass).AsInt());
        const int iModifier = GetBonusPointsPerTurnPercent(eClass);
        if (iModifier > 0) {
            xPoints += xPoints * (GameCore::FixedPoint(iModifier) / GameCore::FixedPoint(100));
        }
    }
    return xPoints;
}

// Linux XP2 RVA 0x2b134e0
void GreatPeoplePoints::OnGreatPersonCreated(GameCore::Unit::Instance * greatPerson,
                                              GameCore::GreatPersonIndividualTypes, GameCore::YieldTypes, int) {
    GreatPersonEarnedBoostList aList = GetGreatPersonEarnedBoosts(greatPerson->GetGreatPerson().GetClass());
    for (auto & kBoost : aList) {
        if (kBoost.m_bOtherPlayers && greatPerson->GetOwner() == m_pPlayer->GetID()) continue;
        if (!kBoost.m_bOtherPlayers && greatPerson->GetOwner() != m_pPlayer->GetID()) continue;
        if (kBoost.m_bTechBoost)
            m_pPlayer->EditTechs().GrantRandomBoostGoodyHut(1, GameCore::BOOST_SOURCE_WONDER);
        else
            m_pPlayer->EditCulture().GrantRandomBoostGoodyHut(1, GameCore::BOOST_SOURCE_WONDER);
    }
}

// Linux XP2 RVA 0x2b136c0
void GreatPeoplePoints::RemoveGreatPersonEarnedBoost(GameCore::GreatPersonClassTypes eGPClass,
                                                      bool bTechBoost, bool bOtherPlayers) {
    const auto newEnd = std::remove_if(m_aGreatPersonBoostList.edit().begin(), m_aGreatPersonBoostList.edit().end(),
        [eGPClass, bTechBoost, bOtherPlayers](const GreatPersonEarnedBoost & boost) {
            return boost.m_eGreatPersonClass == eGPClass && boost.m_bTechBoost == bTechBoost &&
                   boost.m_bOtherPlayers == bOtherPlayers;
        });
    m_aGreatPersonBoostList.edit().erase(newEnd, m_aGreatPersonBoostList.edit().end());
}

// Linux XP2 RVA 0x2b137e0
void GreatPeoplePoints::SetGreatPersonClassNoPoints(GameCore::GreatPersonClassTypes eGPClass, bool bNoPoints) {
    if (eGPClass == static_cast<GameCore::GreatPersonClassTypes>(-1)) return;
    if (bNoPoints) {
        m_aGreatPersonClassNoPoints.edit().push_back(eGPClass);
        return;
    }
    for (auto it = m_aGreatPersonClassNoPoints.edit().begin(); it != m_aGreatPersonClassNoPoints.edit().end(); ++it) {
        if (*it == eGPClass) {
            m_aGreatPersonClassNoPoints.edit().erase(it);
            return;
        }
    }
}

// Linux XP2 RVA 0x2b12830
int GreatPeoplePoints::GetPointsRefundPercent() const {
    return m_iPointsRefundPercent.get();
}

// Linux XP2 RVA 0x2b13690
void GreatPeoplePoints::AddGreatPersonEarnedBoost(GameCore::GreatPersonClassTypes eGPClass, bool bTechBoost, bool bOtherPlayers) {
    const GreatPersonEarnedBoost entry{eGPClass, bTechBoost, bOtherPlayers};
    m_aGreatPersonBoostList.edit().push_back(entry);
}

// Linux XP2 RVA 0x2b11c10
bool GreatPeoplePoints::CanEarnPoints() const {
    if (!(m_pPlayer != nullptr)) return false;
    if (!GetPlayer().IsAlive()) return false;
    const auto* level = Definitions::GetCivilizationLevelDefinitions().Find(
        static_cast<uint>(GetPlayer().GetLevel()));
    if (level) return level->IsCanEarnGreatPeople();
    return false;
}

// Linux XP2 RVA 0x2b127d0
void GreatPeoplePoints::ChangeFreeGreatPersonPoints(int iChange) {
    m_iFreeGreatPersonPoints += iChange;
    const int playerId = static_cast<int>(GetPlayer().GetID());
    Reporting::Event::Send(0x884c48ceu, playerId);
}

// Linux XP2 RVA 0x2b12840
void GreatPeoplePoints::ChangePointsRefundPercent(int iChange) {
    m_iPointsRefundPercent += iChange;
    if (m_iPointsRefundPercent.get() > 100) m_iPointsRefundPercent = 100;
    if (m_iPointsRefundPercent.get() < 0) m_iPointsRefundPercent = 0;
}

// Linux XP2 RVA 0x2b11a80
void GreatPeoplePoints::Uninitialize() {
    m_axPointsTotal.edit().clear();
    m_axPointsEarnedThisTurn.edit().clear();
    m_axBonusPointsPerTurn.edit().clear();
    m_aiBonusPointsPerTurnPercent.edit().clear();
    m_aiPatronageDiscountPercent.edit().clear();
    m_axYieldModifierPerEarnedGreatPerson.edit().clear();
    m_aYieldChangePerEarnedGreatPersonClass.edit().clear();
    m_syncArchive.SetID(UINT32_MAX);
}

// Linux XP2 RVA 0x2b11850
void GreatPeoplePoints::Reset() {
    m_iFreeGreatPersonPoints = 0;
    m_iPointsRefundPercent = 0;
    m_bNoPatronageFaith = false;
    m_bNoPatronageGold = false;
    m_axPointsTotal.edit().clear();
    m_axBonusPointsPerTurn.edit().clear();
    m_aiBonusPointsPerTurnPercent.edit().clear();
    auto&& r_ = m_aiPatronageDiscountPercent.edit();
    r_.clear();
    m_axYieldModifierPerEarnedGreatPerson.edit().clear();

    const auto classes = Definitions::GetGreatPersonClassDefinitions().GetCount();
    m_axPointsTotal.edit().resize(classes, FixedPoint(0));
    m_axPointsEarnedThisTurn.edit().assign(classes, FixedPoint(0));
    m_axBonusPointsPerTurn.edit().resize(classes, FixedPoint(0));
    m_aiBonusPointsPerTurnPercent.edit().resize(classes, 0);
    const auto yields = Definitions::GetYieldDefinitions().GetCount();
    r_.resize(yields, 0);
    m_axYieldModifierPerEarnedGreatPerson.edit().resize(yields, FixedPoint(0));
    m_aYieldChangePerEarnedGreatPersonClass.edit().clear();
    m_aGreatPersonBoostList.edit().clear();
    m_aGreatPersonClassNoPoints.edit().clear();
}

// Linux XP2 RVA 0x2b11b20
void GreatPeoplePoints::DoTurn() {
    if (!CanEarnPoints()) return;
    for (const auto* row : Definitions::GetGreatPersonClassDefinitions()) {
        const auto type = GreatPersonClassTypes(row->GetCollectionIndex());
        const auto points = CalculatePointsPerTurn(type);
        m_axPointsEarnedThisTurn.edit()[static_cast<size_t>(type)] = points;
        if (FixedPoint(0) != points) ChangePointsTotal(type, points);
    }
}

} // namespace GameCore::Player

#include "Reconstruction/inc/AutoVariableBodies.hpp"

namespace GameCore::Player {

int GreatPeoplePoints::CalculateYieldChangePerEarnedGreatPersonClassOnResource(
    GameCore::YieldTypes eYield, GameCore::ResourceTypes eResource) const {
    int iReturn = 0;
    if (Context::Globals::GetGame()) {
        const GameCore::Definition::GreatPersonClassCollection & greatPersonClasses = Definitions::GetGreatPersonClassDefinitions();
        for (const auto * it : greatPersonClasses) {
            const auto eGreatPersonClass = static_cast<GameCore::GreatPersonClassTypes>(it->GetCollectionIndex());
            const int iValuePerGreatPerson =
                GetYieldChangePerEarnedGreatPersonClassOnResource(eYield, eGreatPersonClass, eResource);
            if (iValuePerGreatPerson > 0) {
                iReturn += iValuePerGreatPerson * Game::GreatPeople::Get().CountPeopleReceivedByPlayer(
                    eGreatPersonClass, GetPlayer().GetID());
            }
        }
    }
    return iReturn;
}

} // namespace GameCore::Player

// Linux XP2 RVA 0x2b13880
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Player::YieldChangePerEarnedGreatPersonClassOnResourceType & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}

// Linux XP2 RVA 0x2b138d0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Player::GreatPersonEarnedBoost & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}
