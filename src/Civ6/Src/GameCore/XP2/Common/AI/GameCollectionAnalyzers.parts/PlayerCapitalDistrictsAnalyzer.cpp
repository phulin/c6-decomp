#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"

#include "Civ6/Src/GameCore/XP2/Common/AI/GameCollectionAnalyzers.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.inl"
#include "au/GameCore/AI/PlayerCapitalDistrictsAnalyzer.cpp.h"

namespace GameCore::AI {

// Linux XP2 RVA 0x20bc8c0
void PlayerCapitalDistrictsAnalyzer::Reset(GameCore::AI::GameModifierAnalysis & analysis) const {
    analysis.CollectionIndex.IteratorIndex = 0;
}

// Linux XP2 RVA 0x20bc8d0
bool PlayerCapitalDistrictsAnalyzer::GetNext(GameCore::AI::GameModifierAnalysis & analysis) const {
    if (!analysis.Player) {
        return false;
    }

    auto city = analysis.Player->GetCities().Begin();
    while (city != analysis.Player->GetCities().End()) {
        if (city->IsCapital()) {
            const GameCore::City::Districts & districts = city->GetDistricts();
            ::Types::Vector<unsigned int, ::Types::LinearAlloc::Default<1, 0> > districtIDs =
                districts.GetList();
            while (analysis.CollectionIndex.IteratorIndex < districtIDs.size()) {
                const GameCore::District::Instance * testDistrict =
                    districts.GetDistrictByID(districtIDs[analysis.CollectionIndex.IteratorIndex++]);
                if (!testDistrict->IsMarkedForDelete()) {
                    analysis.DistrictInstance = testDistrict;
                    return true;
                }
            }
        }
        ++city;
    }

    return false;
}

// Linux XP2 RVA 0x20bca50
void PlayerCapitalDistrictsAnalyzer::ClearCollection(
    GameCore::AI::GameModifierAnalysis & analysis) const {
    analysis.DistrictInstance = nullptr;
}

} // namespace GameCore::AI
