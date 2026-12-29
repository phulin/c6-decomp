#include "Civ6/Src/GameCore/Shared/Base/Player_Heroes.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_HeroClass.parts/HeroClass.inl"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Reconstruction/src/Localization/Functions.hpp"
#include "au/GameCore/Player/HeroesLogging.cpp.h"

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
