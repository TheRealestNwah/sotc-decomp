"""Cap each process of a search tool, so a runaway one fails with MemoryError
instead of using up the machine's memory (#5278).

On Windows the cap's job object also ends the tool's children when the tool
itself exits or is killed (a `timeout` on a permuter run), so its workers don't
outlive it (#5346)."""

from __future__ import annotations

import ctypes
import sys

LIMIT = 4 << 30  # bytes per process; a healthy search process stays under 100 MB


def limit_memory(limit: int = LIMIT) -> None:
    """Limit this process and the ones it starts, each to `limit` bytes.

    On Windows, the processes it starts also end when this one does."""
    if sys.platform != "win32":
        import resource

        hard = resource.getrlimit(resource.RLIMIT_AS)[1]
        soft = limit if hard == resource.RLIM_INFINITY else min(limit, hard)
        resource.setrlimit(resource.RLIMIT_AS, (soft, hard))
        return

    from ctypes import wintypes

    class Basic(ctypes.Structure):
        _fields_ = [
            ("PerProcessUserTimeLimit", ctypes.c_int64),
            ("PerJobUserTimeLimit", ctypes.c_int64),
            ("LimitFlags", wintypes.DWORD),
            ("MinimumWorkingSetSize", ctypes.c_size_t),
            ("MaximumWorkingSetSize", ctypes.c_size_t),
            ("ActiveProcessLimit", wintypes.DWORD),
            ("Affinity", ctypes.c_size_t),
            ("PriorityClass", wintypes.DWORD),
            ("SchedulingClass", wintypes.DWORD),
        ]

    class Extended(ctypes.Structure):
        _fields_ = [
            ("BasicLimitInformation", Basic),
            ("IoInfo", ctypes.c_uint64 * 6),
            ("ProcessMemoryLimit", ctypes.c_size_t),
            ("JobMemoryLimit", ctypes.c_size_t),
            ("PeakProcessMemoryUsed", ctypes.c_size_t),
            ("PeakJobMemoryUsed", ctypes.c_size_t),
        ]

    kernel32 = ctypes.WinDLL("kernel32", use_last_error=True)
    kernel32.CreateJobObjectW.restype = wintypes.HANDLE
    kernel32.GetCurrentProcess.restype = wintypes.HANDLE
    kernel32.SetInformationJobObject.argtypes = [
        wintypes.HANDLE,
        ctypes.c_int,
        ctypes.c_void_p,
        wintypes.DWORD,
    ]
    kernel32.AssignProcessToJobObject.argtypes = [wintypes.HANDLE, wintypes.HANDLE]

    info = Extended()
    # JOB_OBJECT_LIMIT_PROCESS_MEMORY | JOB_OBJECT_LIMIT_KILL_ON_JOB_CLOSE: the job's
    # only handle is this process's, so the job closes, and kills the rest, when it exits.
    info.BasicLimitInformation.LimitFlags = 0x100 | 0x2000
    info.ProcessMemoryLimit = limit
    job = kernel32.CreateJobObjectW(None, None)
    if not (
        job
        # 9: JobObjectExtendedLimitInformation
        and kernel32.SetInformationJobObject(job, 9, ctypes.byref(info), ctypes.sizeof(info))
        and kernel32.AssignProcessToJobObject(job, kernel32.GetCurrentProcess())
    ):
        error = ctypes.get_last_error()
        print(f"warning: no memory limit (Windows error {error})", file=sys.stderr)
