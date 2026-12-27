#include "String/BasicT.inl"
#include "GameCore/Definition/DefinitionReferenceCollection.inl"
#include <utility>
#include "GameCore/Definition/Yield.inl"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/Yield.cpp.h"















namespace GameCore::Definition {











// Linux XP2 RVA 0x221f810
void Yield::SetYieldType(const char * yieldType) {
    if (yieldType) {
        m_YieldType = yieldType;
        m_YieldTypeHash = GameCore::Utilities::MakeHash(yieldType);
    } else {
        m_YieldType.Empty();
        m_YieldTypeHash = 0;
    }
}





// Linux XP2 RVA 0x2281e60
// Linux XP2 RVA 0x2281ec0
Yield::~Yield() = default;









} // namespace GameCore::Definition
