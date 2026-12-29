#include "Civ6/Src/GameCore/XP2/Common/Game_Summary.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_FixedPoint.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Reconstruction/inc/GameCore/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_Context.h"
#include "CivTech/Libs/Types/Types_GUID.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_GameSummary.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Summary.h"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_Manager.h"
#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/Shared/Optional.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAssignment.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAccess.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDEquality.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDFromPointer.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDNotEqual.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/FastDelegate1.inl"
#include "Civ6/Src/GameCore/Shared/GameSummary_NewRepository.parts/InternedString.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Interfaces.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_IGameSummary.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.auto.inl"
#include "Reconstruction/auto/Types/Functions.inl"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_GameSummary.inl"

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c88e60
GameSummary::GameSummary(GameCore::GameSummary::Instance * pkGameSummary)
    : m_pkGameSummary(pkGameSummary), m_uiRefCount(1) {}

// Linux XP2 RVA 0x2c88f00
void GameSummary::Destroy() {
    DecrementReference();
}

} // namespace GameCore::Exports

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c88e40
void GameSummary::operator delete(void * p) {
    Context::Free(p);
}

// Linux XP2 RVA 0x2c88e50
void * GameSummary::operator new(size_t bytes) {
    return Context::Allocate(bytes);
}

// Linux XP2 RVA 0x2c88ea0
void * GameSummary::QueryInterface(::Types::GUID guidInterface) {
    if (guidInterface == Interfaces::ICvUnknown::GetInterfaceId() ||
        guidInterface == Interfaces::IGameSummary1::GetInterfaceId()) {
        IncrementReference();
        return static_cast<Interfaces::IGameSummary1*>(this);
    }
    return nullptr;
}

} // namespace GameCore::Exports

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c88f40
GameCore::GameSummary::DataSetType GameSummary::GetDataSetCulture() const {
    if (m_pkGameSummary) return m_pkGameSummary->GetDataSetCulture();
    return static_cast<GameCore::GameSummary::DataSetType>(-1);
}

// Linux XP2 RVA 0x2c89160
GameCore::GameSummary::DataSetType GameSummary::GetDataSetGreatPeopleEarned() const {
    if (m_pkGameSummary) return m_pkGameSummary->GetDataSetGreatPeopleEarned();
    return static_cast<GameCore::GameSummary::DataSetType>(-1);
}

// Linux XP2 RVA 0x2c88fe0
GameCore::GameSummary::DataSetType GameSummary::GetDataSetTotalBuildingsBuilt() const {
    if (m_pkGameSummary) return m_pkGameSummary->GetDataSetTotalBuildingsBuilt();
    return static_cast<GameCore::GameSummary::DataSetType>(-1);
}

// Linux XP2 RVA 0x2c88f80
GameCore::GameSummary::DataSetType GameSummary::GetDataSetTotalCitiesBuilt() const {
    if (m_pkGameSummary) return m_pkGameSummary->GetDataSetTotalCitiesBuilt();
    return static_cast<GameCore::GameSummary::DataSetType>(-1);
}

// Linux XP2 RVA 0x2c89000
GameCore::GameSummary::DataSetType GameSummary::GetDataSetTotalCitiesCaptured() const {
    if (m_pkGameSummary) return m_pkGameSummary->GetDataSetTotalCitiesCaptured();
    return static_cast<GameCore::GameSummary::DataSetType>(-1);
}

// Linux XP2 RVA 0x2c89040
GameCore::GameSummary::DataSetType GameSummary::GetDataSetTotalCitiesDestroyed() const {
    if (m_pkGameSummary) return m_pkGameSummary->GetDataSetTotalCitiesDestroyed();
    return static_cast<GameCore::GameSummary::DataSetType>(-1);
}

// Linux XP2 RVA 0x2c89020
GameCore::GameSummary::DataSetType GameSummary::GetDataSetTotalCitiesLost() const {
    if (m_pkGameSummary) return m_pkGameSummary->GetDataSetTotalCitiesLost();
    return static_cast<GameCore::GameSummary::DataSetType>(-1);
}

// Linux XP2 RVA 0x2c890c0
GameCore::GameSummary::DataSetType GameSummary::GetDataSetTotalCombats() const {
    if (m_pkGameSummary) return m_pkGameSummary->GetDataSetTotalCombats();
    return static_cast<GameCore::GameSummary::DataSetType>(-1);
}

// Linux XP2 RVA 0x2c88fa0
GameCore::GameSummary::DataSetType GameSummary::GetDataSetTotalDistrictsBuilt() const {
    if (m_pkGameSummary) return m_pkGameSummary->GetDataSetTotalDistrictsBuilt();
    return static_cast<GameCore::GameSummary::DataSetType>(-1);
}

// Linux XP2 RVA 0x2c88f60
GameCore::GameSummary::DataSetType GameSummary::GetDataSetTotalGold() const {
    if (m_pkGameSummary) return m_pkGameSummary->GetDataSetTotalGold();
    return static_cast<GameCore::GameSummary::DataSetType>(-1);
}

// Linux XP2 RVA 0x2c89140
GameCore::GameSummary::DataSetType GameSummary::GetDataSetTotalPantheonsFounded() const {
    if (m_pkGameSummary) return m_pkGameSummary->GetDataSetTotalPantheonsFounded();
    return static_cast<GameCore::GameSummary::DataSetType>(-1);
}

// Linux XP2 RVA 0x2c89100
GameCore::GameSummary::DataSetType GameSummary::GetDataSetTotalPlayerUnitsDestroyed() const {
    if (m_pkGameSummary) return m_pkGameSummary->GetDataSetTotalPlayerUnitsDestroyed();
    return static_cast<GameCore::GameSummary::DataSetType>(-1);
}

// Linux XP2 RVA 0x2c89120
GameCore::GameSummary::DataSetType GameSummary::GetDataSetTotalReligionsFounded() const {
    if (m_pkGameSummary) return m_pkGameSummary->GetDataSetTotalReligionsFounded();
    return static_cast<GameCore::GameSummary::DataSetType>(-1);
}

// Linux XP2 RVA 0x2c890e0
GameCore::GameSummary::DataSetType GameSummary::GetDataSetTotalUnitsDestroyed() const {
    if (m_pkGameSummary) return m_pkGameSummary->GetDataSetTotalUnitsDestroyed();
    return static_cast<GameCore::GameSummary::DataSetType>(-1);
}

// Linux XP2 RVA 0x2c89080
GameCore::GameSummary::DataSetType GameSummary::GetDataSetTotalWarsAgainstPlayer() const {
    if (m_pkGameSummary) return m_pkGameSummary->GetDataSetTotalWarsAgainstPlayer();
    return static_cast<GameCore::GameSummary::DataSetType>(-1);
}

// Linux XP2 RVA 0x2c89060
GameCore::GameSummary::DataSetType GameSummary::GetDataSetTotalWarsDeclared() const {
    if (m_pkGameSummary) return m_pkGameSummary->GetDataSetTotalWarsDeclared();
    return static_cast<GameCore::GameSummary::DataSetType>(-1);
}

// Linux XP2 RVA 0x2c890a0
GameCore::GameSummary::DataSetType GameSummary::GetDataSetTotalWarsWon() const {
    if (m_pkGameSummary) return m_pkGameSummary->GetDataSetTotalWarsWon();
    return static_cast<GameCore::GameSummary::DataSetType>(-1);
}

// Linux XP2 RVA 0x2c88fc0
GameCore::GameSummary::DataSetType GameSummary::GetDataSetTotalWondersBuilt() const {
    if (m_pkGameSummary) return m_pkGameSummary->GetDataSetTotalWondersBuilt();
    return static_cast<GameCore::GameSummary::DataSetType>(-1);
}

// Linux XP2 RVA 0x2c88f10
GameCore::FixedPoint GameSummary::SumTurnDataForPlayer(GameCore::PlayerTypes player, uint turn, GameCore::GameSummary::DataSetType dataSet) const {
    if (m_pkGameSummary) return m_pkGameSummary->SumTurnDataForPlayer(player, turn, dataSet);
    return FixedPointT<8u>(0);
}

} // namespace GameCore::Exports
