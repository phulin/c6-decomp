#include "auto/GameCore/Map/Functions.inl"
#include "GameCore/Map/StartPosType.hpp"
#include "GameCore/Map/IInstanceIsPlot.inl"
#include "GameCore/Map/IInstance.inl"
#include "GameCore/Map/Functions.hpp"
#include "auto/GameCore/Map/StartPosInfo.inl"
#include "GameCore/WorldBuilder/Player/Manager.hpp"
#include "GameCore/WorldBuilder/Player/Functions.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/StartPositioner.hpp"
#include "GameCore/WorldBuilder/Player/CommandSetStartPos.hpp"
#include "au/GameCore/WorldBuilder/Player/CommandSetStartPos.cpp.h"

namespace GameCore::WorldBuilder::Player {

// Linux XP2 RVA 0x2d6db00
const char * CommandSetStartPos::GetName() const {
    return "Set Start Position";
}



} // namespace GameCore::WorldBuilder::Player

namespace GameCore::WorldBuilder::Player {

} // namespace GameCore::WorldBuilder::Player

namespace GameCore::WorldBuilder::Player {

} // namespace GameCore::WorldBuilder::Player

namespace GameCore::WorldBuilder::Player {

// Linux XP2 RVA 0x2d6db10
bool CommandSetStartPos::CanRedo() const {
    return GameCore::Map::GetInstance().IsPlot(m_iPlot);
}

// Linux XP2 RVA 0x2d6dc80
bool CommandSetStartPos::CanUndo() const {
    return GameCore::Map::GetInstance().IsPlot(m_iPlot);
}

// Linux XP2 RVA 0x2d6db30
bool CommandSetStartPos::Redo() {
    auto& instance = GameCore::Map::EditInstance();
    if (instance.IsPlot(m_iPlot)) {
        auto& startPositioner = instance.GetStartPositioner();
        auto startPosInfo = startPositioner.GetStartPosInfo(m_iPlot);
        if (startPosInfo == m_StartPosInfo) return false;
        startPositioner.SetStartPosition(m_iPlot, m_StartPosInfo);
        GameCore::WorldBuilder::Player::Manager::OnStartPosChanged(m_iPlot);
        if ((m_StartPosInfo.m_eType >= static_cast<GameCore::Map::StartPosType>(1) && m_StartPosInfo.m_eType <= static_cast<GameCore::Map::StartPosType>(3) ? startPositioner.GetStartPosition(m_StartPosInfo) : -1) != -1) GameCore::WorldBuilder::Player::Manager::OnStartPosChanged((m_StartPosInfo.m_eType >= static_cast<GameCore::Map::StartPosType>(1) && m_StartPosInfo.m_eType <= static_cast<GameCore::Map::StartPosType>(3) ? startPositioner.GetStartPosition(m_StartPosInfo) : -1));
        if (m_iPrevStartPos != -1) {
            startPositioner.SetStartPosition(m_iPrevStartPos, startPosInfo);
            GameCore::WorldBuilder::Player::Manager::OnStartPosChanged(m_iPrevStartPos);
        }
        m_StartPosInfo = startPosInfo;
        m_iPrevStartPos = (m_StartPosInfo.m_eType >= static_cast<GameCore::Map::StartPosType>(1) && m_StartPosInfo.m_eType <= static_cast<GameCore::Map::StartPosType>(3) ? startPositioner.GetStartPosition(m_StartPosInfo) : -1);
        return true;
    }
    return false;
}

} // namespace GameCore::WorldBuilder::Player
