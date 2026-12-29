#pragma once

#include "Reconstruction/inc/Libraries.hpp"

#include "CivTech/Libs/Platform/Common/Platform_MemoryBuffer.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

namespace rapidxml {
template<class Ch> class xml_document;
}

namespace XML {

class Element;

// CivTech/Libs/XML/XML.h. XP2 DIE 0xb342edd is a forward declaration.
// The Linux Civ6 executable supplies the implementation. Private names and
// scalar types are inferred from its code, as detailed in docs/xml.md.
class Document {
    struct ParseResult {
        bool m_bError;            // 0x00
        String::Basic m_szError;  // 0x08
        int m_nLine;              // 0x10
        int m_nColumn;            // 0x14

        void Clear();
        ~ParseResult();
    };
    C6_ASSERT(sizeof(ParseResult) == 0x18);

    Platform::MemoryBuffer m_kBuffer;           // 0x08
    rapidxml::xml_document<char>* m_pDocument;  // 0x28
    char* m_pText;                              // 0x30
    ParseResult m_kParseResult;                 // 0x38

#ifdef _MSC_VER
    static void* RapidXmlAllocate(size_t, void*);
    static void RapidXmlDeallocate(void*, void*);
#endif

public:
    Document();
    Document(Platform::Allocator&);
    Document(const Document&);
    virtual ~Document();

#ifdef _MSC_VER
    bool GetRootElement(Element&) const;
#endif
    bool Parse(char*);
    bool Parse(char*, int);
};

C6_ASSERT(sizeof(Document) == 0x50);

} // namespace XML
