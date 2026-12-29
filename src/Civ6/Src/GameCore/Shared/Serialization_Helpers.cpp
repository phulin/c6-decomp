#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.inl"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/OStream.inl"
#include "Reconstruction/inc/Serialization/Functions.hpp"
#include "Reconstruction/inc/Localization/String.hpp"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "au/Serialization/Localization/String.cpp.h"

#include <cstdlib>

namespace Serialization {

// Linux XP2 RVA 0x2d4e3c0
OStream& operator<<(OStream& saveTo, const Localization::String& readFrom) {
    saveTo << static_cast<unsigned int>(-1);
    saveTo << static_cast<unsigned char>(1);
    unsigned int uiBaseStringLength = 0;
    const char* szBaseString = readFrom.GetBaseString(uiBaseStringLength);
    if (!szBaseString) uiBaseStringLength = 0;
    saveTo << static_cast<unsigned int>(uiBaseStringLength);
    if (uiBaseStringLength) saveTo.Write(szBaseString, uiBaseStringLength);

    {
        const unsigned int uiArgumentCount = readFrom.GetArgumentCount();
        saveTo << static_cast<unsigned char>(uiArgumentCount);
        for (unsigned int i = 0; i < uiArgumentCount; ++i) {
            const Localization::ParameterArgument* pArgument = readFrom.GetArgument(i);
            if (pArgument) {
                switch (pArgument->m_type) {
                case 0:
                    saveTo << static_cast<unsigned char>(pArgument->m_type);
                    break;
                case 1:
                    saveTo << static_cast<unsigned char>(pArgument->m_type);
                    saveTo << pArgument->m_value.i;
                    break;
                case 2:
                    saveTo << static_cast<unsigned char>(pArgument->m_type);
                    saveTo << pArgument->m_value.i64;
                    break;
                case 3:
                    saveTo << static_cast<unsigned char>(pArgument->m_type);
                    saveTo << pArgument->m_value.f;
                    break;
                case 4:
                    saveTo << static_cast<unsigned char>(pArgument->m_type);
                    saveTo << pArgument->m_value.d;
                    break;
                case 5:
                    saveTo << static_cast<unsigned char>(pArgument->m_type);
                    operator<<(saveTo, *pArgument->m_str);
                    break;
                default:
                    saveTo << static_cast<unsigned char>(1);
                    saveTo << 0;
                    break;
                }
            } else {
                saveTo << static_cast<unsigned char>(1);
                saveTo << 0;
            }
        }
    }

    const unsigned int uiArgumentCount = readFrom.GetArgumentCount();
    unsigned int uiAliasCount = 0;
    for (unsigned int i = 0; i < uiArgumentCount; ++i) {
        const Localization::ParameterArgument* pArgument = readFrom.GetArgument(i);
        if (pArgument) {
            if (!pArgument->m_Name.empty()) ++uiAliasCount;
        }
    }
    saveTo << static_cast<unsigned char>(uiAliasCount);
    for (unsigned int i = 0; i < uiArgumentCount; ++i) {
        const Localization::ParameterArgument* pArgument = readFrom.GetArgument(i);
        if (!pArgument) continue;
        if (!pArgument->m_Name.empty()) {
            saveTo << static_cast<unsigned int>(i);
            saveTo << static_cast<unsigned char>(1);
            saveTo << static_cast<unsigned int>(pArgument->m_Name.size());
            saveTo.Write(pArgument->m_Name.c_str(), pArgument->m_Name.size());
        }
    }
    return saveTo;
}

// Linux XP2 RVA 0x2d4e6e0
IStream& operator>>(IStream& loadFrom, Localization::String& writeTo) {
    unsigned int uiSize;
    loadFrom >> uiSize;
    if (uiSize) {
        if (uiSize == static_cast<unsigned int>(-1)) {
            unsigned char uiVersion = 0;
            loadFrom >> uiVersion;
            unsigned int uiBaseStringLength = 0;
            loadFrom >> uiBaseStringLength;
            char* szBaseString = static_cast<char*>(std::malloc(uiBaseStringLength + 1));
            loadFrom.Read(IStream::ReadRequest(uiBaseStringLength, 16),
                          szBaseString, uiBaseStringLength);
            loadFrom.Block();
            szBaseString[uiBaseStringLength] = 0;
            writeTo = Localization::String::Empty;
            writeTo = szBaseString;
            std::free(szBaseString);

            unsigned char uiArgumentCount = 0;
            loadFrom >> uiArgumentCount;
            for (unsigned char i = 0; i < uiArgumentCount; ++i) {
                unsigned char uiArgumentType = 0;
                loadFrom >> uiArgumentType;
                if (uiArgumentType == 5) {
                    Localization::String argument;
                    operator>>(loadFrom, argument);
                    writeTo.PushArgument(argument);
                } else {
                    int32_t i = 0;
                    int64_t i64 = 0;
                    float f = 0.0f;
                    double d = 0.0;
                    switch (uiArgumentType) {
                    case 0:
                        break;
                    case 1:
                        loadFrom >> i;
                        writeTo.PushArgument(i);
                        break;
                    case 2:
                        loadFrom >> i64;
                        writeTo.PushArgument(i64);
                        break;
                    case 3:
                        loadFrom >> f;
                        writeTo.PushArgument(f);
                        break;
                    case 4:
                        loadFrom >> d;
                        writeTo.PushArgument(d);
                        break;
                    default:
                        writeTo.PushArgument(0);
                        break;
                    }
                }
            }

            unsigned char uiAliasCount = 0;
            loadFrom >> uiAliasCount;
            for (unsigned char i = 0; i < uiAliasCount; ++i) {
                unsigned int uiParameterIndex = 0;
                unsigned char uiParameterAliasCount = 0;
                loadFrom >> uiParameterIndex;
                loadFrom >> uiParameterAliasCount;
                for (unsigned char j = 0; j < uiParameterAliasCount; ++j) {
                    unsigned int uiAliasLength = 0;
                    loadFrom >> uiAliasLength;
                    char* szAlias = static_cast<char*>(std::malloc(uiAliasLength + 1));
                    loadFrom.Read(IStream::ReadRequest(uiAliasLength, 16),
                                  szAlias, uiAliasLength);
                    loadFrom.Block();
                    szAlias[uiAliasLength] = 0;
                    writeTo.NameArgument(uiParameterIndex + 1, szAlias);
                    std::free(szAlias);
                }
            }
        } else {
            const unsigned int MAX_STACK_BUFFER = 0xfff;
            char* pszBuffer;
            if (uiSize + 1 <= MAX_STACK_BUFFER) {
                pszBuffer = static_cast<char*>(__builtin_alloca(uiSize + 1));
            } else {
                pszBuffer = static_cast<char*>(std::malloc(uiSize + 1));
            }
            loadFrom.Read(IStream::ReadRequest(uiSize, 16), pszBuffer, uiSize);
            loadFrom.Block();
            pszBuffer[uiSize] = 0;
            writeTo = pszBuffer;
            if (uiSize + 1 > MAX_STACK_BUFFER) std::free(pszBuffer);
        }
    }
    return loadFrom;
}

} // namespace Serialization

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Agenda.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/Array.inl"
#include "au/Serialization/GameCore/AgendaTypes.cpp.h"

namespace Serialization {

// Linux XP2 RVA 0x2d4eb00
OStream& operator<<(OStream& stream, const GameCore::AgendaTypes& value) {
    WriteIndexToHash(stream, static_cast<unsigned int>(value), GameCore::Definitions::GetAgendaDefinitions());
    return stream;
}

// Linux XP2 RVA 0x2d4eb30
IStream& operator>>(IStream& stream, GameCore::AgendaTypes& value) {
    unsigned int hash;
    stream >> hash;
    value = static_cast<GameCore::AgendaTypes>(HashToIndex(hash, GameCore::Definitions::GetAgendaDefinitions()));
    return stream;
}

} // namespace Serialization
