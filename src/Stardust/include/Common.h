#ifndef STARDUST_COMMON_H
#define STARDUST_COMMON_H

//
// system headers
//
#include <windows.h>
#include <tlhelp32.h>

//
// stardust headers
//
#include <Native.h>
#include <Macros.h>
#include <Ldr.h>
#include <Defs.h>
#include <Utils.h>
#include "../../BOF/beacon.h"

//
// stardust instances
//
EXTERN_C ULONG __Instance_offset;
EXTERN_C PVOID __Instance;

typedef struct _INSTANCE {

    //
    // base address and size
    // of the implant
    //
    BUFFER Base;

    struct {

        //
        // Ntdll.dll
        //
        D_API( RtlAllocateHeap        )
        D_API( NtProtectVirtualMemory )

        //
        // kernel32.dll
        //
        D_API( LoadLibraryW )
        D_API( CreateToolhelp32Snapshot )
        D_API( Process32FirstW )
        D_API( Process32NextW )
        D_API( CloseHandle )
        D_API( Sleep )

        // MSVCRT

        D_API( _wcsicmp )
        D_API( memset )

    } Win32;

    struct {
        PVOID Ntdll;
        PVOID Kernel32;
        PVOID User32;
        PVOID Msvcrt;
    } Modules;
    
    D_API( BeaconPrintf )

} INSTANCE, *PINSTANCE;

EXTERN_C PVOID StRipStart();
EXTERN_C PVOID StRipEnd();

VOID Main(
    _In_ PVOID Param
);

#endif //STARDUST_COMMON_H
