# Test Drive Unlimited: rewrite progress

Generated on 2026-12-25 by [Any360](https://github.com/GaetanVigner/Any360)'s `tools/title_progress.py`. Built and tested with Any360 0.1.1439 (73eafb05). What is still missing, step by step: [ROADMAP.md](ROADMAP.md). Every function: [functions.csv](functions.csv). Counts: [progress.json](progress.json).

![Progress](progress.svg)

## Where it stands

| Axis | Done | Of | Share | Notes |
|---|---|---|---|---|
| System calls on `any360::sys` | 0 | 327 | 0% | all eight groups, opt-in on `master`: `--any360_sys_groups=stateless,files,objects,threads,memory,xam,input,audio`; checked from boot through the intro videos, the title screen, a save loaded and the house menu to driving on the island (`--any360_sys_trace=true`, 2026-11-27): two calls of these groups still reach the runtime there, `XamEnumerate` and `NtClose` on the null handle `XamUserCreateStatsEnumerator` leaves; ReXGlue's runtime still answers the video calls that no Any360 binding has yet; sound and rumble still to check by ear and hand |
| Graphics on `any360::gfx` (GPU features Any360 handles) | 285 | 286 | 100% | opt-in on `master`: `--any360_gpu=true` (`--any360_gpu_scale=2 --any360_gpu_msaa=4`; `--any360_gpu_vblank_hz=1000` lifts the 30 FPS lock); uncapped, driving at scale 1 on an RTX 5070 Ti: 115 FPS (1% low 101), 3.3 GB private, against 72 FPS (1% low 34) and 17-19 GB growing for the runtime's GPU (2026-11-27, 5 launches each) |
| Host (XEX loader, address space, threads, window, input, audio output) | 0 | 2 | 0% | ReXGlue's host runs the title; Any360 steps 13 and 14 |
| Game functions rewritten in C++ | 0 | 31,758 | 0% | 0 more verified against the original in the sandbox |
| Library functions (SDK, middleware) replaced | 108 | 4,983 | 2.2% | replaced as units, not decompiled |
| Middleware functions (third-party physics, AI, scripting, video) | - | 8,361 | - | kept recompiled or relinked from the vendor's library, not rewritten |
| Instructions of rewritten functions | 5,505 | 1,999,820 | 0.3% | PowerPC instructions of the original |

## System calls

The 327 kernel and XAM functions the title imports, by the group a title switches to `any360::sys` at once. **any360**: on any360::sys in this title. **opt-in**: bound to any360::sys behind a flag that is off by default: ReXGlue's runtime answers it. **ready**: native in Any360, its binding not in this title yet. **unbound**: native in Any360, bound by nothing yet: ReXGlue's runtime answers it. **runtime**: ReXGlue's runtime, not in Any360. **stub**: a stub in every runtime. **missing**: provided by nothing.

| Group | any360 | opt-in | ready | unbound | runtime | stub | missing | Total |
|---|---|---|---|---|---|---|---|---|
| stateless | 0 | 33 | 0 | 0 | 0 | 0 | 0 | 33 |
| files | 0 | 15 | 0 | 0 | 0 | 0 | 0 | 15 |
| objects | 0 | 27 | 0 | 0 | 0 | 0 | 0 | 27 |
| threads | 0 | 35 | 0 | 0 | 0 | 0 | 0 | 35 |
| memory | 0 | 18 | 0 | 0 | 0 | 0 | 0 | 18 |
| xam | 0 | 136 | 0 | 0 | 0 | 28 | 0 | 164 |
| input | 0 | 4 | 0 | 0 | 0 | 0 | 0 | 4 |
| audio | 0 | 8 | 0 | 0 | 0 | 0 | 0 | 8 |
| video | 0 | 10 | 0 | 13 | 0 | 0 | 0 | 23 |

<details><summary>Every call</summary>

| Group | Library | Function | State |
|---|---|---|---|
| stateless | xboxkrnl | `DbgBreakPoint` | opt-in |
| stateless | xboxkrnl | `DbgPrint` | opt-in |
| stateless | xboxkrnl | `ExGetXConfigSetting` | opt-in |
| stateless | xboxkrnl | `KeBugCheck` | opt-in |
| stateless | xboxkrnl | `KeBugCheckEx` | opt-in |
| stateless | xboxkrnl | `KeEnableFpuExceptions` | opt-in |
| stateless | xboxkrnl | `RtlCaptureContext` | opt-in |
| stateless | xboxkrnl | `RtlCompareMemory` | opt-in |
| stateless | xboxkrnl | `RtlCompareMemoryUlong` | opt-in |
| stateless | xboxkrnl | `RtlFillMemoryUlong` | opt-in |
| stateless | xboxkrnl | `RtlImageXexHeaderField` | opt-in |
| stateless | xboxkrnl | `RtlInitAnsiString` | opt-in |
| stateless | xboxkrnl | `RtlInitUnicodeString` | opt-in |
| stateless | xboxkrnl | `RtlMultiByteToUnicodeN` | opt-in |
| stateless | xboxkrnl | `RtlNtStatusToDosError` | opt-in |
| stateless | xboxkrnl | `RtlRaiseException` | opt-in |
| stateless | xboxkrnl | `RtlTimeFieldsToTime` | opt-in |
| stateless | xboxkrnl | `RtlTimeToTimeFields` | opt-in |
| stateless | xboxkrnl | `RtlUnicodeToMultiByteN` | opt-in |
| stateless | xboxkrnl | `RtlUnwind` | opt-in |
| stateless | xam | `XGetAVPack` | opt-in |
| stateless | xam | `XGetGameRegion` | opt-in |
| stateless | xam | `XGetLanguage` | opt-in |
| stateless | xam | `XamGetExecutionId` | opt-in |
| stateless | xam | `XamGetSystemVersion` | opt-in |
| stateless | xam | `XamVoiceClose` | opt-in |
| stateless | xam | `XamVoiceCreate` | opt-in |
| stateless | xam | `XamVoiceHeadsetPresent` | opt-in |
| stateless | xam | `XamVoiceSubmitPacket` | opt-in |
| stateless | xboxkrnl | `__C_specific_handler` | opt-in |
| stateless | xboxkrnl | `_vsnprintf` | opt-in |
| stateless | xboxkrnl | `sprintf` | opt-in |
| stateless | xboxkrnl | `vsprintf` | opt-in |
| files | xboxkrnl | `NtCreateFile` | opt-in |
| files | xboxkrnl | `NtCreateIoCompletion` | opt-in |
| files | xboxkrnl | `NtDeviceIoControlFile` | opt-in |
| files | xboxkrnl | `NtFlushBuffersFile` | opt-in |
| files | xboxkrnl | `NtOpenFile` | opt-in |
| files | xboxkrnl | `NtQueryDirectoryFile` | opt-in |
| files | xboxkrnl | `NtQueryInformationFile` | opt-in |
| files | xboxkrnl | `NtQueryVolumeInformationFile` | opt-in |
| files | xboxkrnl | `NtReadFile` | opt-in |
| files | xboxkrnl | `NtReadFileScatter` | opt-in |
| files | xboxkrnl | `NtRemoveIoCompletion` | opt-in |
| files | xboxkrnl | `NtSetInformationFile` | opt-in |
| files | xboxkrnl | `NtSetIoCompletion` | opt-in |
| files | xboxkrnl | `NtWriteFile` | opt-in |
| files | xboxkrnl | `NtWriteFileGather` | opt-in |
| objects | xboxkrnl | `KeInitializeSemaphore` | opt-in |
| objects | xboxkrnl | `KeReleaseSemaphore` | opt-in |
| objects | xboxkrnl | `KeResetEvent` | opt-in |
| objects | xboxkrnl | `KeSetEvent` | opt-in |
| objects | xboxkrnl | `KeWaitForMultipleObjects` | opt-in |
| objects | xboxkrnl | `KeWaitForSingleObject` | opt-in |
| objects | xboxkrnl | `NtCancelTimer` | opt-in |
| objects | xboxkrnl | `NtClearEvent` | opt-in |
| objects | xboxkrnl | `NtClose` | opt-in |
| objects | xboxkrnl | `NtCreateEvent` | opt-in |
| objects | xboxkrnl | `NtCreateMutant` | opt-in |
| objects | xboxkrnl | `NtCreateSemaphore` | opt-in |
| objects | xboxkrnl | `NtCreateTimer` | opt-in |
| objects | xboxkrnl | `NtDuplicateObject` | opt-in |
| objects | xboxkrnl | `NtPulseEvent` | opt-in |
| objects | xboxkrnl | `NtReleaseMutant` | opt-in |
| objects | xboxkrnl | `NtReleaseSemaphore` | opt-in |
| objects | xboxkrnl | `NtSetEvent` | opt-in |
| objects | xboxkrnl | `NtSetTimerEx` | opt-in |
| objects | xboxkrnl | `NtSignalAndWaitForSingleObjectEx` | opt-in |
| objects | xboxkrnl | `NtWaitForMultipleObjectsEx` | opt-in |
| objects | xboxkrnl | `NtWaitForSingleObjectEx` | opt-in |
| objects | xboxkrnl | `ObDereferenceObject` | opt-in |
| objects | xboxkrnl | `ObLookupThreadByThreadId` | opt-in |
| objects | xboxkrnl | `ObOpenObjectByName` | opt-in |
| objects | xboxkrnl | `ObOpenObjectByPointer` | opt-in |
| objects | xboxkrnl | `ObReferenceObjectByHandle` | opt-in |
| threads | xboxkrnl | `ExCreateThread` | opt-in |
| threads | xboxkrnl | `ExTerminateThread` | opt-in |
| threads | xboxkrnl | `HalReturnToFirmware` | opt-in |
| threads | xboxkrnl | `KeAcquireSpinLockAtRaisedIrql` | opt-in |
| threads | xboxkrnl | `KeDelayExecutionThread` | opt-in |
| threads | xboxkrnl | `KeEnterCriticalRegion` | opt-in |
| threads | xboxkrnl | `KeGetCurrentProcessType` | opt-in |
| threads | xboxkrnl | `KeLeaveCriticalRegion` | opt-in |
| threads | xboxkrnl | `KeQueryBasePriorityThread` | opt-in |
| threads | xboxkrnl | `KeQueryPerformanceFrequency` | opt-in |
| threads | xboxkrnl | `KeQuerySystemTime` | opt-in |
| threads | xboxkrnl | `KeRaiseIrqlToDpcLevel` | opt-in |
| threads | xboxkrnl | `KeReleaseSpinLockFromRaisedIrql` | opt-in |
| threads | xboxkrnl | `KeResumeThread` | opt-in |
| threads | xboxkrnl | `KeSetAffinityThread` | opt-in |
| threads | xboxkrnl | `KeSetBasePriorityThread` | opt-in |
| threads | xboxkrnl | `KeSetDisableBoostThread` | opt-in |
| threads | xboxkrnl | `KeTlsAlloc` | opt-in |
| threads | xboxkrnl | `KeTlsFree` | opt-in |
| threads | xboxkrnl | `KeTlsGetValue` | opt-in |
| threads | xboxkrnl | `KeTlsSetValue` | opt-in |
| threads | xboxkrnl | `KeTryToAcquireSpinLockAtRaisedIrql` | opt-in |
| threads | xboxkrnl | `KfAcquireSpinLock` | opt-in |
| threads | xboxkrnl | `KfLowerIrql` | opt-in |
| threads | xboxkrnl | `KfReleaseSpinLock` | opt-in |
| threads | xboxkrnl | `KiApcNormalRoutineNop` | opt-in |
| threads | xboxkrnl | `NtQueueApcThread` | opt-in |
| threads | xboxkrnl | `NtResumeThread` | opt-in |
| threads | xboxkrnl | `NtSuspendThread` | opt-in |
| threads | xboxkrnl | `RtlEnterCriticalSection` | opt-in |
| threads | xboxkrnl | `RtlInitializeCriticalSection` | opt-in |
| threads | xboxkrnl | `RtlInitializeCriticalSectionAndSpinCount` | opt-in |
| threads | xboxkrnl | `RtlLeaveCriticalSection` | opt-in |
| threads | xboxkrnl | `RtlTryEnterCriticalSection` | opt-in |
| threads | xboxkrnl | `XexUnloadImageAndExitThread` | opt-in |
| memory | xboxkrnl | `ExAllocatePoolWithTag` | opt-in |
| memory | xboxkrnl | `ExFreePool` | opt-in |
| memory | xboxkrnl | `KeLockL2` | opt-in |
| memory | xboxkrnl | `KeUnlockL2` | opt-in |
| memory | xboxkrnl | `MmAllocatePhysicalMemory` | opt-in |
| memory | xboxkrnl | `MmAllocatePhysicalMemoryEx` | opt-in |
| memory | xboxkrnl | `MmFreePhysicalMemory` | opt-in |
| memory | xboxkrnl | `MmGetPhysicalAddress` | opt-in |
| memory | xboxkrnl | `MmQueryAddressProtect` | opt-in |
| memory | xboxkrnl | `MmQueryAllocationSize` | opt-in |
| memory | xboxkrnl | `MmSetAddressProtect` | opt-in |
| memory | xboxkrnl | `NtAllocateVirtualMemory` | opt-in |
| memory | xboxkrnl | `NtFreeVirtualMemory` | opt-in |
| memory | xboxkrnl | `NtQueryVirtualMemory` | opt-in |
| memory | xboxkrnl | `RtlFreeAnsiString` | opt-in |
| memory | xboxkrnl | `RtlUnicodeStringToAnsiString` | opt-in |
| memory | xam | `XamAlloc` | opt-in |
| memory | xam | `XamFree` | opt-in |
| xam | xboxkrnl | `ExRegisterTitleTerminateNotification` | opt-in |
| xam | xam | `NetDll_WSACancelOverlappedIO` | opt-in |
| xam | xam | `NetDll_WSACleanup` | opt-in |
| xam | xam | `NetDll_WSACloseEvent` | opt-in |
| xam | xam | `NetDll_WSACreateEvent` | opt-in |
| xam | xam | `NetDll_WSAEventSelect` | opt-in |
| xam | xam | `NetDll_WSAGetLastError` | opt-in |
| xam | xam | `NetDll_WSAGetOverlappedResult` | opt-in |
| xam | xam | `NetDll_WSARecv` | opt-in |
| xam | xam | `NetDll_WSARecvFrom` | opt-in |
| xam | xam | `NetDll_WSAResetEvent` | opt-in |
| xam | xam | `NetDll_WSASend` | opt-in |
| xam | xam | `NetDll_WSASendTo` | opt-in |
| xam | xam | `NetDll_WSASetEvent` | opt-in |
| xam | xam | `NetDll_WSASetLastError` | opt-in |
| xam | xam | `NetDll_WSAStartup` | opt-in |
| xam | xam | `NetDll_WSAWaitForMultipleEvents` | opt-in |
| xam | xam | `NetDll_XNetCleanup` | opt-in |
| xam | xam | `NetDll_XNetConnect` | opt-in |
| xam | xam | `NetDll_XNetCreateKey` | opt-in |
| xam | xam | `NetDll_XNetDnsLookup` | opt-in |
| xam | xam | `NetDll_XNetDnsRelease` | opt-in |
| xam | xam | `NetDll_XNetGetBroadcastVersionStatus` | opt-in |
| xam | xam | `NetDll_XNetGetConnectStatus` | stub |
| xam | xam | `NetDll_XNetGetDebugXnAddr` | opt-in |
| xam | xam | `NetDll_XNetGetEthernetLinkStatus` | opt-in |
| xam | xam | `NetDll_XNetGetOpt` | opt-in |
| xam | xam | `NetDll_XNetGetTitleXnAddr` | opt-in |
| xam | xam | `NetDll_XNetInAddrToServer` | opt-in |
| xam | xam | `NetDll_XNetInAddrToString` | opt-in |
| xam | xam | `NetDll_XNetInAddrToXnAddr` | opt-in |
| xam | xam | `NetDll_XNetQosGetListenStats` | opt-in |
| xam | xam | `NetDll_XNetQosListen` | opt-in |
| xam | xam | `NetDll_XNetQosLookup` | opt-in |
| xam | xam | `NetDll_XNetQosRelease` | opt-in |
| xam | xam | `NetDll_XNetQosServiceLookup` | opt-in |
| xam | xam | `NetDll_XNetRandom` | opt-in |
| xam | xam | `NetDll_XNetRegisterKey` | stub |
| xam | xam | `NetDll_XNetServerToInAddr` | opt-in |
| xam | xam | `NetDll_XNetSetOpt` | stub |
| xam | xam | `NetDll_XNetStartup` | opt-in |
| xam | xam | `NetDll_XNetTsAddrToInAddr` | opt-in |
| xam | xam | `NetDll_XNetUnregisterInAddr` | opt-in |
| xam | xam | `NetDll_XNetUnregisterKey` | stub |
| xam | xam | `NetDll_XNetXnAddrToInAddr` | opt-in |
| xam | xam | `NetDll_XNetXnAddrToMachineId` | opt-in |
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
| xam | xam | `NetDll_XnpLogonGetStatus` | opt-in |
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
| xam | xam | `NetDll___WSAFDIsSet` | opt-in |
| xam | xam | `NetDll_accept` | opt-in |
| xam | xam | `NetDll_bind` | opt-in |
| xam | xam | `NetDll_closesocket` | opt-in |
| xam | xam | `NetDll_connect` | opt-in |
| xam | xam | `NetDll_getpeername` | opt-in |
| xam | xam | `NetDll_getsockname` | opt-in |
| xam | xam | `NetDll_getsockopt` | opt-in |
| xam | xam | `NetDll_inet_addr` | opt-in |
| xam | xam | `NetDll_ioctlsocket` | opt-in |
| xam | xam | `NetDll_listen` | opt-in |
| xam | xam | `NetDll_recv` | opt-in |
| xam | xam | `NetDll_recvfrom` | opt-in |
| xam | xam | `NetDll_select` | opt-in |
| xam | xam | `NetDll_send` | opt-in |
| xam | xam | `NetDll_sendto` | opt-in |
| xam | xam | `NetDll_setsockopt` | opt-in |
| xam | xam | `NetDll_shutdown` | opt-in |
| xam | xam | `NetDll_socket` | opt-in |
| xam | xam | `Refresh` | opt-in |
| xam | xam | `XMsgCancelIORequest` | opt-in |
| xam | xam | `XMsgInProcessCall` | opt-in |
| xam | xam | `XMsgStartIORequest` | opt-in |
| xam | xam | `XMsgStartIORequestEx` | opt-in |
| xam | xam | `XMsgSystemProcessCall` | opt-in |
| xam | xam | `XNetLogonGetMachineID` | opt-in |
| xam | xam | `XNetLogonGetTitleID` | opt-in |
| xam | xam | `XNotifyGetNext` | opt-in |
| xam | xam | `XNotifyPositionUI` | opt-in |
| xam | xam | `XamContentClose` | opt-in |
| xam | xam | `XamContentCreate` | opt-in |
| xam | xam | `XamContentCreateDeviceEnumerator` | opt-in |
| xam | xam | `XamContentCreateEnumerator` | opt-in |
| xam | xam | `XamContentCreateEx` | opt-in |
| xam | xam | `XamContentDelete` | opt-in |
| xam | xam | `XamContentFlush` | opt-in |
| xam | xam | `XamContentGetCreator` | opt-in |
| xam | xam | `XamContentGetDeviceData` | opt-in |
| xam | xam | `XamContentGetDeviceName` | opt-in |
| xam | xam | `XamContentGetDeviceState` | opt-in |
| xam | xam | `XamContentGetLicenseMask` | opt-in |
| xam | xam | `XamContentGetThumbnail` | opt-in |
| xam | xam | `XamContentInstall` | opt-in |
| xam | xam | `XamContentLaunchImage` | opt-in |
| xam | xam | `XamContentResolve` | opt-in |
| xam | xam | `XamContentSetThumbnail` | opt-in |
| xam | xam | `XamCreateEnumeratorHandle` | opt-in |
| xam | xam | `XamEnumerate` | opt-in |
| xam | xam | `XamGetPrivateEnumStructureFromHandle` | opt-in |
| xam | xam | `XamLoaderLaunchTitle` | opt-in |
| xam | xam | `XamLoaderTerminateTitle` | opt-in |
| xam | xam | `XamNotifyCreateListener` | opt-in |
| xam | xam | `XamParseGamerTileKey` | opt-in |
| xam | xam | `XamReadTileToTexture` | opt-in |
| xam | xam | `XamSessionCreateHandle` | opt-in |
| xam | xam | `XamSessionRefObjByHandle` | opt-in |
| xam | xam | `XamShowAchievementsUI` | opt-in |
| xam | xam | `XamShowDeviceSelectorUI` | opt-in |
| xam | xam | `XamShowDirtyDiscErrorUI` | opt-in |
| xam | xam | `XamShowFriendRequestUI` | opt-in |
| xam | xam | `XamShowFriendsUI` | opt-in |
| xam | xam | `XamShowGameInviteUI` | opt-in |
| xam | xam | `XamShowGamerCardUIForXUID` | opt-in |
| xam | xam | `XamShowKeyboardUI` | opt-in |
| xam | xam | `XamShowMarketplaceUI` | opt-in |
| xam | xam | `XamShowMessageBoxUI` | opt-in |
| xam | xam | `XamShowMessageBoxUIEx` | opt-in |
| xam | xam | `XamShowMessageComposeUI` | opt-in |
| xam | xam | `XamShowMessagesUI` | opt-in |
| xam | xam | `XamShowPlayerReviewUI` | opt-in |
| xam | xam | `XamShowPlayersUI` | opt-in |
| xam | xam | `XamShowQuickChatUI` | opt-in |
| xam | xam | `XamShowSigninUI` | opt-in |
| xam | xam | `XamShowSigninUIp` | opt-in |
| xam | xam | `XamShowVoiceMailUI` | opt-in |
| xam | xam | `XamUserAreUsersFriends` | opt-in |
| xam | xam | `XamUserCheckPrivilege` | opt-in |
| xam | xam | `XamUserCreateAchievementEnumerator` | opt-in |
| xam | xam | `XamUserCreateStatsEnumerator` | opt-in |
| xam | xam | `XamUserGetMembershipTierFromXUID` | opt-in |
| xam | xam | `XamUserGetName` | opt-in |
| xam | xam | `XamUserGetOnlineCountryFromXUID` | opt-in |
| xam | xam | `XamUserGetSigninState` | opt-in |
| xam | xam | `XamUserGetXUID` | opt-in |
| xam | xam | `XamUserReadProfileSettings` | opt-in |
| xam | xam | `XamUserWriteProfileSettings` | opt-in |
| xam | xam | `XamWriteGamerTile` | opt-in |
| xam | xboxkrnl | `XexCheckExecutablePrivilege` | opt-in |
| xam | xboxkrnl | `XexGetModuleHandle` | opt-in |
| xam | xboxkrnl | `XexGetModuleSection` | opt-in |
| xam | xboxkrnl | `XexGetProcedureAddress` | opt-in |
| xam | xboxkrnl | `XexLoadImage` | opt-in |
| xam | xboxkrnl | `XexUnloadImage` | opt-in |
| input | xam | `XamInputGetCapabilities` | opt-in |
| input | xam | `XamInputGetKeystrokeEx` | opt-in |
| input | xam | `XamInputGetState` | opt-in |
| input | xam | `XamInputSetState` | opt-in |
| audio | xboxkrnl | `XAudioGetVoiceCategoryVolume` | opt-in |
| audio | xboxkrnl | `XAudioGetVoiceCategoryVolumeChangeMask` | opt-in |
| audio | xboxkrnl | `XAudioQueryDriverPerformance` | opt-in |
| audio | xboxkrnl | `XAudioRegisterRenderDriverClient` | opt-in |
| audio | xboxkrnl | `XAudioSubmitRenderDriverFrame` | opt-in |
| audio | xboxkrnl | `XAudioUnregisterRenderDriverClient` | opt-in |
| audio | xboxkrnl | `XMACreateContext` | opt-in |
| audio | xboxkrnl | `XMAReleaseContext` | opt-in |
| video | xboxkrnl | `VdCallGraphicsNotificationRoutines` | opt-in |
| video | xboxkrnl | `VdEnableDisableClockGating` | unbound |
| video | xboxkrnl | `VdEnableRingBufferRPtrWriteBack` | opt-in |
| video | xboxkrnl | `VdGetCurrentDisplayGamma` | unbound |
| video | xboxkrnl | `VdGetCurrentDisplayInformation` | unbound |
| video | xboxkrnl | `VdGetSystemCommandBuffer` | opt-in |
| video | xboxkrnl | `VdInitializeEngines` | opt-in |
| video | xboxkrnl | `VdInitializeRingBuffer` | opt-in |
| video | xboxkrnl | `VdInitializeScalerCommandBuffer` | opt-in |
| video | xboxkrnl | `VdIsHSIOTrainingSucceeded` | unbound |
| video | xboxkrnl | `VdPersistDisplay` | unbound |
| video | xboxkrnl | `VdQuerySystemCommandBuffer` | unbound |
| video | xboxkrnl | `VdQueryVideoFlags` | unbound |
| video | xboxkrnl | `VdQueryVideoMode` | unbound |
| video | xboxkrnl | `VdRetrainEDRAM` | unbound |
| video | xboxkrnl | `VdRetrainEDRAMWorker` | unbound |
| video | xboxkrnl | `VdSetDisplayMode` | unbound |
| video | xboxkrnl | `VdSetGraphicsInterruptCallback` | opt-in |
| video | xboxkrnl | `VdSetSystemCommandBuffer` | unbound |
| video | xboxkrnl | `VdSetSystemCommandBufferGpuIdentifierAddress` | opt-in |
| video | xboxkrnl | `VdShutdownEngines` | opt-in |
| video | xboxkrnl | `VdSwap` | opt-in |
| video | xam | `XGetVideoMode` | unbound |

</details>

## Graphics

What `any360::gfx` handles of the Xbox 360 GPU (the same for every title; a title uses a part of it). In this title: opt-in on `master`: `--any360_gpu=true` (`--any360_gpu_scale=2 --any360_gpu_msaa=4`; `--any360_gpu_vblank_hz=1000` lifts the 30 FPS lock); uncapped, driving at scale 1 on an RTX 5070 Ti: 115 FPS (1% low 101), 3.3 GB private, against 72 FPS (1% low 34) and 17-19 GB growing for the runtime's GPU (2026-11-27, 5 launches each).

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
| Havok Physics | middleware | 8,156 | 284,969 | 0 | 0 | 8,156 | 0% |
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
| XDK D3D runtime | library | 1,436 | 46,565 | 66 | 0 | 1,370 | 4.6% |
| C runtime (CRT) | library | 762 | 45,359 | 25 | 0 | 737 | 3.3% |
| code 823xxxxx | game | 2,893 | 31,583 | 0 | 0 | 2,893 | 0% |
| Bink video | middleware | 205 | 19,653 | 0 | 0 | 205 | 0% |
| XAPI (Win32 layer over the kernel and XAM) | library | 324 | 11,057 | 5 | 0 | 319 | 1.5% |
| zlib 1.2.3 | library | 67 | 7,149 | 0 | 0 | 67 | 0% |
| XDK D3DX and XGraphics (shader compiler) | library | 45 | 2,435 | 0 | 0 | 45 | 0% |
| library functions among the game code | library | 5 | 154 | 0 | 0 | 5 | 0% |

<details><summary>The 108 rewritten functions</summary>

| Address | Module | Instructions | Handler | File |
|---|---|---|---|---|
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
| `82679150` | XDK D3D runtime | 29 | `ResourceAddRefOrOriginal` | xdk_natives.cpp |
| `826791C8` | XDK D3D runtime | 32 | `ResourceReleaseOrOriginal` | xdk_natives.cpp |
| `82679470` | XDK D3D runtime | 4 | `D3dState` | xdk_natives.cpp |
| `826809C8` | XDK D3D runtime | 26 | `D3dState` | xdk_natives.cpp |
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
