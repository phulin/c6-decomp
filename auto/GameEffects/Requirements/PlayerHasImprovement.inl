#pragma once
#include "GameEffects/Requirements/PlayerHasImprovement.hpp"
namespace GameEffects::Requirements {
inline PlayerHasImprovement::~PlayerHasImprovement() {
    m_ImprovementConstructedEventHandle.Unsubscribe();
    m_ImprovementDestroyedEventHandle.Unsubscribe();
    m_ImprovementPillagedEventHandle.Unsubscribe();
    m_ImprovementRepairedEventHandle.Unsubscribe();
}
}
