#include "String/BasicT.inl"
#include "GameCore/Optional.inl"
#include "GameCore/Definition/Moment.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/CommemorationType.hpp"
#include "GameCore/Definition/Era.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/Moment.cpp.h"











// Linux XP2 RVA 0x2792100
int32 GameCore::Definition::Moment::GetInterestLevel() const {
    return m_InterestLevel;
}



namespace GameCore::Definition {

// Linux XP2 RVA 0x2202860
void Moment::SetBackgroundTexture(const char * backgroundTexture) {
    if (backgroundTexture) m_BackgroundTexture = backgroundTexture;
    else m_BackgroundTexture.Clear();
}

// Linux XP2 RVA 0x22028c0
void Moment::SetCommemorationType(const char * commemorationType) {
    if (commemorationType) m_CommemorationType = commemorationType;
    else m_CommemorationType.Clear();
}



// Linux XP2 RVA 0x2202940
void Moment::SetIconTexture(const char * iconTexture) {
    if (iconTexture) m_IconTexture = iconTexture;
    else m_IconTexture.Clear();
}

// Linux XP2 RVA 0x22029a0
void Moment::SetInstanceDescription(const char * instanceDescription) {
    if (instanceDescription) m_InstanceDescription = instanceDescription;
    else m_InstanceDescription.Clear();
}

// Linux XP2 RVA 0x2202a10
void Moment::SetMaximumGameEra(const char * maximumGameEra) {
    if (maximumGameEra) m_MaximumGameEra = maximumGameEra;
    else m_MaximumGameEra.Clear();
}

// Linux XP2 RVA 0x2202a70
void Moment::SetMinimumGameEra(const char * minimumGameEra) {
    if (minimumGameEra) m_MinimumGameEra = minimumGameEra;
    else m_MinimumGameEra.Clear();
}

// Linux XP2 RVA 0x2202ad0
void Moment::SetMomentIllustrationType(const char * momentIllustrationType) {
    if (momentIllustrationType) m_MomentIllustrationType = momentIllustrationType;
    else m_MomentIllustrationType.Clear();
}

// Linux XP2 RVA 0x2202b40
void Moment::SetMomentType(const char * momentType) {
    if (momentType) {
        m_MomentType = momentType;
        m_MomentTypeHash = GameCore::Utilities::MakeHash(momentType);
    } else {
        m_MomentType.Empty();
        m_MomentTypeHash = 0;
    }
}



// Linux XP2 RVA 0x2202ba0
void Moment::SetObsoleteEra(const char * obsoleteEra) {
    if (obsoleteEra) m_ObsoleteEra = obsoleteEra;
    else m_ObsoleteEra.Clear();
}















// Linux XP2 RVA 0x2792530
const char * Moment::GetMomentType() const {
    return m_MomentType.c_str();
}























} // namespace GameCore::Definition
