# Test Drive Unlimited: rewrite progress

Generated on 2026-12-26 by [Any360](https://github.com/GaetanVigner/Any360)'s `tools/title_progress.py`. Built and tested with Any360 0.1.1496 (1d1b173b). What is still missing, step by step: [ROADMAP.md](ROADMAP.md). Every function: [functions.csv](functions.csv). Counts: [progress.json](progress.json).

![Progress](progress.svg)

## Where it stands

| Axis | Done | Of | Share | Notes |
|---|---|---|---|---|
| System calls on `any360::sys` | 286 | 327 | 87% | all eight groups on by default on `master` since 1260580 (`SetDefaultSystemGroups("all")`; a verify with no flag on Any360 0.1.1496: every bound address 0 different); earlier, opt-in by `--any360_sys_groups=stateless,files,objects,threads,memory,xam,input,audio`; checked from boot through the intro videos, the title screen, a save loaded and the house menu to driving on the island (`--any360_sys_trace=true`, 2026-11-27): two calls of these groups still reach the runtime there, `XamEnumerate` and `NtClose` on the null handle `XamUserCreateStatsEnumerator` leaves; ReXGlue's runtime still answers the video calls that no Any360 binding has yet; sound and rumble still to check by ear and hand |
| Graphics on `any360::gfx` (GPU features Any360 handles) | 285 | 286 | 100% | on by default on `master` since 1260580 (`--any360_gpu=false` for ReXGlue's GPU; `--any360_gpu_scale=2 --any360_gpu_msaa=4`; `--any360_gpu_vblank_hz=1000` lifts the 30 FPS lock); uncapped, driving at scale 1 on an RTX 5070 Ti: 115 FPS (1% low 101), 3.3 GB private, against 72 FPS (1% low 34) and 17-19 GB growing for the runtime's GPU (2026-11-27, 5 launches each) |
| Host (XEX loader, address space, threads, window, input, audio output) | 0 | 2 | 0% | ReXGlue's host runs the title; Any360 steps 13 and 14 |
| Game functions rewritten in C++ | 0 | 31,758 | 0% | 0 more verified against the original in the sandbox |
| Library functions (SDK, middleware) replaced | 113 | 4,983 | 2.3% | replaced as units, not decompiled |
| Middleware functions (third-party physics, AI, scripting, video) | - | 8,361 | - | kept recompiled or relinked from the vendor's library, not rewritten |
| Instructions of rewritten functions | 6,001 | 1,999,820 | 0.3% | PowerPC instructions of the original |

## System calls

The 327 kernel and XAM functions the title imports, by the group a title switches to `any360::sys` at once. **any360**: on any360::sys in this title. **opt-in**: bound to any360::sys behind a flag that is off by default: ReXGlue's runtime answers it. **ready**: native in Any360, its binding not in this title yet. **unbound**: native in Any360, bound by nothing yet: ReXGlue's runtime answers it. **runtime**: ReXGlue's runtime, not in Any360. **stub**: a stub in every runtime. **missing**: provided by nothing.

| Group | any360 | opt-in | ready | unbound | runtime | stub | missing | Total |
|---|---|---|---|---|---|---|---|---|
| stateless | 33 | 0 | 0 | 0 | 0 | 0 | 0 | 33 |
| files | 15 | 0 | 0 | 0 | 0 | 0 | 0 | 15 |
| objects | 27 | 0 | 0 | 0 | 0 | 0 | 0 | 27 |
| threads | 35 | 0 | 0 | 0 | 0 | 0 | 0 | 35 |
| memory | 18 | 0 | 0 | 0 | 0 | 0 | 0 | 18 |
| xam | 136 | 0 | 0 | 0 | 0 | 28 | 0 | 164 |
| input | 4 | 0 | 0 | 0 | 0 | 0 | 0 | 4 |
| audio | 8 | 0 | 0 | 0 | 0 | 0 | 0 | 8 |
| video | 10 | 0 | 0 | 13 | 0 | 0 | 0 | 23 |

<details><summary>Every call</summary>

| Group | Library | Function | State |
|---|---|---|---|
| stateless | xboxkrnl | `DbgBreakPoint` | any360 |
| stateless | xboxkrnl | `DbgPrint` | any360 |
| stateless | xboxkrnl | `ExGetXConfigSetting` | any360 |
| stateless | xboxkrnl | `KeBugCheck` | any360 |
| stateless | xboxkrnl | `KeBugCheckEx` | any360 |
| stateless | xboxkrnl | `KeEnableFpuExceptions` | any360 |
| stateless | xboxkrnl | `RtlCaptureContext` | any360 |
| stateless | xboxkrnl | `RtlCompareMemory` | any360 |
| stateless | xboxkrnl | `RtlCompareMemoryUlong` | any360 |
| stateless | xboxkrnl | `RtlFillMemoryUlong` | any360 |
| stateless | xboxkrnl | `RtlImageXexHeaderField` | any360 |
| stateless | xboxkrnl | `RtlInitAnsiString` | any360 |
| stateless | xboxkrnl | `RtlInitUnicodeString` | any360 |
| stateless | xboxkrnl | `RtlMultiByteToUnicodeN` | any360 |
| stateless | xboxkrnl | `RtlNtStatusToDosError` | any360 |
| stateless | xboxkrnl | `RtlRaiseException` | any360 |
| stateless | xboxkrnl | `RtlTimeFieldsToTime` | any360 |
| stateless | xboxkrnl | `RtlTimeToTimeFields` | any360 |
| stateless | xboxkrnl | `RtlUnicodeToMultiByteN` | any360 |
| stateless | xboxkrnl | `RtlUnwind` | any360 |
| stateless | xam | `XGetAVPack` | any360 |
| stateless | xam | `XGetGameRegion` | any360 |
| stateless | xam | `XGetLanguage` | any360 |
| stateless | xam | `XamGetExecutionId` | any360 |
| stateless | xam | `XamGetSystemVersion` | any360 |
| stateless | xam | `XamVoiceClose` | any360 |
| stateless | xam | `XamVoiceCreate` | any360 |
| stateless | xam | `XamVoiceHeadsetPresent` | any360 |
| stateless | xam | `XamVoiceSubmitPacket` | any360 |
| stateless | xboxkrnl | `__C_specific_handler` | any360 |
| stateless | xboxkrnl | `_vsnprintf` | any360 |
| stateless | xboxkrnl | `sprintf` | any360 |
| stateless | xboxkrnl | `vsprintf` | any360 |
| files | xboxkrnl | `NtCreateFile` | any360 |
| files | xboxkrnl | `NtCreateIoCompletion` | any360 |
| files | xboxkrnl | `NtDeviceIoControlFile` | any360 |
| files | xboxkrnl | `NtFlushBuffersFile` | any360 |
| files | xboxkrnl | `NtOpenFile` | any360 |
| files | xboxkrnl | `NtQueryDirectoryFile` | any360 |
| files | xboxkrnl | `NtQueryInformationFile` | any360 |
| files | xboxkrnl | `NtQueryVolumeInformationFile` | any360 |
| files | xboxkrnl | `NtReadFile` | any360 |
| files | xboxkrnl | `NtReadFileScatter` | any360 |
| files | xboxkrnl | `NtRemoveIoCompletion` | any360 |
| files | xboxkrnl | `NtSetInformationFile` | any360 |
| files | xboxkrnl | `NtSetIoCompletion` | any360 |
| files | xboxkrnl | `NtWriteFile` | any360 |
| files | xboxkrnl | `NtWriteFileGather` | any360 |
| objects | xboxkrnl | `KeInitializeSemaphore` | any360 |
| objects | xboxkrnl | `KeReleaseSemaphore` | any360 |
| objects | xboxkrnl | `KeResetEvent` | any360 |
| objects | xboxkrnl | `KeSetEvent` | any360 |
| objects | xboxkrnl | `KeWaitForMultipleObjects` | any360 |
| objects | xboxkrnl | `KeWaitForSingleObject` | any360 |
| objects | xboxkrnl | `NtCancelTimer` | any360 |
| objects | xboxkrnl | `NtClearEvent` | any360 |
| objects | xboxkrnl | `NtClose` | any360 |
| objects | xboxkrnl | `NtCreateEvent` | any360 |
| objects | xboxkrnl | `NtCreateMutant` | any360 |
| objects | xboxkrnl | `NtCreateSemaphore` | any360 |
| objects | xboxkrnl | `NtCreateTimer` | any360 |
| objects | xboxkrnl | `NtDuplicateObject` | any360 |
| objects | xboxkrnl | `NtPulseEvent` | any360 |
| objects | xboxkrnl | `NtReleaseMutant` | any360 |
| objects | xboxkrnl | `NtReleaseSemaphore` | any360 |
| objects | xboxkrnl | `NtSetEvent` | any360 |
| objects | xboxkrnl | `NtSetTimerEx` | any360 |
| objects | xboxkrnl | `NtSignalAndWaitForSingleObjectEx` | any360 |
| objects | xboxkrnl | `NtWaitForMultipleObjectsEx` | any360 |
| objects | xboxkrnl | `NtWaitForSingleObjectEx` | any360 |
| objects | xboxkrnl | `ObDereferenceObject` | any360 |
| objects | xboxkrnl | `ObLookupThreadByThreadId` | any360 |
| objects | xboxkrnl | `ObOpenObjectByName` | any360 |
| objects | xboxkrnl | `ObOpenObjectByPointer` | any360 |
| objects | xboxkrnl | `ObReferenceObjectByHandle` | any360 |
| threads | xboxkrnl | `ExCreateThread` | any360 |
| threads | xboxkrnl | `ExTerminateThread` | any360 |
| threads | xboxkrnl | `HalReturnToFirmware` | any360 |
| threads | xboxkrnl | `KeAcquireSpinLockAtRaisedIrql` | any360 |
| threads | xboxkrnl | `KeDelayExecutionThread` | any360 |
| threads | xboxkrnl | `KeEnterCriticalRegion` | any360 |
| threads | xboxkrnl | `KeGetCurrentProcessType` | any360 |
| threads | xboxkrnl | `KeLeaveCriticalRegion` | any360 |
| threads | xboxkrnl | `KeQueryBasePriorityThread` | any360 |
| threads | xboxkrnl | `KeQueryPerformanceFrequency` | any360 |
| threads | xboxkrnl | `KeQuerySystemTime` | any360 |
| threads | xboxkrnl | `KeRaiseIrqlToDpcLevel` | any360 |
| threads | xboxkrnl | `KeReleaseSpinLockFromRaisedIrql` | any360 |
| threads | xboxkrnl | `KeResumeThread` | any360 |
| threads | xboxkrnl | `KeSetAffinityThread` | any360 |
| threads | xboxkrnl | `KeSetBasePriorityThread` | any360 |
| threads | xboxkrnl | `KeSetDisableBoostThread` | any360 |
| threads | xboxkrnl | `KeTlsAlloc` | any360 |
| threads | xboxkrnl | `KeTlsFree` | any360 |
| threads | xboxkrnl | `KeTlsGetValue` | any360 |
| threads | xboxkrnl | `KeTlsSetValue` | any360 |
| threads | xboxkrnl | `KeTryToAcquireSpinLockAtRaisedIrql` | any360 |
| threads | xboxkrnl | `KfAcquireSpinLock` | any360 |
| threads | xboxkrnl | `KfLowerIrql` | any360 |
| threads | xboxkrnl | `KfReleaseSpinLock` | any360 |
| threads | xboxkrnl | `KiApcNormalRoutineNop` | any360 |
| threads | xboxkrnl | `NtQueueApcThread` | any360 |
| threads | xboxkrnl | `NtResumeThread` | any360 |
| threads | xboxkrnl | `NtSuspendThread` | any360 |
| threads | xboxkrnl | `RtlEnterCriticalSection` | any360 |
| threads | xboxkrnl | `RtlInitializeCriticalSection` | any360 |
| threads | xboxkrnl | `RtlInitializeCriticalSectionAndSpinCount` | any360 |
| threads | xboxkrnl | `RtlLeaveCriticalSection` | any360 |
| threads | xboxkrnl | `RtlTryEnterCriticalSection` | any360 |
| threads | xboxkrnl | `XexUnloadImageAndExitThread` | any360 |
| memory | xboxkrnl | `ExAllocatePoolWithTag` | any360 |
| memory | xboxkrnl | `ExFreePool` | any360 |
| memory | xboxkrnl | `KeLockL2` | any360 |
| memory | xboxkrnl | `KeUnlockL2` | any360 |
| memory | xboxkrnl | `MmAllocatePhysicalMemory` | any360 |
| memory | xboxkrnl | `MmAllocatePhysicalMemoryEx` | any360 |
| memory | xboxkrnl | `MmFreePhysicalMemory` | any360 |
| memory | xboxkrnl | `MmGetPhysicalAddress` | any360 |
| memory | xboxkrnl | `MmQueryAddressProtect` | any360 |
| memory | xboxkrnl | `MmQueryAllocationSize` | any360 |
| memory | xboxkrnl | `MmSetAddressProtect` | any360 |
| memory | xboxkrnl | `NtAllocateVirtualMemory` | any360 |
| memory | xboxkrnl | `NtFreeVirtualMemory` | any360 |
| memory | xboxkrnl | `NtQueryVirtualMemory` | any360 |
| memory | xboxkrnl | `RtlFreeAnsiString` | any360 |
| memory | xboxkrnl | `RtlUnicodeStringToAnsiString` | any360 |
| memory | xam | `XamAlloc` | any360 |
| memory | xam | `XamFree` | any360 |
| xam | xboxkrnl | `ExRegisterTitleTerminateNotification` | any360 |
| xam | xam | `NetDll_WSACancelOverlappedIO` | any360 |
| xam | xam | `NetDll_WSACleanup` | any360 |
| xam | xam | `NetDll_WSACloseEvent` | any360 |
| xam | xam | `NetDll_WSACreateEvent` | any360 |
| xam | xam | `NetDll_WSAEventSelect` | any360 |
| xam | xam | `NetDll_WSAGetLastError` | any360 |
| xam | xam | `NetDll_WSAGetOverlappedResult` | any360 |
| xam | xam | `NetDll_WSARecv` | any360 |
| xam | xam | `NetDll_WSARecvFrom` | any360 |
| xam | xam | `NetDll_WSAResetEvent` | any360 |
| xam | xam | `NetDll_WSASend` | any360 |
| xam | xam | `NetDll_WSASendTo` | any360 |
| xam | xam | `NetDll_WSASetEvent` | any360 |
| xam | xam | `NetDll_WSASetLastError` | any360 |
| xam | xam | `NetDll_WSAStartup` | any360 |
| xam | xam | `NetDll_WSAWaitForMultipleEvents` | any360 |
| xam | xam | `NetDll_XNetCleanup` | any360 |
| xam | xam | `NetDll_XNetConnect` | any360 |
| xam | xam | `NetDll_XNetCreateKey` | any360 |
| xam | xam | `NetDll_XNetDnsLookup` | any360 |
| xam | xam | `NetDll_XNetDnsRelease` | any360 |
| xam | xam | `NetDll_XNetGetBroadcastVersionStatus` | any360 |
| xam | xam | `NetDll_XNetGetConnectStatus` | stub |
| xam | xam | `NetDll_XNetGetDebugXnAddr` | any360 |
| xam | xam | `NetDll_XNetGetEthernetLinkStatus` | any360 |
| xam | xam | `NetDll_XNetGetOpt` | any360 |
| xam | xam | `NetDll_XNetGetTitleXnAddr` | any360 |
| xam | xam | `NetDll_XNetInAddrToServer` | any360 |
| xam | xam | `NetDll_XNetInAddrToString` | any360 |
| xam | xam | `NetDll_XNetInAddrToXnAddr` | any360 |
| xam | xam | `NetDll_XNetQosGetListenStats` | any360 |
| xam | xam | `NetDll_XNetQosListen` | any360 |
| xam | xam | `NetDll_XNetQosLookup` | any360 |
| xam | xam | `NetDll_XNetQosRelease` | any360 |
| xam | xam | `NetDll_XNetQosServiceLookup` | any360 |
| xam | xam | `NetDll_XNetRandom` | any360 |
| xam | xam | `NetDll_XNetRegisterKey` | stub |
| xam | xam | `NetDll_XNetServerToInAddr` | any360 |
| xam | xam | `NetDll_XNetSetOpt` | stub |
| xam | xam | `NetDll_XNetStartup` | any360 |
| xam | xam | `NetDll_XNetTsAddrToInAddr` | any360 |
| xam | xam | `NetDll_XNetUnregisterInAddr` | any360 |
| xam | xam | `NetDll_XNetUnregisterKey` | stub |
| xam | xam | `NetDll_XNetXnAddrToInAddr` | any360 |
| xam | xam | `NetDll_XNetXnAddrToMachineId` | any360 |
| xam | xam | `NetDll_XnpCapture` | stub |
| xam | xam | `NetDll_XnpConfig` | stub |
| xam | xam | `NetDll_XnpConfigUPnP` | stub |
| xam | xam | `NetDll_XnpEthernetInterceptRecv` | stub |
| xam | xam | `NetDll_XnpEthernetInterceptSetCallbacks` | stub |
| xam | xam | `NetDll_XnpEthernetInterceptXmit` | stub |
| xam | xam | `NetDll_XnpGetActiveSocketList` | stub |
| xam | xam | `NetDll_XnpGetConfigStatus` | stub |
| xam | xam | `NetDll_XnpGetVlanXboxName` | stub |
| xam | xam | `NetDll_XnpLoadConfigParams` | stub |
| xam | xam | `NetDll_XnpLoadMachineAccount` | stub |
| xam | xam | `NetDll_XnpLogonClearQEvent` | stub |
| xam | xam | `NetDll_XnpLogonGetQFlags` | stub |
| xam | xam | `NetDll_XnpLogonGetQVals` | stub |
| xam | xam | `NetDll_XnpLogonGetStatus` | any360 |
| xam | xam | `NetDll_XnpLogonSetPState` | stub |
| xam | xam | `NetDll_XnpLogonSetQEvent` | stub |
| xam | xam | `NetDll_XnpLogonSetQFlags` | stub |
| xam | xam | `NetDll_XnpLogonSetQVals` | stub |
| xam | xam | `NetDll_XnpNoteSystemTime` | stub |
| xam | xam | `NetDll_XnpRegisterKeyForCallerType` | stub |
| xam | xam | `NetDll_XnpSaveConfigParams` | stub |
| xam | xam | `NetDll_XnpSaveMachineAccount` | stub |
| xam | xam | `NetDll_XnpSetVlanXboxName` | stub |
| xam | xam | `NetDll_XnpUnregisterKeyForCallerType` | stub |
| xam | xam | `NetDll___WSAFDIsSet` | any360 |
| xam | xam | `NetDll_accept` | any360 |
| xam | xam | `NetDll_bind` | any360 |
| xam | xam | `NetDll_closesocket` | any360 |
| xam | xam | `NetDll_connect` | any360 |
| xam | xam | `NetDll_getpeername` | any360 |
| xam | xam | `NetDll_getsockname` | any360 |
| xam | xam | `NetDll_getsockopt` | any360 |
| xam | xam | `NetDll_inet_addr` | any360 |
| xam | xam | `NetDll_ioctlsocket` | any360 |
| xam | xam | `NetDll_listen` | any360 |
| xam | xam | `NetDll_recv` | any360 |
| xam | xam | `NetDll_recvfrom` | any360 |
| xam | xam | `NetDll_select` | any360 |
| xam | xam | `NetDll_send` | any360 |
| xam | xam | `NetDll_sendto` | any360 |
| xam | xam | `NetDll_setsockopt` | any360 |
| xam | xam | `NetDll_shutdown` | any360 |
| xam | xam | `NetDll_socket` | any360 |
| xam | xam | `Refresh` | any360 |
| xam | xam | `XMsgCancelIORequest` | any360 |
| xam | xam | `XMsgInProcessCall` | any360 |
| xam | xam | `XMsgStartIORequest` | any360 |
| xam | xam | `XMsgStartIORequestEx` | any360 |
| xam | xam | `XMsgSystemProcessCall` | any360 |
| xam | xam | `XNetLogonGetMachineID` | any360 |
| xam | xam | `XNetLogonGetTitleID` | any360 |
| xam | xam | `XNotifyGetNext` | any360 |
| xam | xam | `XNotifyPositionUI` | any360 |
| xam | xam | `XamContentClose` | any360 |
| xam | xam | `XamContentCreate` | any360 |
| xam | xam | `XamContentCreateDeviceEnumerator` | any360 |
| xam | xam | `XamContentCreateEnumerator` | any360 |
| xam | xam | `XamContentCreateEx` | any360 |
| xam | xam | `XamContentDelete` | any360 |
| xam | xam | `XamContentFlush` | any360 |
| xam | xam | `XamContentGetCreator` | any360 |
| xam | xam | `XamContentGetDeviceData` | any360 |
| xam | xam | `XamContentGetDeviceName` | any360 |
| xam | xam | `XamContentGetDeviceState` | any360 |
| xam | xam | `XamContentGetLicenseMask` | any360 |
| xam | xam | `XamContentGetThumbnail` | any360 |
| xam | xam | `XamContentInstall` | any360 |
| xam | xam | `XamContentLaunchImage` | any360 |
| xam | xam | `XamContentResolve` | any360 |
| xam | xam | `XamContentSetThumbnail` | any360 |
| xam | xam | `XamCreateEnumeratorHandle` | any360 |
| xam | xam | `XamEnumerate` | any360 |
| xam | xam | `XamGetPrivateEnumStructureFromHandle` | any360 |
| xam | xam | `XamLoaderLaunchTitle` | any360 |
| xam | xam | `XamLoaderTerminateTitle` | any360 |
| xam | xam | `XamNotifyCreateListener` | any360 |
| xam | xam | `XamParseGamerTileKey` | any360 |
| xam | xam | `XamReadTileToTexture` | any360 |
| xam | xam | `XamSessionCreateHandle` | any360 |
| xam | xam | `XamSessionRefObjByHandle` | any360 |
| xam | xam | `XamShowAchievementsUI` | any360 |
| xam | xam | `XamShowDeviceSelectorUI` | any360 |
| xam | xam | `XamShowDirtyDiscErrorUI` | any360 |
| xam | xam | `XamShowFriendRequestUI` | any360 |
| xam | xam | `XamShowFriendsUI` | any360 |
| xam | xam | `XamShowGameInviteUI` | any360 |
| xam | xam | `XamShowGamerCardUIForXUID` | any360 |
| xam | xam | `XamShowKeyboardUI` | any360 |
| xam | xam | `XamShowMarketplaceUI` | any360 |
| xam | xam | `XamShowMessageBoxUI` | any360 |
| xam | xam | `XamShowMessageBoxUIEx` | any360 |
| xam | xam | `XamShowMessageComposeUI` | any360 |
| xam | xam | `XamShowMessagesUI` | any360 |
| xam | xam | `XamShowPlayerReviewUI` | any360 |
| xam | xam | `XamShowPlayersUI` | any360 |
| xam | xam | `XamShowQuickChatUI` | any360 |
| xam | xam | `XamShowSigninUI` | any360 |
| xam | xam | `XamShowSigninUIp` | any360 |
| xam | xam | `XamShowVoiceMailUI` | any360 |
| xam | xam | `XamUserAreUsersFriends` | any360 |
| xam | xam | `XamUserCheckPrivilege` | any360 |
| xam | xam | `XamUserCreateAchievementEnumerator` | any360 |
| xam | xam | `XamUserCreateStatsEnumerator` | any360 |
| xam | xam | `XamUserGetMembershipTierFromXUID` | any360 |
| xam | xam | `XamUserGetName` | any360 |
| xam | xam | `XamUserGetOnlineCountryFromXUID` | any360 |
| xam | xam | `XamUserGetSigninState` | any360 |
| xam | xam | `XamUserGetXUID` | any360 |
| xam | xam | `XamUserReadProfileSettings` | any360 |
| xam | xam | `XamUserWriteProfileSettings` | any360 |
| xam | xam | `XamWriteGamerTile` | any360 |
| xam | xboxkrnl | `XexCheckExecutablePrivilege` | any360 |
| xam | xboxkrnl | `XexGetModuleHandle` | any360 |
| xam | xboxkrnl | `XexGetModuleSection` | any360 |
| xam | xboxkrnl | `XexGetProcedureAddress` | any360 |
| xam | xboxkrnl | `XexLoadImage` | any360 |
| xam | xboxkrnl | `XexUnloadImage` | any360 |
| input | xam | `XamInputGetCapabilities` | any360 |
| input | xam | `XamInputGetKeystrokeEx` | any360 |
| input | xam | `XamInputGetState` | any360 |
| input | xam | `XamInputSetState` | any360 |
| audio | xboxkrnl | `XAudioGetVoiceCategoryVolume` | any360 |
| audio | xboxkrnl | `XAudioGetVoiceCategoryVolumeChangeMask` | any360 |
| audio | xboxkrnl | `XAudioQueryDriverPerformance` | any360 |
| audio | xboxkrnl | `XAudioRegisterRenderDriverClient` | any360 |
| audio | xboxkrnl | `XAudioSubmitRenderDriverFrame` | any360 |
| audio | xboxkrnl | `XAudioUnregisterRenderDriverClient` | any360 |
| audio | xboxkrnl | `XMACreateContext` | any360 |
| audio | xboxkrnl | `XMAReleaseContext` | any360 |
| video | xboxkrnl | `VdCallGraphicsNotificationRoutines` | any360 |
| video | xboxkrnl | `VdEnableDisableClockGating` | unbound |
| video | xboxkrnl | `VdEnableRingBufferRPtrWriteBack` | any360 |
| video | xboxkrnl | `VdGetCurrentDisplayGamma` | unbound |
| video | xboxkrnl | `VdGetCurrentDisplayInformation` | unbound |
| video | xboxkrnl | `VdGetSystemCommandBuffer` | any360 |
| video | xboxkrnl | `VdInitializeEngines` | any360 |
| video | xboxkrnl | `VdInitializeRingBuffer` | any360 |
| video | xboxkrnl | `VdInitializeScalerCommandBuffer` | any360 |
| video | xboxkrnl | `VdIsHSIOTrainingSucceeded` | unbound |
| video | xboxkrnl | `VdPersistDisplay` | unbound |
| video | xboxkrnl | `VdQuerySystemCommandBuffer` | unbound |
| video | xboxkrnl | `VdQueryVideoFlags` | unbound |
| video | xboxkrnl | `VdQueryVideoMode` | unbound |
| video | xboxkrnl | `VdRetrainEDRAM` | unbound |
| video | xboxkrnl | `VdRetrainEDRAMWorker` | unbound |
| video | xboxkrnl | `VdSetDisplayMode` | unbound |
| video | xboxkrnl | `VdSetGraphicsInterruptCallback` | any360 |
| video | xboxkrnl | `VdSetSystemCommandBuffer` | unbound |
| video | xboxkrnl | `VdSetSystemCommandBufferGpuIdentifierAddress` | any360 |
| video | xboxkrnl | `VdShutdownEngines` | any360 |
| video | xboxkrnl | `VdSwap` | any360 |
| video | xam | `XGetVideoMode` | unbound |

</details>

## Graphics

What `any360::gfx` handles of the Xbox 360 GPU (the same for every title; a title uses a part of it). In this title: on by default on `master` since 1260580 (`--any360_gpu=false` for ReXGlue's GPU; `--any360_gpu_scale=2 --any360_gpu_msaa=4`; `--any360_gpu_vblank_hz=1000` lifts the 30 FPS lock); uncapped, driving at scale 1 on an RTX 5070 Ti: 115 FPS (1% low 101), 3.3 GB private, against 72 FPS (1% low 34) and 17-19 GB growing for the runtime's GPU (2026-11-27, 5 launches each).

| Family | Native | Not yet | Total |
|---|---|---|---|
| command processor | 43 | 0 | 43 |
| primitive types | 11 | 0 | 11 |
| render features | 55 | 0 | 55 |
| render target formats | 14 | 0 | 14 |
| shader ALU scalar | 50 | 0 | 50 |
| shader ALU vector | 30 | 0 | 30 |
| shader control flow | 16 | 0 | 16 |
| shader fetch | 9 | 0 | 9 |
| texture formats | 42 | 1 | 43 |
| vertex formats | 15 | 0 | 15 |

## Game code

Every function of the executable by module (named address ranges; the rest by 1 MB area until symbol recovery names them). **native**: rewritten: bound to C++. **verified**: checked against the original in the sandbox. **library**: SDK code, replaced as a unit by Any360. **middleware**: third-party engine code (physics, AI, video ...): kept or relinked, not rewritten. **recompiled**: recompiled PowerPC, still to rewrite.

| Module | Kind | Functions | Instructions | Native | Verified | Still recompiled | Native share |
|---|---|---|---|---|---|---|---|
| Havok Physics | middleware | 8,156 | 284,969 | 2 | 0 | 8,154 | 0.02% |
| code 82Axxxxx | game | 3,557 | 259,803 | 0 | 0 | 3,557 | 0% |
| code 828xxxxx | game | 3,084 | 259,750 | 0 | 0 | 3,084 | 0% |
| code 829xxxxx | game | 3,669 | 259,575 | 0 | 0 | 3,669 | 0% |
| code 824xxxxx | game | 9,336 | 258,686 | 0 | 0 | 9,336 | 0% |
| code 82Bxxxxx | game | 2,983 | 127,646 | 0 | 0 | 2,983 | 0% |
| code 827xxxxx | game | 2,188 | 125,352 | 0 | 0 | 2,188 | 0% |
| code 826xxxxx | game | 2,206 | 93,783 | 0 | 0 | 2,206 | 0% |
| code 825xxxxx | game | 1,842 | 62,650 | 0 | 0 | 1,842 | 0% |
| XDK audio (XAudio, XMA) | library | 1,388 | 53,897 | 12 | 0 | 1,376 | 0.9% |
| XDK Xbox Live and voice (XOnline, XHV) | library | 956 | 49,754 | 0 | 0 | 956 | 0% |
| XDK D3D runtime | library | 1,436 | 46,565 | 71 | 0 | 1,365 | 4.9% |
| C runtime (CRT) | library | 762 | 45,359 | 25 | 0 | 737 | 3.3% |
| code 823xxxxx | game | 2,893 | 31,583 | 0 | 0 | 2,893 | 0% |
| Bink video | middleware | 205 | 19,653 | 0 | 0 | 205 | 0% |
| XAPI (Win32 layer over the kernel and XAM) | library | 324 | 11,057 | 5 | 0 | 319 | 1.5% |
| zlib 1.2.3 | library | 67 | 7,149 | 0 | 0 | 67 | 0% |
| XDK D3DX and XGraphics (shader compiler) | library | 45 | 2,435 | 0 | 0 | 45 | 0% |
| library functions among the game code | library | 5 | 154 | 0 | 0 | 5 | 0% |

<details><summary>The 115 rewritten functions</summary>

| Address | Module | Instructions | Handler | File |
|---|---|---|---|---|
| `82545700` | Havok Physics | 11 | `CrtStrcmp` | xdk_natives.cpp |
| `82545950` | Havok Physics | 9 | `CrtStrlen` | xdk_natives.cpp |
| `8263FF40` | C runtime (CRT) | 19 | `CrtStrncmp` | xdk_natives.cpp |
| `826401C8` | C runtime (CRT) | 23 | `CrtStrncpy` | xdk_natives.cpp |
| `82640228` | C runtime (CRT) | 19 | `CrtStrncat` | xdk_natives.cpp |
| `82640938` | C runtime (CRT) | 5 | `CrtTolower` | xdk_natives.cpp |
| `82640DC0` | C runtime (CRT) | 8 | `CrtWcscpy` | xdk_natives.cpp |
| `82640DE0` | C runtime (CRT) | 22 | `CrtStrrchr` | xdk_natives.cpp |
| `82641378` | C runtime (CRT) | 134 | `CrtAsin` | xdk_natives.cpp |
| `82641450` | C runtime (CRT) | 15 | `CrtStrchr` | xdk_natives.cpp |
| `82641D30` | C runtime (CRT) | 202 | `CrtAtan2` | xdk_natives.cpp |
| `826431B0` | C runtime (CRT) | 9 | `CrtWcslen` | xdk_natives.cpp |
| `82644078` | C runtime (CRT) | 166 | `CrtStrstr` | xdk_natives.cpp |
| `82644140` | C runtime (CRT) | 5 | `CrtToupper` | xdk_natives.cpp |
| `82644158` | C runtime (CRT) | 23 | `CrtWcsncpy` | xdk_natives.cpp |
| `82644930` | C runtime (CRT) | 108 | `CrtMemmove` | xdk_natives.cpp |
| `82645BF0` | C runtime (CRT) | 251 | `CrtMemcpy` | xdk_natives.cpp |
| `82646010` | C runtime (CRT) | 173 | `CrtCopyForward` | xdk_natives.cpp |
| `826460C0` | C runtime (CRT) | 176 | `CrtMemset` | xdk_natives.cpp |
| `82646788` | C runtime (CRT) | 6 | `CrtGetExp` | xdk_natives.cpp |
| `826467A0` | C runtime (CRT) | 10 | `CrtSetExp` | xdk_natives.cpp |
| `8264C8F8` | C runtime (CRT) | 10 | `CrtSetExp` | xdk_natives.cpp |
| `8264C920` | C runtime (CRT) | 6 | `CrtGetExp` | xdk_natives.cpp |
| `8264C998` | C runtime (CRT) | 33 | `CrtSptype` | xdk_natives.cpp |
| `82654378` | C runtime (CRT) | 17 | `CrtIsnan` | xdk_natives.cpp |
| `82665460` | XDK D3D runtime | 184 | `WindowScissorPacketsOrOriginal` | xdk_natives.cpp |
| `82665740` | XDK D3D runtime | 7 | `D3dState` | xdk_natives.cpp |
| `82665770` | XDK D3D runtime | 7 | `D3dState` | xdk_natives.cpp |
| `82665858` | XDK D3D runtime | 32 | `D3dState` | xdk_natives.cpp |
| `826658E8` | XDK D3D runtime | 31 | `D3dState` | xdk_natives.cpp |
| `82665978` | XDK D3D runtime | 31 | `D3dState` | xdk_natives.cpp |
| `82665A08` | XDK D3D runtime | 31 | `D3dState` | xdk_natives.cpp |
| `82665A98` | XDK D3D runtime | 23 | `D3dState` | xdk_natives.cpp |
| `82665B08` | XDK D3D runtime | 23 | `D3dState` | xdk_natives.cpp |
| `82665B78` | XDK D3D runtime | 23 | `D3dState` | xdk_natives.cpp |
| `82665BE8` | XDK D3D runtime | 33 | `D3dState` | xdk_natives.cpp |
| `82665CE8` | XDK D3D runtime | 7 | `D3dState` | xdk_natives.cpp |
| `82665D18` | XDK D3D runtime | 38 | `D3dState` | xdk_natives.cpp |
| `82665DB0` | XDK D3D runtime | 32 | `D3dState` | xdk_natives.cpp |
| `82665E78` | XDK D3D runtime | 7 | `D3dState` | xdk_natives.cpp |
| `82665F70` | XDK D3D runtime | 7 | `D3dState` | xdk_natives.cpp |
| `82666020` | XDK D3D runtime | 7 | `D3dState` | xdk_natives.cpp |
| `82666050` | XDK D3D runtime | 7 | `D3dState` | xdk_natives.cpp |
| `82666100` | XDK D3D runtime | 7 | `D3dState` | xdk_natives.cpp |
| `82666248` | XDK D3D runtime | 41 | `D3dState` | xdk_natives.cpp |
| `82666310` | XDK D3D runtime | 38 | `D3dState` | xdk_natives.cpp |
| `826663B8` | XDK D3D runtime | 7 | `D3dState` | xdk_natives.cpp |
| `82666A50` | XDK D3D runtime | 16 | `D3dState` | xdk_natives.cpp |
| `82666F40` | XDK D3D runtime | 7 | `D3dState` | xdk_natives.cpp |
| `82666F70` | XDK D3D runtime | 5 | `D3dState` | xdk_natives.cpp |
| `82666F90` | XDK D3D runtime | 7 | `D3dState` | xdk_natives.cpp |
| `82666FC0` | XDK D3D runtime | 7 | `D3dState` | xdk_natives.cpp |
| `826670B0` | XDK D3D runtime | 7 | `D3dState` | xdk_natives.cpp |
| `826670E0` | XDK D3D runtime | 7 | `D3dState` | xdk_natives.cpp |
| `82667110` | XDK D3D runtime | 7 | `D3dState` | xdk_natives.cpp |
| `82667130` | XDK D3D runtime | 3 | `D3dState` | xdk_natives.cpp |
| `82667140` | XDK D3D runtime | 5 | `D3dState` | xdk_natives.cpp |
| `82667190` | XDK D3D runtime | 48 | `D3dState` | xdk_natives.cpp |
| `82667280` | XDK D3D runtime | 34 | `D3dState` | xdk_natives.cpp |
| `82667318` | XDK D3D runtime | 48 | `D3dState` | xdk_natives.cpp |
| `82667408` | XDK D3D runtime | 33 | `D3dState` | xdk_natives.cpp |
| `826674A0` | XDK D3D runtime | 15 | `D3dState` | xdk_natives.cpp |
| `82667590` | XDK D3D runtime | 26 | `D3dState` | xdk_natives.cpp |
| `82667850` | XDK D3D runtime | 19 | `D3dState` | xdk_natives.cpp |
| `826678C0` | XDK D3D runtime | 14 | `D3dState` | xdk_natives.cpp |
| `826678F8` | XDK D3D runtime | 5 | `D3dState` | xdk_natives.cpp |
| `82667910` | XDK D3D runtime | 14 | `D3dState` | xdk_natives.cpp |
| `82667948` | XDK D3D runtime | 5 | `D3dState` | xdk_natives.cpp |
| `82667960` | XDK D3D runtime | 14 | `D3dState` | xdk_natives.cpp |
| `826679B0` | XDK D3D runtime | 15 | `D3dState` | xdk_natives.cpp |
| `82667A08` | XDK D3D runtime | 15 | `D3dState` | xdk_natives.cpp |
| `82667A60` | XDK D3D runtime | 15 | `D3dState` | xdk_natives.cpp |
| `82667AB8` | XDK D3D runtime | 15 | `D3dState` | xdk_natives.cpp |
| `82667EA0` | XDK D3D runtime | 73 | `D3dState` | xdk_natives.cpp |
| `82668050` | XDK D3D runtime | 36 | `D3dState` | xdk_natives.cpp |
| `82668368` | XDK D3D runtime | 20 | `D3dState` | xdk_natives.cpp |
| `8266B6D0` | XDK D3D runtime | 75 | `D3dState` | xdk_natives.cpp |
| `8266B808` | XDK D3D runtime | 64 | `D3dSetShaderConstants` | xdk_natives.cpp |
| `8266C1F0` | XDK D3D runtime | 7 | `D3dState` | xdk_natives.cpp |
| `82670A80` | XDK D3D runtime | 38 | `D3dState` | xdk_natives.cpp |
| `82670E48` | XDK D3D runtime | 38 | `D3dState` | xdk_natives.cpp |
| `826710D0` | XDK D3D runtime | 67 | `D3dState` | xdk_natives.cpp |
| `82673358` | XDK D3D runtime | 94 | `D3dState` | xdk_natives.cpp |
| `826737B8` | XDK D3D runtime | 45 | `D3dGpuWaitStep` | xdk_natives.cpp |
| `826786D0` | XDK D3D runtime | 35 | `D3dState` | xdk_natives.cpp |
| `82678CF8` | XDK D3D runtime | 141 | `ResourceLockOrOriginal` | xdk_natives.cpp |
| `82678F30` | XDK D3D runtime | 64 | `ResourceUnlockOrOriginal` | xdk_natives.cpp |
| `82679150` | XDK D3D runtime | 29 | `ResourceAddRefOrOriginal` | xdk_natives.cpp |
| `826791C8` | XDK D3D runtime | 32 | `ResourceReleaseOrOriginal` | xdk_natives.cpp |
| `82679470` | XDK D3D runtime | 4 | `D3dState` | xdk_natives.cpp |
| `82680758` | XDK D3D runtime | 58 | `KickOrOriginal` | xdk_natives.cpp |
| `826809C8` | XDK D3D runtime | 26 | `D3dState` | xdk_natives.cpp |
| `82680AF8` | XDK D3D runtime | 29 | `BlockUntilIdleOrOriginal` | xdk_natives.cpp |
| `8268DB50` | XDK D3D runtime | 48 | `D3dDirtyWords` | xdk_natives.cpp |
| `8268DEF0` | XDK D3D runtime | 91 | `D3dDirtyConstants` | xdk_natives.cpp |
| `8268F160` | XDK D3D runtime | 37 | `D3dState` | xdk_natives.cpp |
| `82694A68` | XAPI (Win32 layer over the kernel and XAM) | 1 | `XapiGetLastError` | xdk_natives.cpp |
| `82696950` | XAPI (Win32 layer over the kernel and XAM) | 204 | `XMemCpy` | xdk_natives.cpp |
| `82697018` | XAPI (Win32 layer over the kernel and XAM) | 6 | `XapiSetLastError` | xdk_natives.cpp |
| `82697068` | XAPI (Win32 layer over the kernel and XAM) | 8 | `XapiGetLastError` | xdk_natives.cpp |
| `82697088` | XAPI (Win32 layer over the kernel and XAM) | 1 | `XapiSetLastError` | xdk_natives.cpp |
| `826A88F8` | XDK audio (XAudio, XMA) | 77 | `ANY360_XDK_BIND_XAUDIO_XMA_SUBMIT` | xdk_natives.cpp |
| `826B2260` | XDK audio (XAudio, XMA) | 1453 | `ANY360_XDK_BIND_XAUDIO_I3DL2` | xdk_natives.cpp |
| `826B39C0` | XDK audio (XAudio, XMA) | 80 | `ANY360_XDK_BIND_XAUDIO_I3DL2_PROCESS` | xdk_natives.cpp |
| `826B50B8` | XDK audio (XAudio, XMA) | 63 | `XAudioMixRamp` | xdk_natives.cpp |
| `826B5240` | XDK audio (XAudio, XMA) | 255 | `ANY360_XDK_BIND_XAUDIO_MIX` | xdk_natives.cpp |
| `826B9DD0` | XDK audio (XAudio, XMA) | 25 | `XAudioFill` | xdk_natives.cpp |
| `826B9E38` | XDK audio (XAudio, XMA) | 25 | `XAudioFill` | xdk_natives.cpp |
| `826B9EA0` | XDK audio (XAudio, XMA) | 25 | `XAudioFill` | xdk_natives.cpp |
| `826B9F08` | XDK audio (XAudio, XMA) | 25 | `XAudioFill` | xdk_natives.cpp |
| `826B9F70` | XDK audio (XAudio, XMA) | 25 | `XAudioFill` | xdk_natives.cpp |
| `826B9FD8` | XDK audio (XAudio, XMA) | 25 | `XAudioFill` | xdk_natives.cpp |
| `826BA040` | XDK audio (XAudio, XMA) | 25 | `XAudioFill` | xdk_natives.cpp |
| `827834F0` | C runtime (CRT) | 21 | `CrtStricmp` | xdk_natives.cpp |
| `82783FC8` | C runtime (CRT) | 17 | `CrtWcscmp` | xdk_natives.cpp |

</details>

## Host

Any360's own steps towards hosting a title without ReXGlue's runtime ([Any360 README](https://github.com/GaetanVigner/Any360#state)).

| Step | What | State |
|---|---|---|
| 9 | no call reaching the runtime: every path, the raw hard drive devices, the profile defaults on `any360::sys` | done (Crackdown; the host stays ReXGlue's until step 13) |
| 10 | a second title (The Simpsons Game) on the full system binding | done (all groups, levels, saves, sound, gamepad) |
| 11 | third and fourth titles (Test Drive Unlimited, Sonic 06) | partial: Test Drive Unlimited boots to its title screen with all eight groups on `any360::sys` and no call reaching the runtime; gameplay, saves and sound not checked yet; Sonic 06 not started |
| 12 | paths no title took yet: `XMA*` decoding, STFS packages, several users, guide UIs, Live offline, xbdm | partial: 850 of 2,914 exports native with scenario tests; the reference stubs sorted ([docs/SYS_STUBS.md](https://github.com/GaetanVigner/Any360/blob/main/docs/SYS_STUBS.md)): none left to implement, all 114 Xenia stubs too answered natively (avatars, media, profile and user, content, information, Kinect, settings and others, guide screens, modules, input, network and notifications, the SMC and the last ones) (2 object and module calls, 10 content, network, callback and thread look-up calls, 9 language, memory, Xapi, IPTV and LZX decompression calls, 24 cryptography and key calls, 14 Win32 forms, 19 XAM information calls, 11 kernel calls, 16 guide and Kinect calls and 17 profile calls done), 255 debug only, 1,799 never seen |
| 13 | Any360's own host: XEX loader, address space, threads, guest dispatch, MMIO, devices | not started |
| 14 | the platform layer: window, input, audio, presenter on Windows and Linux (Steam Deck) | partial: SDL3 audio output only |
| 15 | graphics through `any360::gfx` only, no `rexgpu-xenos` | partial: three titles draw through `any360::gfx`, the GPU session's plan in [docs/GFX.md](https://github.com/GaetanVigner/Any360/blob/main/docs/GFX.md) |
| 16 | porting a new title: a converter served from GitHub (as AnyPS5) and built into the cross-platform launcher, from a XEX to a running build with no title-specific code in Any360 | not started |
