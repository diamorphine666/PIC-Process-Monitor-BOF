#include <Common.h>
#include <Constexpr.h>
#include <windows.h>

FUNC VOID CheckProc()
{
    STARDUST_INSTANCE

    HANDLE all_proc = Instance()->Win32.CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, TH32CS_SNAPALL);
    PROCESSENTRY32W pl = { 0 };
    pl.dwSize = sizeof(PROCESSENTRY32W);

    if (all_proc == INVALID_HANDLE_VALUE){
        Instance()->BeaconPrintf(CALLBACK_ERROR, "Error in getting snap.");
        return;
    }

    if (!Instance()->Win32.Process32FirstW(all_proc, &pl)){
        Instance()->BeaconPrintf(CALLBACK_ERROR, "Error in getting frst proc.");
        return;
    }

    do {
        if (Instance()->Win32._wcsicmp(pl.szExeFile, L"explorer.exe") == 0) {
            Instance()->BeaconPrintf(CALLBACK_OUTPUT, "PID: %lu", pl.th32ProcessID);
        }
    } while (Instance()->Win32.Process32NextW(all_proc, &pl));
    Instance()->Win32.CloseHandle(all_proc);

    return;
}

FUNC VOID Main(
    _In_ PVOID Param
) {
    STARDUST_INSTANCE

    if ( ( Instance()->Modules.Kernel32 = LdrModulePeb( H_MODULE_KERNEL32 ) ) ) {
        if ( ! ( Instance()->Win32.LoadLibraryW = LdrFunction( Instance()->Modules.Kernel32, HASH_STR( "LoadLibraryW" ) ) ) || 
            ! ( Instance()->Win32.CreateToolhelp32Snapshot = LdrFunction( Instance()->Modules.Kernel32, HASH_STR( "CreateToolhelp32Snapshot" ) ) ) ||
            ! ( Instance()->Win32.Process32FirstW = LdrFunction( Instance()->Modules.Kernel32, HASH_STR( "Process32FirstW" ) ) ) ||
            ! ( Instance()->Win32.Process32NextW = LdrFunction( Instance()->Modules.Kernel32, HASH_STR( "Process32NextW" ) ) ) ||
            ! ( Instance()->Win32.CloseHandle = LdrFunction( Instance()->Modules.Kernel32, HASH_STR( "CloseHandle" ) ) ) ||
            ! ( Instance()->Win32.Sleep = LdrFunction( Instance()->Modules.Kernel32, HASH_STR( "Sleep" ) ) ) ) {
            return;
        }
    }

    if ( ( Instance()->Modules.Msvcrt = Instance()->Win32.LoadLibraryW( L"msvcrt" ) ) ) {
        if ( ! ( Instance()->Win32._wcsicmp = LdrFunction( Instance()->Modules.Msvcrt, HASH_STR( "_wcsicmp" ) ) ) ||
             ! ( Instance()->Win32.memset = LdrFunction( Instance()->Modules.Msvcrt, HASH_STR( "memset" ) ) ) ) {
            return;
        }
    }

    Instance()->BeaconPrintf = (void*)0x4141414141414141;

    while (TRUE){
        Instance()->Win32.Sleep(10000);
        CheckProc();
    } 
}

