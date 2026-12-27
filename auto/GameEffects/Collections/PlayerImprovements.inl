#pragma once
#include "GameEffects/Collections/PlayerImprovements.hpp"
namespace GameEffects::Collections {
inline PlayerImprovements::~PlayerImprovements() {
    OnImprovementConstructedEventHandle.Unsubscribe();
    OnImprovementPillagedEventHandle.Unsubscribe();
    OnImprovementRepairedEventHandle.Unsubscribe();
    OnImprovementDestroyedEventHandle.Unsubscribe();
    OnTileAnnexedEventHandle.Unsubscribe();
}
}
