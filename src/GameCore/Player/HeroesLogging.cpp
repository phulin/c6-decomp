#include "GameCore/Player/Heroes.hpp"
#include "FAutoVariableAccess.inl"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/HeroClass.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "Localization/Functions.hpp"
#include "au/GameCore/Player/HeroesLogging.cpp.h"

namespace GameCore::Player {



} // namespace GameCore::Player

#ifdef _MSC_VER

namespace GameCore::Player {

// Linux XP2 RVA 0x269c3c0
String::Basic Heroes::DiscoveryOrderToString() const {
    String::Basic strLogString("Rebuilding Discovery Order");
    const auto& kHeroInfos = Definitions::GetHeroClassDefinitions();
    for (const auto& entry : m_aeHeroDiscoveryOrder.get()) {
        const auto* const pkHeroInfo = kHeroInfos.At(static_cast<uint>(entry.m_eHeroClass));
        const char* strName = pkHeroInfo ? pkHeroInfo->GetName() : "Unknown";
        String::Basic strTemp("");
        strTemp.Format(",%s,%i", Localization::Lookup(strName).toUTF8(), entry.m_iWeight);
        strLogString += strTemp;
    }

    for (auto* const pkHeroInfo : kHeroInfos) {
        if (!pkHeroInfo) continue;
        const auto eHeroClass = static_cast<HeroClassTypes>(pkHeroInfo->GetCollectionIndex());
        bool bFound = false;
        for (const auto& entry : m_aeHeroDiscoveryOrder.get()) {
            if (entry.m_eHeroClass == eHeroClass) {
                bFound = true;
                break;
            }
        }
        if (!bFound) {
            const int iWeight = IsHeroDiscovered(eHeroClass) ? -1 : 0;
            String::Basic strTemp("");
            strTemp.Format(",%s,%i", Localization::Lookup(pkHeroInfo->GetName()).toUTF8(), iWeight);
            strLogString += strTemp;
        }
    }
    return strLogString;
}

} // namespace GameCore::Player
#endif
