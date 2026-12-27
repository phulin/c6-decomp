#pragma once
#include "GameCore/Diplomacy/Statement/FirstMeeting.hpp"
namespace GameCore::Diplomacy::Statement {
inline void FirstMeeting::SetHospitalityCityLocation(PlotCoord coord) { m_HospitalityCityCoord = coord; }
}
