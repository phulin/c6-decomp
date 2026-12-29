#include "Civ6/Src/GameCore/Core/Common/Player_Operations_StartObserverMode.h"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Eras.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GreatPeople.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Manager.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Governors.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Operations_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Player_Operations_Types.h"
#include "Civ6/Src/GameCore/Core/Common/Player_Processor.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Treasury.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_FoundReligion.h"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "au/GameCore/Player/Operations/StartObserverMode.cpp.h"

namespace GameCore::Player::Operations {

// Linux XP2 RVA 0x2b5a590
GameCore::Player::Operations::BaseHandler * StartObserverMode::Create() {
    return new (Platform::GetMemBlockType(),
                C6_SRC_CORE_COMMON("Player_Operations_StartObserverMode.cpp"),
                80, 51, 0) StartObserverMode();
}

} // namespace GameCore::Player::Operations

namespace GameCore::Player::Operations {

// Linux XP2 RVA 0x2b5a470
bool StartObserverMode::CanStart(bool bIsExclusionTest, ResultsType * pkResults) const {
    return true;
}

// Linux XP2 RVA 0x2b5a480
void StartObserverMode::Start() {
    const int iPlotCount = GameCore::Context::Globals::GetMap()->GetPlotCount();
    GameCore::Map::Player::Visibility::Manager & kVisibility =
        GameCore::Context::Globals::GetGame()->EditMap().EditPlayerVisibility();
    for (int iPlot = 0; iPlot < iPlotCount; ++iPlot) {
        kVisibility.ChangeVisibilityCount(m_ePlayer, iPlot, 2,
                                          GameCore::HiddenVisibilityTypes::NO_HIDDEN_VISIBILITY,
                                          false, false, -1, 1, GameCore::Player::ComponentID());
    }
    GameCore::Player::Manager::GetInstance().SetAsObserver(m_ePlayer);
}

// Linux XP2 RVA 0x2b5a520
bool StartObserverMode::MakeRequest(PlayerTypes ePlayer, const ParameterMap & kParameters, Request * pkRequest) const {
    if (!pkRequest || !BaseHandler::MakeRequest(ePlayer, kParameters, pkRequest)) return false;
    pkRequest->EditParameters() = kParameters;
    return true;
}

// Linux XP2 RVA 0x2b5a570
bool StartObserverMode::Write(::Serialization::OStream & saveTo) const {
    return true;
}

// Linux XP2 RVA 0x2b5a580
bool StartObserverMode::Read(::Serialization::IStream & loadFrom) {
    return true;
}

} // namespace GameCore::Player::Operations
