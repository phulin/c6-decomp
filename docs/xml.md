# CivTech XML document

The pinned Linux game provides the XML and database implementations in
`Civ6`. The XP2 shared library imports the constructors and destructors of
both `XML::Document` and `Database::XMLSerializer`. Its inline XML methods at
`0x2d456b0` and `0x2d45990` resolve to `CivTech/Libs/XML/XML.h` lines 370
and 785. XP2 DWARF describes the serializer at `0xb342a0e` but only forward
declares the document at `0xb342edd`, `0xb4cec81` and `0xb9922c7`.

The [document declaration](../include/XML/Document.hpp) models the wrapper.
The executable allocates its RapidXML tree separately. Its parser returns
`bool` and its error callback takes three arguments, whereas the
[upstream RapidXML manual](https://rapidxml.sourceforge.net/manual.html)
documents a `void` parser and a two-argument callback. Only a forward
declaration of the tree is needed here.

## Linux executable evidence

All addresses below refer to `Civ6`. The serializer constructor at
`0x3954c66` constructs `m_kXmlDocument` at offset zero and clears the next
512 bytes starting at `0x50`. Its destructor at `0x3954ccc` destroys the
document at offset zero.

| Document offset | Evidence |
| --- | --- |
| `0x00` | The constructor at `0x3d13e1c` installs the vtable at `0x53d36a0`, with destructor entries `0x3d14134` and `0x3d141aa`. |
| `0x08` | The constructor calls `Platform::MemoryBuffer(Allocator*, unsigned long)`. XP2 DIE `0xa5410` gives its 32-byte layout. |
| `0x28` | The constructor stores a separate allocation of `0x10098` bytes and registers the RapidXML allocator callbacks. `Parse(char*, int)` at `0x3d14326` passes this pointer to `rapidxml::xml_document<char>::parse`. |
| `0x30` | The same parse method stores its text pointer here during parsing and clears it afterward. |
| `0x38` | The parser calls `ParseResult::Clear` at `0x3d13db2` on this subobject. Its first byte is cleared to zero and set to one for null input. |
| `0x40` | The document destructor calls the destructor of `String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>`, the project's `String::Basic`. |
| `0x48`, `0x4c` | In `XMLSerializer::LoadFromMemory`, instructions at `0x3954df3` through `0x3954e13` test the error byte and format the two 32-bit values as line and column using `%d` at `0x4641c96`. |

The document's private field names, access levels, pointer qualifiers and
choice of `bool` and `int` are inferred from these uses. The declarations
provide no parser implementation. Host standard-library containers and
strings can change the surrounding serializer and loader layouts.
