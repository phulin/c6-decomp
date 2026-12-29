#include "Civ6/Src/GameCore/XP2/Common/District_Instance.parts/Instance.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameCollectionAnalyzers.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.h"
#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "au/GameCore/AI/AllCapitalDistrictsAnalyzer.cpp.h"

namespace GameCore::AI {

// Linux XP2 RVA 0x20bb750
void AllCapitalDistrictsAnalyzer::Reset(GameCore::AI::GameModifierAnalysis & analysis) const {
    if (analysis.Player) {
        analysis.CollectionIndex.IteratorIndex = 0;
        analysis.CollectionIndex.IteratorIndex2 = 0;
    }
}

// Linux XP2 RVA 0x20bb770
bool AllCapitalDistrictsAnalyzer::GetNext(GameCore::AI::GameModifierAnalysis & analysis) const {
    if (!analysis.Player) {
        return false;
    }

    const GameCore::AI::CivKnowledge & knowledge = analysis.Player->GetTargets().GetKnowledgeBase();
    for (; analysis.CollectionIndex.IteratorIndex <
           static_cast<int>(knowledge.GetKnownCities().size());
         ++analysis.CollectionIndex.IteratorIndex, analysis.CollectionIndex.IteratorIndex2 = 0) {
        const GameCore::City::Instance * city = GameCore::City::CManager::GetCity(
            knowledge.GetKnownCities()[analysis.CollectionIndex.IteratorIndex].GetId());
        if (!city) {
            continue;
        }
        if (!city->IsCapital()) {
            continue;
        }

        const GameCore::City::Districts & districts = city->GetDistricts();
        ::Types::Vector<unsigned int, ::Types::LinearAlloc::Default<1, 0> > districtIDs =
            districts.GetList();
        while (analysis.CollectionIndex.IteratorIndex2 < districtIDs.size()) {
            const unsigned int districtID =
                districtIDs[analysis.CollectionIndex.IteratorIndex2++];
            const GameCore::District::Instance * testDistrict =
                districts.GetDistrictByID(districtID);
            if (!testDistrict->IsMarkedForDelete()) {
                analysis.DistrictInstance = testDistrict;
                return true;
            }
        }
    }

    return false;
}

// Linux XP2 RVA 0x20bb900
void AllCapitalDistrictsAnalyzer::ClearCollection(GameCore::AI::GameModifierAnalysis & analysis) const {
    analysis.DistrictInstance = nullptr;
}

} // namespace GameCore::AI
