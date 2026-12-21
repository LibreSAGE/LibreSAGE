# Writes the sources of a Dbghelp.lib import library for VC6 (Microsoft KB131313):
# __stdcall stubs that give the decorated names (_Name@N, argument sizes taken from
# imagehlp.lib's exports) and a .def file with the plain export names of dbghelp.dll.
#   cmake -DDUMPBIN=... -DIMAGEHLP_LIB=... -DSTUBS=<out.c> -DDEF=<out.def> -P make-dbghelp-lib.cmake

execute_process(
    COMMAND "${DUMPBIN}" /nologo /linkermember:1 "${IMAGEHLP_LIB}"
    OUTPUT_VARIABLE members
    COMMAND_ERROR_IS_FATAL ANY
)
string(REGEX MATCHALL "__imp__[A-Za-z0-9_]+@[0-9]+" imports "${members}")
list(TRANSFORM imports REPLACE "^__imp__" "")
list(FILTER imports INCLUDE REGEX "^(Sym|StackWalk|UnDecorateSymbolName|ImagehlpApiVersion|ImageNtHeader|ImageDirectoryEntryToData|ImageRvaTo|EnumerateLoadedModules|SearchTreeForFile|FindDebugInfoFile|FindExecutableImage|MakeSureDirectoryPathExists|GetTimestampForLoadedLibrary)")
list(REMOVE_DUPLICATES imports)
list(SORT imports)

set(stubs "/* generated: __stdcall stubs giving the decorated names for Dbghelp.lib */\n")
set(def "LIBRARY dbghelp.dll\nEXPORTS\n")
foreach(import IN LISTS imports)
    string(REGEX REPLACE "@.*" "" name "${import}")
    string(REGEX REPLACE ".*@" "" bytes "${import}")
    math(EXPR count "${bytes} / 4")
    set(args "")
    if(count GREATER 0)
        math(EXPR last "${count} - 1")
        foreach(i RANGE ${last})
            list(APPEND args "int a${i}")
        endforeach()
        list(JOIN args ", " args)
    else()
        set(args "void")
    endif()
    string(APPEND stubs "void __stdcall ${name}(${args}) {}\n")
    string(APPEND def "  ${name}\n")
endforeach()

file(WRITE "${STUBS}" "${stubs}")
file(WRITE "${DEF}" "${def}")
