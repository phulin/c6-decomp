#include "String/BasicT.inl"
#include "GameCore/Definition/Project_GreatPersonPoint.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/GreatPersonClass.hpp"
#include "GameCore/Definition/Project.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/Project_GreatPersonPoint.cpp.h"

















namespace GameCore::Definition {





// Linux XP2 RVA 0x22069c0
void Project_GreatPersonPoint::SetPointProgressionModel(const char * pointProgressionModel) {
    if (pointProgressionModel) {
        m_PointProgressionModel = pointProgressionModel;
        m_PointProgressionModelHash = GameCore::Utilities::MakeHash(pointProgressionModel);
    } else {
        m_PointProgressionModel.Empty();
        m_PointProgressionModelHash = 0;
    }
}











} // namespace GameCore::Definition
